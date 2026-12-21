/*
 * brute.c -- definition-level check for Erdos problem #1073.
 *
 * For every odd composite u < X, decide directly whether u | n!+1 for some n, and list
 * all such n.  The only mathematics used is Lemma 1 of proof.md: a witness n satisfies
 * n < P^-(u) (least prime factor of u), since otherwise P^-(u) | n! and P^-(u) | n!+1.
 * We also skip n with n!+1 < u (then u cannot divide n!+1 > 0).  Even u are skipped:
 * n!+1 is odd for n >= 2 and equals 2 for n <= 1.
 * Arithmetic: plain 64-bit integers (u < 2^32 * 2^20 keeps f*n < 2^64; we require
 * X <= 2^40 so that f < 2^40 and n < 2^20).
 *
 * Usage: brute X THREADS OUTFILE      (output lines: "u n1,n2,...")
 */
#include <pthread.h>
#include <stdatomic.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef uint64_t u64;
static u64 X; static int NT;
static uint32_t *P; static size_t NP;          /* primes up to sqrt(X) */
#define SEG (1u << 20)
static _Atomic u64 next_seg;

typedef struct { u64 *u; char **w; size_t len, cap; u64 steps; } out_t;

static void add(out_t *o, u64 u, const char *wit) {
    if (o->len == o->cap) {
        o->cap = o->cap ? 2 * o->cap : 1024;
        o->u = realloc(o->u, o->cap * sizeof(u64)); o->w = realloc(o->w, o->cap * sizeof(char *));
    }
    o->u[o->len] = u; o->w[o->len] = strdup(wit); o->len++;
}

static void *worker(void *arg) {
    out_t *o = arg;
    uint32_t *lpf = malloc(SEG * sizeof(uint32_t));
    for (;;) {
        u64 lo = atomic_fetch_add(&next_seg, SEG);
        if (lo >= X) break;
        u64 hi = lo + SEG; if (hi > X) hi = X;
        memset(lpf, 0, SEG * sizeof(uint32_t));
        for (size_t i = 0; i < NP; i++) {              /* least prime factor by sieving */
            u64 p = P[i];
            if (p * p >= hi) break;
            u64 s = p * p; if (s < lo) s = ((lo + p - 1) / p) * p;
            for (u64 m = s; m < hi; m += p) if (!lpf[m - lo]) lpf[m - lo] = (uint32_t)p;
        }
        for (u64 u = lo | 1; u < hi; u += 2) {
            if (u < 9) continue;
            u64 p = lpf[u - lo];
            if (!p) continue;                           /* u is prime */
            /* smallest n with n!+1 >= u, and f = n! (exact, small) */
            u64 n = 1, f = 1;
            while (f + 1 < u) { n++; f *= n; }
            if (n >= p) continue;                       /* no admissible witness */
            f %= u;
            char wit[256]; wit[0] = 0; int any = 0;
            for (;;) {
                if (f == u - 1) {
                    char t[32]; snprintf(t, sizeof t, any ? ",%llu" : "%llu", (unsigned long long)n);
                    strncat(wit, t, sizeof wit - strlen(wit) - 1); any = 1;
                }
                if (n + 1 >= p) break;
                n++;
                f = (f * n) % u;                        /* f < 2^40, n < 2^20 */
                o->steps++;
            }
            if (any) add(o, u, wit);
        }
    }
    free(lpf);
    return NULL;
}

int main(int argc, char **argv) {
    if (argc < 4) { fprintf(stderr, "usage: %s X THREADS OUT\n", argv[0]); return 1; }
    X = strtoull(argv[1], NULL, 10); NT = atoi(argv[2]);
    if (X > (1ull << 40)) { fprintf(stderr, "X too large for 64-bit arithmetic here\n"); return 1; }
    u64 r = 1; while (r * r < X) r++;
    char *s = calloc(r + 1, 1); P = malloc((r + 1) * sizeof(uint32_t)); NP = 0;
    for (u64 i = 2; i <= r; i++) if (!s[i]) { P[NP++] = (uint32_t)i; for (u64 j = i * i; j <= r; j += i) s[j] = 1; }
    free(s);
    pthread_t *th = malloc(NT * sizeof(pthread_t)); out_t *o = calloc(NT, sizeof(out_t));
    for (int i = 0; i < NT; i++) pthread_create(&th[i], NULL, worker, &o[i]);
    for (int i = 0; i < NT; i++) pthread_join(th[i], NULL);
    size_t tot = 0; u64 steps = 0;
    for (int i = 0; i < NT; i++) { tot += o[i].len; steps += o[i].steps; }
    /* merge (each thread's list is increasing within segments; just sort) */
    typedef struct { u64 u; char *w; } rec_t;
    rec_t *all = malloc((tot + 1) * sizeof(rec_t)); size_t k = 0;
    for (int i = 0; i < NT; i++) for (size_t j = 0; j < o[i].len; j++) all[k++] = (rec_t){o[i].u[j], o[i].w[j]};
    int cmpu(const void *a, const void *b);
    qsort(all, tot, sizeof(rec_t), cmpu);
    FILE *fo = fopen(argv[3], "w");
    fprintf(fo, "# brute X=%llu: composite u < X with all witnesses n (u | n!+1)\n", (unsigned long long)X);
    for (size_t i = 0; i < tot; i++) fprintf(fo, "%llu %s\n", (unsigned long long)all[i].u, all[i].w);
    fclose(fo);
    fprintf(stderr, "brute X=%llu: A(X)=%zu, steps=%llu\n", (unsigned long long)X, tot, (unsigned long long)steps);
    return 0;
}

int cmpu(const void *a, const void *b) {
    u64 x = *(const u64 *)a, y = *(const u64 *)b;
    return x < y ? -1 : (x > y);
}
