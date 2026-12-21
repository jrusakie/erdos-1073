/*
 * check_table.c -- independent re-verification of a final table data/list_X.txt.
 *
 * For every line "u w1,w2,... p1^e1*p2^e2*..." it checks, with exact integer arithmetic
 * (unsigned __int128 products, no floating point):
 *   (1) the factorization multiplies to u, every listed factor is prime (deterministic
 *       Miller-Rabin, bases 2..37, valid for all n < 3.3e24) and Omega(u) >= 2, so u is composite;
 *   (2) for every listed witness n: n! + 1 == 0 (mod u), computed as prod_{i<=n} i mod u;
 *   (3) every witness n is < the least prime factor of u (Lemma 1; a consistency check);
 *   (4) u < X, the lines are strictly increasing in u, and the number of lines equals the
 *       count announced on stdout of combine (passed as EXPECTED, optional).
 * This certifies that every listed u belongs to the set counted by A(X). It does not
 * certify completeness (that is the job of the sweep / verify_sweep / brute comparison).
 *
 * Usage: check_table LISTFILE X THREADS [EXPECTED]
 * Compile: clang -O3 -Wall -Wextra -pthread -o code/bin/check_table code/check_table.c
 */
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef unsigned long long u64;
typedef unsigned __int128 u128;

#define MAXF 64
#define MAXW 16
typedef struct { u64 u; int nw; u64 w[MAXW]; int nf; u64 p[MAXF]; int e[MAXF]; } row_t;

static row_t *rows;
static long nrows;
static long next_row = 0;
static pthread_mutex_t mtx = PTHREAD_MUTEX_INITIALIZER;
static long bad = 0;

static u64 mulmod(u64 a, u64 b, u64 m) { return (u64)((u128)a * b % m); }
static u64 powmod(u64 a, u64 e, u64 m) {
    u64 r = 1 % m; a %= m;
    while (e) { if (e & 1) r = mulmod(r, a, m); a = mulmod(a, a, m); e >>= 1; }
    return r;
}
static int is_prime_u64(u64 n) {
    static const u64 bases[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    if (n < 2) return 0;
    for (int i = 0; i < 12; i++) { if (n == bases[i]) return 1; if (n % bases[i] == 0) return 0; }
    u64 d = n - 1; int s = 0;
    while ((d & 1) == 0) { d >>= 1; s++; }
    for (int i = 0; i < 12; i++) {
        u64 x = powmod(bases[i], d, n);
        if (x == 1 || x == n - 1) continue;
        int ok = 0;
        for (int r = 1; r < s; r++) { x = mulmod(x, x, n); if (x == n - 1) { ok = 1; break; } }
        if (!ok) return 0;
    }
    return 1;
}

static void fail(const row_t *r, const char *why) {
    pthread_mutex_lock(&mtx);
    bad++;
    fprintf(stderr, "FAIL u=%llu: %s\n", r->u, why);
    pthread_mutex_unlock(&mtx);
}

static void check_row(const row_t *r) {
    /* (1) factorization */
    u128 prod = 1; int omega_mult = 0; u64 lpf = UINT64_MAX;
    for (int i = 0; i < r->nf; i++) {
        if (!is_prime_u64(r->p[i])) { fail(r, "factor not prime"); return; }
        if (r->p[i] < lpf) lpf = r->p[i];
        for (int k = 0; k < r->e[i]; k++) {
            prod *= r->p[i]; omega_mult++;
            if (prod > (u128)UINT64_MAX) { fail(r, "factorization overflows"); return; }
        }
    }
    if (prod != r->u) { fail(r, "factorization does not multiply to u"); return; }
    if (omega_mult < 2) { fail(r, "u is not composite"); return; }
    /* (2), (3) witnesses */
    if (r->nw < 1) { fail(r, "no witness"); return; }
    for (int j = 0; j < r->nw; j++) {
        u64 n = r->w[j];
        if (n >= lpf) { fail(r, "witness >= least prime factor"); return; }
        u64 f = 1 % r->u;
        for (u64 i = 2; i <= n; i++) f = mulmod(f, i, r->u);
        if ((f + 1) % r->u != 0) { fail(r, "n!+1 not divisible by u"); return; }
    }
}

static void *worker(void *arg) {
    (void)arg;
    for (;;) {
        pthread_mutex_lock(&mtx);
        long i = next_row; next_row += 64;
        pthread_mutex_unlock(&mtx);
        if (i >= nrows) break;
        long end = i + 64 < nrows ? i + 64 : nrows;
        for (long k = i; k < end; k++) check_row(&rows[k]);
    }
    return NULL;
}

int main(int argc, char **argv) {
    if (argc < 4) { fprintf(stderr, "usage: check_table LISTFILE X THREADS [EXPECTED]\n"); return 1; }
    const char *path = argv[1];
    u64 X = strtoull(argv[2], NULL, 10);
    int T = atoi(argv[3]);
    long expected = argc > 4 ? atol(argv[4]) : -1;
    FILE *fp = fopen(path, "r");
    if (!fp) { perror(path); return 1; }
    long cap = 1 << 16; rows = malloc(cap * sizeof *rows); nrows = 0;
    char line[4096]; long lineno = 0; u64 prev = 0;
    while (fgets(line, sizeof line, fp)) {
        lineno++;
        if (line[0] == '#' || line[0] == '\n') continue;
        if (nrows == cap) { cap *= 2; rows = realloc(rows, cap * sizeof *rows); }
        row_t *r = &rows[nrows];
        memset(r, 0, sizeof *r);
        char *s1 = strtok(line, " \t\n"), *s2 = strtok(NULL, " \t\n"), *s3 = strtok(NULL, " \t\n");
        if (!s1 || !s2 || !s3) { fprintf(stderr, "parse error line %ld\n", lineno); return 2; }
        r->u = strtoull(s1, NULL, 10);
        if (r->u >= X) { fprintf(stderr, "u >= X at line %ld\n", lineno); return 2; }
        if (nrows > 0 && r->u <= prev) { fprintf(stderr, "not increasing at line %ld\n", lineno); return 2; }
        prev = r->u;
        for (char *t = strtok(s2, ","); t; t = strtok(NULL, ",")) {
            if (r->nw == MAXW) { fprintf(stderr, "too many witnesses line %ld\n", lineno); return 2; }
            r->w[r->nw++] = strtoull(t, NULL, 10);
        }
        /* factorization: p^e*q*... (re-tokenize s3 by hand: strtok state was reused) */
        char *f = s3;
        while (*f) {
            char *end;
            u64 p = strtoull(f, &end, 10);
            int e = 1;
            if (*end == '^') { e = (int)strtol(end + 1, &end, 10); }
            if (r->nf == MAXF) { fprintf(stderr, "too many factors line %ld\n", lineno); return 2; }
            r->p[r->nf] = p; r->e[r->nf] = e; r->nf++;
            if (*end == '*') end++;
            else if (*end != '\0') { fprintf(stderr, "bad factorization line %ld\n", lineno); return 2; }
            f = end;
        }
        nrows++;
    }
    fclose(fp);
    pthread_t th[256];
    if (T < 1) T = 1;
    if (T > 256) T = 256;
    for (int i = 0; i < T; i++) pthread_create(&th[i], NULL, worker, NULL);
    for (int i = 0; i < T; i++) pthread_join(th[i], NULL);
    printf("check_table %s X=%llu: %ld rows, %ld failures", path, X, nrows, bad);
    if (expected >= 0) printf(", expected count %ld: %s", expected, expected == nrows ? "OK" : "MISMATCH");
    printf("\n");
    return (bad || (expected >= 0 && expected != nrows)) ? 1 : 0;
}
