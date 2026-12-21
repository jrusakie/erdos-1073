/*
 * verify_sweep.c -- independent re-implementation of stage 1 (sweep.c), for checking.
 *
 * Deliberately different from sweep.c in every component that could hide an error:
 *   - primes: its own segmented sieve (one byte per odd number, different indexing);
 *   - range: every prime q <= (X-1)/2, every n from 1 (no shortcut n0(q), no Q_MAX);
 *   - arithmetic: integer Montgomery multiplication only (no floating point at all).
 * It writes the pair list in the same format as sweep.c, so the two outputs can be
 * compared byte for byte (after the header line).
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
typedef struct { u64 m, minv, r2; } mont_t;   /* minv = -m^{-1} mod 2^64, r2 = R^2 mod m */

static inline u64 redc(u128 t, const mont_t *M) {      /* t < m*R  ->  t*R^{-1} mod m */
    u64 k = (u64)t * M->minv;
    u128 s = t + (u128)k * M->m;                          /* divisible by 2^64; s < 2 m R */
    u64 r = (u64)(s >> 64);
    return r >= M->m ? r - M->m : r;
}
static inline u64 mmul(u64 a, u64 b, const mont_t *M) { return redc((u128)a * b, M); }
static void mont_init(mont_t *M, u64 m) {
    u64 inv = m;                                          /* Newton: inv = m^{-1} mod 2^64 */
    for (int i = 0; i < 6; i++) inv *= 2 - m * inv;
    M->m = m; M->minv = (u64)0 - inv;
    u128 r = ((u128)1 << 64) % m;                         /* R mod m */
    M->r2 = (u64)((r * r) % m);
}
static inline u64 to_mont(u64 a, const mont_t *M) { return mmul(a % M->m, M->r2, M); }
static inline u64 from_mont(u64 a, const mont_t *M) { return redc((u128)a, M); }

/* ---------------- output */
typedef struct { u64 n, q; unsigned v; } hit_t;
typedef struct { hit_t *a; size_t len, cap; u64 primes; } buf_t;
static void push(buf_t *b, u64 n, u64 q, unsigned v) {
    if (b->len == b->cap) { b->cap = b->cap ? 2 * b->cap : 4096; b->a = realloc(b->a, b->cap * sizeof(hit_t)); }
    b->a[b->len++] = (hit_t){n, q, v};
}

/* ---------------- one prime */
static void process_prime(u64 q, buf_t *out) {
    u64 nmax = (X - 1) / q;
    if (nmax > q - 1) nmax = q - 1;
    if (q <= SQ) {                       /* q*q <= X-1: work modulo q^a, a maximal with q^a <= X-1 */
        u64 m = q; unsigned a = 1;
        while ((u128)m * q <= X - 1) { m *= q; a++; }
        mont_t M; mont_init(&M, m);
        u64 F = to_mont(1, &M), one = to_mont(1, &M);
        for (u64 n = 1; n <= nmax; n++) {
            F = mmul(F, to_mont(n, &M), &M);              /* F = n! (Montgomery form) */
            u64 f = from_mont(F, &M);
            u64 y = (f + 1) % m;                         /* n!+1 mod q^a */
            if (y % q == 0) {
                unsigned v = 0;
                if (y == 0) v = a; else { while (y % q == 0) { y /= q; v++; } }
                push(out, n, q, v);
            }
        }
        (void)one;
        u64 f = from_mont(F, &M);                         /* nmax = q-1 here: Wilson */
        if ((f + 1) % q != 0) { fprintf(stderr, "Wilson failed at q=%llu\n", (unsigned long long)q); exit(3); }
    } else {
        mont_t M; mont_init(&M, q);
        u64 F = to_mont(1, &M), minus1 = to_mont(q - 1, &M);
        for (u64 n = 1; n <= nmax; n++) {
            F = mmul(F, to_mont(n, &M), &M);
            if (F == minus1) push(out, n, q, 1);
        }
    }
    out->primes++;
}

/* ---------------- independent segmented sieve */
static u64 *BASE; static size_t NBASE;
typedef struct { u64 lo, hi; } blk_t;
static blk_t *BLK; static size_t NBLK;
static _Atomic size_t next_blk;

static void *worker(void *arg) {
    buf_t *out = arg;
    size_t cap = 0; unsigned char *comp = NULL;
    for (;;) {
        size_t b = atomic_fetch_add(&next_blk, 1);
        if (b >= NBLK) break;
        u64 lo = BLK[b].lo, hi = BLK[b].hi;               /* numbers in [lo, hi) */
        size_t len = (size_t)(hi - lo);
        if (len > cap) { cap = len; comp = realloc(comp, cap); }
        memset(comp, 0, len);
        for (size_t i = 0; i < NBASE; i++) {
            u64 p = BASE[i];
            if (p * p >= hi) break;
            u64 s = p * p;
            if (s < lo) s = lo + (p - lo % p) % p;
            for (u64 j = s; j < hi; j += p) comp[j - lo] = 1;
        }
        for (u64 v = lo; v < hi; v++) {
            if (v < 3 || !(v & 1) || comp[v - lo]) continue;
            process_prime(v, out);
        }
    }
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
