/*
 * verify_sweep.c -- independent re-implementation of stage 1 (sweep.c), for checking.
 *
 * Written separately from sweep.c, and different from it where an error could hide:
 *   - range: every prime q <= (X-1)/2 and every n from 1 (no shortcut n0(q), no QMAX);
 *   - arithmetic: integer Montgomery multiplication only (no floating point at all);
 *   - primes: its own segmented sieve (one bit per odd number, like sweep.c, but with its
 *     own block scheme, offsets recomputed in every block), with a self-check that the
 *     blocks cover every odd number exactly once; the number of primes processed is
 *     printed, and equals pi((X-1)/2) - 1.
 * It writes the pair list in the same format as sweep.c, so the two outputs can be
 * compared line for line (after the header line).
 *
 * History: version 1 (commit fc794b5) used a byte per integer and computed the Montgomery
 * form of n by a division and a multiplication.  This version (3) updates it by one modular
 * addition, processes the large primes (q*q > X-1) K at a time in interleaved independent
 * chains, and sieves with a bitset.  The set of pairs (n, q) tested and the test applied to
 * each are unchanged; versions 1 and 3 give identical pairs and prime counts up to 10^12.
 *
 * Usage: verify_sweep X THREADS OUTFILE
 */
#include <pthread.h>
#include <stdatomic.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef uint64_t u64;
typedef unsigned __int128 u128;

static u64 X, QTOP, SQ;
static int NT;

/* ---------------- Montgomery arithmetic modulo an odd m < 2^63, R = 2^64 */
typedef struct { u64 m, minv, one; } mont_t;  /* minv = -m^{-1} mod 2^64, one = R mod m */

static inline u64 redc2(u128 t, u64 m, u64 minv) {   /* t < m*R  ->  t*R^{-1} mod m */
    u64 k = (u64)t * minv;
    u128 s = t + (u128)k * m;                           /* divisible by 2^64; s < 2 m R */
    u64 r = (u64)(s >> 64);
    return r >= m ? r - m : r;
}
static inline u64 redc(u128 t, const mont_t *M) { return redc2(t, M->m, M->minv); }
static inline u64 mmul(u64 a, u64 b, const mont_t *M) { return redc((u128)a * b, M); }
static void mont_init(mont_t *M, u64 m) {
    u64 inv = m;                                          /* Newton: inv = m^{-1} mod 2^64 */
    for (int i = 0; i < 6; i++) inv *= 2 - m * inv;
    M->m = m; M->minv = (u64)0 - inv;
    M->one = ((u64)0 - m) % m;                            /* (2^64 - m) mod m = R mod m */
}
/* Montgomery forms used: 1 -> one, n+1 -> (form of n) + one, -1 -> m - one.            */
static inline u64 from_mont(u64 a, const mont_t *M) { return redc((u128)a, M); }
static inline u64 addmod(u64 a, u64 b, u64 m) { u64 s = a + b; return s >= m ? s - m : s; } /* a,b < m < 2^63 */

/* ---------------- output */
typedef struct { u64 n, q; unsigned v; } hit_t;
typedef struct { hit_t *a; size_t len, cap; u64 primes; } buf_t;
static void push(buf_t *b, u64 n, u64 q, unsigned v) {
    if (b->len == b->cap) { b->cap = b->cap ? 2 * b->cap : 4096; b->a = realloc(b->a, b->cap * sizeof(hit_t)); }
    b->a[b->len++] = (hit_t){n, q, v};
}

/* ---------------- small primes: q*q <= X-1, work modulo q^a, a maximal with q^a <= X-1 */
static void process_small(u64 q, buf_t *out) {
    u64 nmax = q - 1;                                     /* (X-1)/q >= q > q-1 */
    u64 m = q; unsigned a = 1;
    while ((u128)m * q <= X - 1) { m *= q; a++; }
    mont_t M; mont_init(&M, m);
    u64 one = M.one;
    u64 F = one, nM = one;                                /* F = 0! , nM = 1 (Montgomery form) */
    for (u64 n = 1; n <= nmax; n++) {
        F = mmul(F, nM, &M);                              /* F = n! */
        nM = addmod(nM, one, m);                          /* nM = n+1 */
        u64 f = from_mont(F, &M);
        u64 y = f + 1 == m ? 0 : f + 1;                   /* n!+1 mod q^a */
        if (y % q == 0) {
            unsigned v = 0;
            if (y == 0) v = a; else { while (y % q == 0) { y /= q; v++; } }
            push(out, n, q, v);
        }
    }
    u64 f = from_mont(F, &M);                             /* nmax = q-1 here: Wilson */
    if ((f + 1) % q != 0) { fprintf(stderr, "Wilson failed at q=%llu\n", (unsigned long long)q); exit(3); }
    out->primes++;
}

/* ---------------- large primes: q*q > X-1, n <= (X-1)/q, test n! == -1 (mod q) */
#define K 8
static void process_large_one(u64 q, buf_t *out) {
    u64 nmax = (X - 1) / q;
    if (nmax > q - 1) nmax = q - 1;
    mont_t M; mont_init(&M, q);
    u64 one = M.one, minus1 = q - M.one;
    u64 F = one, nM = one;
    for (u64 n = 1; n <= nmax; n++) {
        F = mmul(F, nM, &M);
        nM = addmod(nM, one, q);
        if (F == minus1) push(out, n, q, 1);
    }
    out->primes++;
}

static void process_large_batch(const u64 *qs, buf_t *out) {   /* exactly K primes */
    u64 m[K], minv[K], one[K], minus1[K], F[K], nM[K], nmax[K];
    u64 common = UINT64_MAX;
    for (int i = 0; i < K; i++) {
        mont_t M; mont_init(&M, qs[i]);
        m[i] = M.m; minv[i] = M.minv;
        one[i] = M.one; minus1[i] = qs[i] - M.one;
        F[i] = one[i]; nM[i] = one[i];
        nmax[i] = (X - 1) / qs[i];
        if (nmax[i] > qs[i] - 1) nmax[i] = qs[i] - 1;
        if (nmax[i] < common) common = nmax[i];
    }
    for (u64 n = 1; n <= common; n++) {
        unsigned hit = 0;
#pragma clang loop unroll(full)
        for (int i = 0; i < K; i++) {
            F[i] = redc2((u128)F[i] * nM[i], m[i], minv[i]);
            nM[i] = addmod(nM[i], one[i], m[i]);
            hit |= (unsigned)(F[i] == minus1[i]) << i;
        }
        if (__builtin_expect(hit != 0, 0))
            for (int i = 0; i < K; i++) if (hit >> i & 1) push(out, n, qs[i], 1);
    }
    for (int i = 0; i < K; i++) {                         /* tails: n in (common, nmax[i]] */
        for (u64 n = common + 1; n <= nmax[i]; n++) {
            F[i] = redc2((u128)F[i] * nM[i], m[i], minv[i]);
            nM[i] = addmod(nM[i], one[i], m[i]);
            if (F[i] == minus1[i]) push(out, n, qs[i], 1);
        }
        out->primes++;
    }
}

/* ---------------- independent segmented sieve */
static u64 *BASE; static size_t NBASE;
typedef struct { u64 lo, hi; } blk_t;
static blk_t *BLK; static size_t NBLK;
static _Atomic size_t next_blk;

static void *worker(void *arg) {
    buf_t *out = arg;
    size_t cap = 0; u64 *comp = NULL;                     /* bit i-ilo set <=> 2i+1 composite */
    u64 batch[K]; int nb = 0;
    for (;;) {
        size_t b = atomic_fetch_add(&next_blk, 1);
        if (b >= NBLK) break;
        u64 lo = BLK[b].lo, hi = BLK[b].hi;               /* numbers in [lo, hi) */
        u64 ilo = lo / 2, ihi = hi / 2;                   /* odd v = 2i+1 in [lo, hi) <-> i in [ilo, ihi) */
        size_t len = (size_t)(ihi - ilo), nw = (len + 63) / 64;
        if (nw > cap) { cap = nw; comp = realloc(comp, cap * sizeof(u64)); }
        memset(comp, 0, nw * sizeof(u64));
        for (size_t i = 1; i < NBASE; i++) {              /* odd base primes p (BASE[0] = 2) */
            u64 p = BASE[i];
            if (p * p >= hi) break;
            u64 s = p * p;                                /* odd */
            if (s < lo) { s = lo + (p - lo % p) % p; if (!(s & 1)) s += p; }  /* least odd multiple >= lo */
            for (u64 j = s / 2 - ilo; j < len; j += p) comp[j >> 6] |= (u64)1 << (j & 63);  /* index step p <-> v step 2p */
        }
        for (size_t w = 0; w < nw; w++) {
            u64 bits = ~comp[w];
            if (w == nw - 1 && (len & 63)) bits &= ((u64)1 << (len & 63)) - 1;
            while (bits) {
                u64 i = ilo + 64 * w + (u64)__builtin_ctzll(bits);
                bits &= bits - 1;
                u64 v = 2 * i + 1;
                if (v < 3) continue;
                if (v <= SQ) { process_small(v, out); continue; }
                batch[nb++] = v;
                if (nb == K) { process_large_batch(batch, out); nb = 0; }
            }
        }
    }
    for (int i = 0; i < nb; i++) process_large_one(batch[i], out);
    free(comp);
    return NULL;
}

static int cmp(const void *a, const void *b) {
    const hit_t *x = a, *y = b;
    if (x->n != y->n) return x->n < y->n ? -1 : 1;
    return x->q < y->q ? -1 : (x->q > y->q);
}

int main(int argc, char **argv) {
    if (argc < 4) { fprintf(stderr, "usage: %s X THREADS OUT\n", argv[0]); return 1; }
    X = strtoull(argv[1], NULL, 10); NT = atoi(argv[2]);
    if (X < 10 || X > (1ull << 62)) return 1;
    QTOP = (X - 1) / 2;                                   /* q > (X-1)/2 has nmax <= 1 */
    SQ = 1; while ((SQ + 1) * (SQ + 1) <= X - 1) SQ++;
    u64 bl = 1; while (bl * bl <= QTOP) bl++;
    unsigned char *s = calloc(bl + 1, 1);
    BASE = malloc((bl + 1) * sizeof(u64)); NBASE = 0;
    for (u64 i = 2; i <= bl; i++) if (!s[i]) { BASE[NBASE++] = i; for (u64 j = i * i; j <= bl; j += i) s[j] = 1; }
    free(s);
    size_t capb = 1024; BLK = malloc(capb * sizeof(blk_t)); NBLK = 0;
    for (u64 lo = 2; lo <= QTOP;) {
        u64 len = lo / 512; if (len < 4096) len = 4096; if (len > (1u << 24)) len = 1u << 24;
        u64 hi = lo + len; if (hi > QTOP + 1) hi = QTOP + 1;
        if (NBLK == capb) { capb *= 2; BLK = realloc(BLK, capb * sizeof(blk_t)); }
        BLK[NBLK++] = (blk_t){lo, hi}; lo = hi;
    }
    {   /* self-check: the blocks cover every odd number 3 <= v <= QTOP exactly once */
        u64 cover = 0;
        for (size_t b = 0; b < NBLK; b++) cover += BLK[b].hi / 2 - BLK[b].lo / 2;
        if (cover != (QTOP - 1) / 2) { fprintf(stderr, "block cover check failed\n"); return 2; }
    }
    pthread_t *th = malloc(NT * sizeof(pthread_t)); buf_t *bufs = calloc(NT, sizeof(buf_t));
    for (int i = 0; i < NT; i++) pthread_create(&th[i], NULL, worker, &bufs[i]);
    for (int i = 0; i < NT; i++) pthread_join(th[i], NULL);
    size_t tot = 0; u64 primes = 0;
    for (int i = 0; i < NT; i++) { tot += bufs[i].len; primes += bufs[i].primes; }
    hit_t *all = malloc((tot + 1) * sizeof(hit_t)); size_t k = 0;
    for (int i = 0; i < NT; i++) { memcpy(all + k, bufs[i].a, bufs[i].len * sizeof(hit_t)); k += bufs[i].len; }
    qsort(all, tot, sizeof(hit_t), cmp);
    FILE *fo = fopen(argv[3], "w");
    fprintf(fo, "# verify_sweep X=%llu (independent implementation)\n", (unsigned long long)X);
    for (size_t i = 0; i < tot; i++) fprintf(fo, "%llu %llu %u\n", (unsigned long long)all[i].n, (unsigned long long)all[i].q, all[i].v);
    fclose(fo);
    fprintf(stderr, "verify_sweep X=%llu: odd primes q <= (X-1)/2 processed: %llu, pairs: %zu\n",
            (unsigned long long)X, (unsigned long long)primes, tot);
    return 0;
}
