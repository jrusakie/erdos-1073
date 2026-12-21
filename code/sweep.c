/*
 * sweep.c -- Erdos problem #1073, exact computation, stage 1.
 *
 * For a bound X (we count composite u < X), find every pair (n, q) with
 *     q prime, q | n! + 1, n < q, n * q < X,
 * and, when q*q < X, the q-adic valuation of n!+1 capped at a = max{a : q^a < X}.
 *
 * Why this suffices (see proof.md, Lemma 1 and section 5): if u < X is composite and
 * u | n!+1, then every prime q | u satisfies q > n, and u/q >= P^-(u) > n, so
 * n < u/q < X/q.  Hence every prime factor q of every counted u is found together
 * with the witness n, and stage 2 (combine.py) rebuilds all such u from the pairs.
 *
 * Shortcut.  For each q the loop over n starts at n0(q) = min{n >= 1 : n!+1 >= q}: for
 * smaller n, 0 < n!+1 < q, so q cannot divide n!+1.  Consequently no prime q with
 * n0(q) > (X-1)/q can occur in a pair, and the primes are only sieved up to
 * QMAX = max{q : n0(q) <= (X-1)/q} (for example QMAX = (X-1)/15 at X = 10^13).
 * verify_sweep.c deliberately does not use this shortcut.
 *
 * Arithmetic.  For q*q >= X ("large q") we have 1 <= f = n! mod q < q and n < X/q,
 * so the product p = f*n < X <= 2^52 is exact in IEEE double.  With inv = fl(1/q),
 * t = fl(p*inv) differs from p/q by less than (p/q)*2^-52 < 1/q, while p/q is at
 * distance >= 1/q from every integer (q is prime and q does not divide p, because
 * f != 0 and n < q).  Hence floor(t) = floor(p/q) exactly and fma(-floor(t), q, p)
 * is exactly p mod q: no correction step is needed (proof.md, Lemma C1).
 * For q*q < X ("small q") we work modulo M = q^a (M < X <= 2^52); the product f*n is
 * formed exactly modulo 2^64, the quotient estimate comes from doubles (error < 1
 * because f*n/M < n < 2^26), and the remainder is recovered exactly.
 * Every small q is checked against Wilson's theorem: (q-1)! = -1 (mod q).  This is a
 * consistency check of the residues mod q (and of the primality of q), not a proof;
 * the proof of exactness is the error analysis of proof.md, section 5.
 *
 * Primes come from a segmented sieve of Eratosthenes written here (no libraries).
 *
 * Usage: sweep X THREADS OUTFILE
 */
#include <arm_neon.h>
#include <math.h>
#include <pthread.h>
#include <stdatomic.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef uint64_t u64;
typedef int64_t i64;
typedef unsigned __int128 u128;

static u64 X;          /* we count composite u < X */
static u64 SQ;         /* largest q with q*q <= X-1 */
static u64 QMAX;       /* largest q that can occur in a pair */
static int NT;         /* threads */
static u64 FACT[21];   /* exact n! for n <= 20 */

/* ------------------------------------------------------------------ hits */
typedef struct { u64 n, q; uint32_t v; } hit_t;
typedef struct { hit_t *a; size_t len, cap; u64 iters, primes_small, primes_large; double tA, tB; } hitbuf_t;

static double now_s(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec + 1e-9 * t.tv_nsec; }

static void hb_push(hitbuf_t *b, u64 n, u64 q, uint32_t v) {
    if (b->len == b->cap) {
        b->cap = b->cap ? 2 * b->cap : 1 << 16;
        b->a = realloc(b->a, b->cap * sizeof(hit_t));
        if (!b->a) { fprintf(stderr, "out of memory\n"); exit(2); }
    }
    b->a[b->len++] = (hit_t){n, q, v};
}

/* smallest n >= 1 with n! + 1 >= q (for n below it, 0 < n!+1 < q, so q cannot divide) */
static int n0_of(u64 q) {
    int n = 1;
    while (n < 20 && FACT[n] + 1 < q) n++;
    return n;
}

/* --------------------------------------------------------- base primes */
static uint32_t *BP;   /* odd primes up to sqrt(QMAX) */
static size_t NBP;

static void make_base_primes(u64 lim) {
    char *s = calloc(lim + 1, 1);
    size_t cap = 1024; BP = malloc(cap * sizeof(uint32_t)); NBP = 0;
    for (u64 i = 3; i <= lim; i += 2) {
        if (s[i]) continue;
        if (NBP == cap) { cap *= 2; BP = realloc(BP, cap * sizeof(uint32_t)); }
        BP[NBP++] = (uint32_t)i;
        for (u64 j = i * i; j <= lim; j += 2 * i) s[j] = 1;
    }
    free(s);
}

/* ----------------------------------------------------- small-q worker */
/* small primes q (3 <= q <= SQ), stored in an array and handed out from the top */
static u64 *SMALLQ; static size_t NSMALLQ;
static _Atomic long small_next;   /* index counting down */

static inline u64 inv64(u64 q) {  /* q^{-1} mod 2^64, q odd (Newton) */
    u64 x = q;                   /* correct to 3 bits */
    for (int i = 0; i < 5; i++) x *= 2 - q * x;
    return x;
}

/* f*n mod M for f < M < 2^52, n < 2^26: product exact mod 2^64, quotient estimate from
 * doubles within 1 of the truth (relative error < 2^-51 on a quotient < 2^26), remainder
 * recovered exactly and corrected once. */
static inline u64 mulmod_small(u64 f, u64 n, double nd, u64 M, double invM) {
    u64 lo = f * n;
    u64 qe = (u64)((double)f * nd * invM);
    i64 r = (i64)(lo - qe * M);
    r += (r < 0) ? (i64)M : 0;
    r -= ((u64)r >= M) ? (i64)M : 0;
    return (u64)r;
}

static void small_hit(u64 n, u64 q, u64 y, u64 M, int a, hitbuf_t *hb) {
    uint32_t v = 0;                 /* q | y, y = n!+1 mod M in [1, M] */
    if (y == M) v = (uint32_t)a;
    else { u64 t = y; while (t % q == 0) { t /= q; v++; } }
    hb_push(hb, n, q, v);
}

#define KA 8   /* small primes per interleaved batch */

static void do_small_batch(const u64 *qs, int cnt, hitbuf_t *hb) {
    u64 q[KA], M[KA], qinv[KA], lim[KA], f[KA];
    double invM[KA]; int a[KA];
    int n0min = 99; u64 emin = UINT64_MAX;
    for (int i = 0; i < KA; i++) {
        if (i < cnt) {
            q[i] = qs[i];
            M[i] = q[i]; a[i] = 1;          /* M = q^a, a maximal with q^a <= X-1 */
            while ((u128)M[i] * q[i] <= X - 1) { M[i] *= q[i]; a[i]++; }
            int n0 = n0_of(q[i]);
            if (n0 < n0min) n0min = n0;
            if (q[i] - 1 < emin) emin = q[i] - 1;
        } else {                             /* idle lane: f stays 0, never a hit */
            q[i] = 3; M[i] = 3; a[i] = 1;
        }
        invM[i] = 1.0 / (double)M[i];
        qinv[i] = inv64(q[i]); lim[i] = UINT64_MAX / q[i];
    }
    u64 s = (u64)n0min;                      /* s < every q[i] */
    for (int i = 0; i < KA; i++) {
        f[i] = (i < cnt) ? FACT[s] % M[i] : 0;
        if (i < cnt && (f[i] + 1) * qinv[i] <= lim[i]) small_hit(s, q[i], f[i] + 1, M[i], a[i], hb);
    }
    for (u64 n = s + 1; n <= emin; n++) {
        double nd = (double)n;
        int hit = 0;
#pragma clang loop unroll(full)
        for (int i = 0; i < KA; i++) {
            f[i] = mulmod_small(f[i], n, nd, M[i], invM[i]);
            hit |= ((f[i] + 1) * qinv[i] <= lim[i]);
        }
        if (hit)
            for (int i = 0; i < cnt; i++)
                if ((f[i] + 1) * qinv[i] <= lim[i]) small_hit(n, q[i], f[i] + 1, M[i], a[i], hb);
    }
    hb->iters += (emin - s) * (u64)cnt;
    for (int i = 0; i < cnt; i++) {
        u64 ff = f[i];
        for (u64 n = emin + 1; n <= q[i] - 1; n++) {
            ff = mulmod_small(ff, n, (double)n, M[i], invM[i]);
            if ((ff + 1) * qinv[i] <= lim[i]) small_hit(n, q[i], ff + 1, M[i], a[i], hb);
        }
        hb->iters += q[i] - 1 - emin;
        /* Wilson: (q-1)! = -1 mod q; here ff = (q-1)! mod M */
        if ((ff + 1) % q[i] != 0) {
            fprintf(stderr, "WILSON CHECK FAILED for q=%llu (arithmetic error or q not prime)\n",
                    (unsigned long long)q[i]);
            exit(3);
        }
        hb->primes_small++;
    }
}

/* ----------------------------------------------------- large-q worker */
#define K 16          /* primes per interleaved batch (8 NEON vectors of 2 doubles) */
#define NV (K / 2)

/* one prime, n = nfrom..nto, starting from f = (nfrom-1)! mod q */
static void finish_lane(u64 q, double qd, double inv, double f, u64 nfrom, u64 nto, hitbuf_t *hb) {
    double qm1 = qd - 1.0;
    for (u64 n = nfrom; n <= nto; n++) {
        double p = f * (double)n;          /* exact: p < X <= 2^52 */
        double qe = floor(p * inv);        /* exactly floor(p/q), Lemma C1 */
        f = fma(-qe, qd, p);               /* exactly p mod q */
        if (f == qm1) hb_push(hb, n, q, 1);
    }
    if (nto >= nfrom) hb->iters += nto - nfrom + 1;
}

static void do_large_scalar(u64 q, hitbuf_t *hb) {
    u64 nmax = (X - 1) / q;
    int n0 = n0_of(q);
    if ((u64)n0 > nmax) return;
    double qd = (double)q, iv = 1.0 / qd, f = (double)(FACT[n0] % q);
    if (f == qd - 1.0) hb_push(hb, (u64)n0, q, 1);
    finish_lane(q, qd, iv, f, (u64)n0 + 1, nmax, hb);
}

static void do_large_batch(const u64 *qs, int cnt, hitbuf_t *hb) {
    double qd[K], inv[K], f[K], qm1[K];
    u64 nmax[K];
    int n0min = 99; u64 emin = UINT64_MAX;
    hb->primes_large += (u64)cnt;
    n0min = n0_of(qs[0]);                 /* primes arrive increasing; n0 is nondecreasing */
    for (int i = 0; i < cnt; i++) {
        nmax[i] = (X - 1) / qs[i];
        if (nmax[i] < emin) emin = nmax[i];
    }
    if (cnt < K / 2 || (u64)n0min + 8 > emin) {   /* short loops: plain scalar code */
        for (int i = 0; i < cnt; i++) do_large_scalar(qs[i], hb);
        return;
    }
    u64 s = (u64)n0min;
    for (int i = 0; i < K; i++) {
        if (i < cnt) {
            u64 q = qs[i];
            qd[i] = (double)q; inv[i] = 1.0 / qd[i]; qm1[i] = qd[i] - 1.0;
            f[i] = (double)(FACT[s] % q);          /* s < q, so f != 0 */
            if (f[i] == qm1[i]) hb_push(hb, s, q, 1);
        } else {                                    /* idle lane: f stays 0 */
            qd[i] = 1e15; inv[i] = 1e-15; qm1[i] = -1.0; f[i] = 0.0;
        }
    }
    float64x2_t F[NV], Q[NV], I[NV], M1[NV];
    for (int v = 0; v < NV; v++) {
        F[v] = vld1q_f64(f + 2 * v); Q[v] = vld1q_f64(qd + 2 * v);
        I[v] = vld1q_f64(inv + 2 * v); M1[v] = vld1q_f64(qm1 + 2 * v);
    }
    for (u64 n = s + 1; n <= emin; n++) {
        float64x2_t nd = vdupq_n_f64((double)n);
        uint64x2_t h = vdupq_n_u64(0);
#pragma clang loop unroll(full)
        for (int v = 0; v < NV; v++) {
            float64x2_t p = vmulq_f64(F[v], nd);
            float64x2_t qe = vrndmq_f64(vmulq_f64(p, I[v]));
            F[v] = vfmsq_f64(p, qe, Q[v]);
            h = vorrq_u64(h, vceqq_f64(F[v], M1[v]));
        }
        if (vgetq_lane_u64(h, 0) | vgetq_lane_u64(h, 1)) {
            for (int v = 0; v < NV; v++) vst1q_f64(f + 2 * v, F[v]);
            for (int i = 0; i < cnt; i++)
                if (f[i] == qm1[i]) hb_push(hb, n, qs[i], 1);
        }
    }
    for (int v = 0; v < NV; v++) vst1q_f64(f + 2 * v, F[v]);
    hb->iters += (emin - s) * (u64)cnt;
    for (int i = 0; i < cnt; i++)
        if (nmax[i] > emin) finish_lane(qs[i], qd[i], inv[i], f[i], emin + 1, nmax[i], hb);
}

/* ------------------------------------------- segmented sieve over units */
typedef struct { u64 lo, hi; } unit_t;   /* odd numbers q in [lo, hi) */
static unit_t *UNITS; static size_t NUNITS;
static _Atomic size_t unit_next;

#define SEGBITS (1u << 23)               /* odd numbers per segment (1 MiB bitset) */

static void sieve_unit(unit_t un, hitbuf_t *hb, uint64_t *bits, u64 *nextm) {
    u64 lo = un.lo | 1, hi = un.hi;      /* odd q in [lo, hi) */
    /* base primes needed: p*p < hi */
    size_t nb = 0;
    while (nb < NBP && (u64)BP[nb] * BP[nb] < hi) nb++;
    for (size_t i = 0; i < nb; i++) {
        u64 p = BP[i];
        u64 st = p * p;
        if (st < lo) { st = ((lo + p - 1) / p) * p; if (!(st & 1)) st += p; }
        nextm[i] = st;
    }
    u64 batch[K]; int bc = 0;
    for (u64 seg = lo; seg < hi; seg += 2 * (u64)SEGBITS) {
        u64 segend = seg + 2 * (u64)SEGBITS; if (segend > hi) segend = hi;
        u64 nodd = (segend - seg + 1) / 2;   /* odd numbers seg, seg+2, ... < segend */
        size_t nw = (nodd + 63) / 64;
        memset(bits, 0, nw * 8);
        for (size_t i = 0; i < nb; i++) {
            u64 p = BP[i], m = nextm[i], step = 2 * p;
            for (; m < segend; m += step) {
                u64 k = (m - seg) >> 1;
                bits[k >> 6] |= 1ull << (k & 63);
            }
            nextm[i] = m;
        }
        for (size_t w = 0; w < nw; w++) {
            u64 word = ~bits[w];
            if (w == nw - 1 && (nodd & 63)) word &= (1ull << (nodd & 63)) - 1;
            while (word) {
                int b = __builtin_ctzll(word); word &= word - 1;
                u64 q = seg + 2 * (64 * (u64)w + (u64)b);
                if (q < 3) continue;
                batch[bc++] = q;
                if (bc == K) { do_large_batch(batch, bc, hb); bc = 0; }
            }
        }
    }
    if (bc) do_large_batch(batch, bc, hb);
}

static void *worker(void *arg) {
    hitbuf_t *hb = (hitbuf_t *)arg;
    double t0 = now_s();
    /* phase A: small q, largest first */
    for (;;) {
        long i = atomic_fetch_sub(&small_next, KA);
        if (i < 0) break;
        u64 qs[KA]; int c = 0;
        for (long j = i; j > i - KA && j >= 0; j--) qs[c++] = SMALLQ[j];
        do_small_batch(qs, c, hb);
    }
    double t1 = now_s(); hb->tA = t1 - t0;
    /* phase B: large q, unit by unit */
    uint64_t *bits = malloc((SEGBITS / 64 + 1) * 8);
    u64 *nextm = malloc((NBP + 1) * sizeof(u64));
    for (;;) {
        size_t i = atomic_fetch_add(&unit_next, 1);
        if (i >= NUNITS) break;
        sieve_unit(UNITS[i], hb, bits, nextm);
    }
    free(bits); free(nextm);
    hb->tB = now_s() - t1;
    return NULL;
}

static int cmp_hit(const void *a, const void *b) {
    const hit_t *x = a, *y = b;
    if (x->n != y->n) return x->n < y->n ? -1 : 1;
    if (x->q != y->q) return x->q < y->q ? -1 : 1;
    return 0;
}

static u64 isqrt64(u64 v) {
    u64 r = (u64)sqrtl((long double)v);
    while (r * r > v) r--;
    while ((r + 1) * (r + 1) <= v) r++;
    return r;
}

int main(int argc, char **argv) {
    if (argc < 4) { fprintf(stderr, "usage: %s X THREADS OUTFILE\n", argv[0]); return 1; }
    X = strtoull(argv[1], NULL, 10);
    NT = atoi(argv[2]);
    const char *out = argv[3];
    if (X < 10 || X > (1ull << 52)) { fprintf(stderr, "need 10 <= X <= 2^52\n"); return 1; }
    FACT[0] = 1; for (int i = 1; i <= 20; i++) FACT[i] = FACT[i - 1] * (u64)i;
    SQ = isqrt64(X - 1);
    /* QMAX: largest q with n0(q) <= (X-1)/q; q with n0(q)=n lie in ((n-1)!+1, n!+1] */
    QMAX = SQ;
    for (int n = 1; n <= 20; n++) {
        u64 lo = FACT[n - 1] + 1, hi = FACT[n] + 1, cap = (X - 1) / (u64)n;
        u64 top = hi < cap ? hi : cap;
        if (top > lo && top > QMAX) QMAX = top;
    }
    make_base_primes(isqrt64(QMAX) + 1);
    /* small primes array */
    {
        char *s = calloc(SQ + 1, 1);
        size_t cap = 1024; SMALLQ = malloc(cap * sizeof(u64)); NSMALLQ = 0;
        for (u64 i = 3; i <= SQ; i += 2) {
            if (s[i]) continue;
            if (NSMALLQ == cap) { cap *= 2; SMALLQ = realloc(SMALLQ, cap * sizeof(u64)); }
            SMALLQ[NSMALLQ++] = i;
            for (u64 j = i * i; j <= SQ; j += 2 * i) s[j] = 1;
        }
        free(s);
    }
    small_next = (long)NSMALLQ - 1;
    /* geometric units over (SQ, QMAX] */
    {
        size_t cap = 1024; UNITS = malloc(cap * sizeof(unit_t)); NUNITS = 0;
        u64 lo = SQ + 1;
        while (lo <= QMAX) {
            u64 len = lo / 1024; if (len < 1024) len = 1024;   /* ~equal work per unit */
            u64 hi = lo + len; if (hi > QMAX + 1) hi = QMAX + 1;
            if (NUNITS == cap) { cap *= 2; UNITS = realloc(UNITS, cap * sizeof(unit_t)); }
            UNITS[NUNITS++] = (unit_t){lo, hi};
            lo = hi;
        }
    }
    unit_next = 0;
    fprintf(stderr, "X=%llu SQ=%llu QMAX=%llu small primes=%zu units=%zu base primes=%zu threads=%d\n",
            (unsigned long long)X, (unsigned long long)SQ, (unsigned long long)QMAX,
            NSMALLQ, NUNITS, NBP, NT);
    struct timespec t0, t1; clock_gettime(CLOCK_MONOTONIC, &t0);
    pthread_t *th = malloc(NT * sizeof(pthread_t));
    hitbuf_t *hb = calloc(NT, sizeof(hitbuf_t));
    for (int i = 0; i < NT; i++) pthread_create(&th[i], NULL, worker, &hb[i]);
    for (int i = 0; i < NT; i++) pthread_join(th[i], NULL);
    clock_gettime(CLOCK_MONOTONIC, &t1);
    size_t total = 0; u64 iters = 0, ps = 0, pl = 0; double tA = 0, tB = 0;
    for (int i = 0; i < NT; i++) { total += hb[i].len; iters += hb[i].iters; ps += hb[i].primes_small; pl += hb[i].primes_large; tA += hb[i].tA; tB += hb[i].tB; }
    fprintf(stderr, "thread-seconds: phase A (small q) %.1f, phase B (large q) %.1f\n", tA, tB);
    hit_t *all = malloc((total + 1) * sizeof(hit_t)); size_t k = 0;
    for (int i = 0; i < NT; i++) { memcpy(all + k, hb[i].a, hb[i].len * sizeof(hit_t)); k += hb[i].len; }
    qsort(all, total, sizeof(hit_t), cmp_hit);
    FILE *fo = fopen(out, "w");
    if (!fo) { perror("fopen"); return 1; }
    fprintf(fo, "# sweep X=%llu pairs (n q v): q prime, q | n!+1, n<q, n*q<X; v = v_q(n!+1) capped at max a with q^a<X\n",
            (unsigned long long)X);
    for (size_t i = 0; i < total; i++)
        fprintf(fo, "%llu %llu %u\n", (unsigned long long)all[i].n, (unsigned long long)all[i].q, all[i].v);
    fclose(fo);
    double secs = (t1.tv_sec - t0.tv_sec) + 1e-9 * (t1.tv_nsec - t0.tv_nsec);
    fprintf(stderr, "done: %.1f s, pairs=%zu, modmul steps=%llu, primes small=%llu large=%llu, Wilson checks passed=%llu\n",
            secs, total, (unsigned long long)iters, (unsigned long long)ps, (unsigned long long)pl,
            (unsigned long long)ps);
    printf("primes_small %llu\nprimes_large %llu\npairs %zu\nsteps %llu\nseconds %.1f\n",
           (unsigned long long)ps, (unsigned long long)pl, total, (unsigned long long)iters, secs);
    return 0;
}
