/*
 * model_naive.c -- naive reference for code/model.c (proof.md section 4), for x up to 4e9.
 *
 * It factors every u < X coprime to 6 with a segmented sieve and evaluates the model weight
 * from its definition: for u = p1^e1 ... pk^ek (p1 < ... < pk),
 *     W(u)  = sum over 1 <= n < p1 with n!+1 >= u of  prod_i P_{p_i}(n) p_i^-(e_i - 1),
 *     W0(u) = the same sum over all 1 <= n < p1,
 * with P_p(n) = 1 if n = p-1, [p = 3 mod 4]/2 if n = (p-1)/2, and 1/p otherwise.  The product
 * equals 1/u except at the indices n = p_i - 1 and n = (p_i - 1)/2; those (at most 2k) are
 * evaluated one by one and the remaining indices are counted.  None of the closed forms, prime
 * sums or Lucy tables of model.c is used.
 *
 * Output: the format of code/bin/model (E2 Esq E3 E4 E5 E6 Etotal for W, then the same for W0)
 * for x on the grid {1, 2, 5} * 10^k up to X.  Single-threaded; about a minute for X = 2e9.
 *
 * Usage: model_naive X       Compile: clang -O3 -o code/bin/model_naive code/model_naive.c -lm
 */
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef uint64_t u64;
#define BL (1u << 20)                     /* block length */
#define KF 12                             /* room for the distinct primes of u < 2^32 */

typedef struct { double s, c; } Acc;      /* compensated sum */
static void acc_add(Acc *A, double x) {
    double y = x - A->c, t = A->s + y;
    A->c = (t - A->s) - y;
    A->s = t;
}

static double Pw(u64 p, u64 n) {          /* P_p(n), 1 <= n <= p-1 */
    if (n == p - 1) return 1.0;
    if (2 * n == p - 1) return (p % 4 == 3) ? 0.5 : 0.0;
    return 1.0 / (double)p;
}

static uint32_t rem[BL];
static uint8_t cnt[BL], ex[BL][KF];
static uint32_t fac[BL][KF];
static Acc TOT[2][7];                     /* [0] = W, [1] = W0; classes pq, p^2, 3, 4, 5, >=6 */
static double BLK[2][7];                  /* sums inside the current block */

static void flush(void) {
    for (int w = 0; w < 2; w++)
        for (int c = 0; c < 6; c++) { acc_add(&TOT[w][c], BLK[w][c]); BLK[w][c] = 0; }
}
static void print_row(u64 x) {
    flush();
    printf("%llu", (unsigned long long)x);
    for (int w = 0; w < 2; w++) {
        double tot = 0;
        for (int c = 0; c < 6; c++) { printf(" %.6f", TOT[w][c].s); tot += TOT[w][c].s; }
        printf(" %.6f", tot);
    }
    printf("\n");
    fflush(stdout);
}

int main(int argc, char **argv) {
    if (argc < 2) { fprintf(stderr, "usage: model_naive X\n"); return 1; }
    u64 X = (u64)strtod(argv[1], NULL);
    if (X < 100 || X > 4000000000ULL) { fprintf(stderr, "need 100 <= X <= 4e9\n"); return 1; }

    u64 r = (u64)sqrt((double)X) + 2;     /* primes up to sqrt(X) */
    uint8_t *comp = calloc(r + 1, 1);
    uint32_t *pr = malloc((r + 1) * sizeof *pr);
    long npr = 0;
    for (u64 i = 2; i <= r; i++) {
        if (comp[i]) continue;
        if (i >= 5) pr[npr++] = (uint32_t)i;
        for (u64 j = i * i; j <= r; j += i) comp[j] = 1;
    }
    u64 F1[21];                           /* F1[n] = n!+1 */
    u64 f = 1;
    F1[0] = 2;
    for (int n = 1; n <= 20; n++) { f *= (u64)n; F1[n] = f + 1; }

    u64 grid[64];
    int ng = 0;
    static const u64 mult[] = {1, 2, 5};
    for (u64 p10 = 100; p10 <= X; p10 *= 10)
        for (int mi = 0; mi < 3; mi++) if (mult[mi] * p10 <= X) grid[ng++] = mult[mi] * p10;
    int gi = 0;

    printf("# x E2 Esq E3 E4 E5 E6 Etotal U2 Usq U3 U4 U5 U6 Utotal   (naive)\n");
    for (u64 b = 0; b < X; b += BL) {
        u64 len = (X - b < BL) ? X - b : BL;
        for (u64 i = 0; i < len; i++) { rem[i] = (uint32_t)(b + i); cnt[i] = 0; }
        for (long j = 0; j < npr; j++) {
            u64 p = pr[j];
            if (p * p >= b + len) break;
            for (u64 v = ((b + p - 1) / p) * p; v < b + len; v += p) {
                u64 i = v - b;
                if (v % 2 == 0 || v % 3 == 0) continue;
                uint8_t e = 0;
                while (rem[i] % p == 0) { rem[i] /= (uint32_t)p; e++; }
                fac[i][cnt[i]] = (uint32_t)p; ex[i][cnt[i]] = e; cnt[i]++;
            }
        }
        for (u64 i = 0; i < len; i++) {
            u64 u = b + i;
            while (gi < ng && grid[gi] == u) print_row(grid[gi++]);   /* sums over u' < x */
            if (u < 25 || u % 2 == 0 || u % 3 == 0) continue;
            int k = cnt[i];
            if (rem[i] > 1) { fac[i][k] = rem[i]; ex[i][k] = 1; k++; }
            int omega = 0;
            for (int s = 0; s < k; s++) omega += ex[i][s];
            if (omega < 2) continue;
            int c = (omega == 2) ? (k == 2 ? 0 : 1) : (omega >= 6 ? 5 : omega - 1);
            u64 p1 = fac[i][0];
            int n0 = 1;
            while (F1[n0] < u) n0++;          /* n!+1 >= u  <=>  n >= n0 */
            u64 cand[2 * KF];
            int nc = 0;
            for (int s = 0; s < k; s++) {
                u64 p = fac[i][s], c1 = p - 1, c2 = (p - 1) / 2;
                u64 cc[2] = {c1, c2};
                for (int z = 0; z < 2; z++) {
                    if (cc[z] < 1 || cc[z] > p1 - 1) continue;
                    int dup = 0;
                    for (int y = 0; y < nc; y++) dup |= (cand[y] == cc[z]);
                    if (!dup) cand[nc++] = cc[z];
                }
            }
            double wT = 0, wU = 0, invu = 1.0 / (double)u;
            long cU = (long)p1 - 1, cT = (p1 - 1 >= (u64)n0) ? (long)(p1 - (u64)n0) : 0;
            for (int y = 0; y < nc; y++) {
                double prod = 1;
                for (int s = 0; s < k; s++) {
                    u64 p = fac[i][s];
                    prod *= Pw(p, cand[y]);
                    for (int e = 1; e < ex[i][s]; e++) prod /= (double)p;
                }
                wU += prod; cU--;
                if (cand[y] >= (u64)n0) { wT += prod; cT--; }
            }
            wU += (double)cU * invu;
            wT += (double)cT * invu;
            BLK[0][c] += wT;
            BLK[1][c] += wU;
        }
        flush();
    }
    while (gi < ng) print_row(grid[gi++]);
    return 0;
}
