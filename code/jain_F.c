/*
 * jain_F.c -- B. Jain's finite sum F(x) ([Ja26, section 5], the formula before his Table 1),
 * as we read it from the text layer of his PDF (proof.md section 4.1), for x up to 1e9.
 *
 * For primes p < q with pq < x:
 *     R(p,q)/((p-1)(q-1))                                   (generic indices)
 *   + 1_{p>=5} 1_{(p-1)!+1 >= pq} / (q-1)                   (Wilson, n = p-1)
 *   + 1_{p=3 mod 4, p>3} 1_{((p-1)/2)!+1 >= pq} / (2(q-1))  (n = (p-1)/2)
 *   + 1_{q=3 mod 4, q<2p} / (2(p-1))                        (n = (q-1)/2; no factorial condition)
 * and for primes p with p^2 < x:
 *     R(p,p)/(p(p-1)) + 1_{p>=5} 1_{(p-1)!+1 >= p^2} / p + 1_{p=3 mod 4, p>3} 1_{((p-1)/2)!+1 >= p^2} / (2p),
 * where R(p,q) = #{1 <= n < p : n!+1 >= pq} and the sums run over all primes (p = 2 included).
 * Output for x = 10^4, ..., XMAX: F(x), and the two terms of the last family that no witness
 * can produce (u = 6 and u = 35, where n!+1 < u).  Compare with [Ja26, Table 1]: 18.5, 49.5,
 * 122.8, 297.1, 720.0, 1771.4 for x = 10^4, ..., 10^9.
 *
 * Usage: jain_F [XMAX]   (default 1e9; one thread, a few seconds, about 300 MB)
 * Compile: clang -O2 -o code/bin/jain_F code/jain_F.c -lm
 */
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef uint64_t u64;
static uint32_t *P;           /* primes up to L */
static double *SQ;            /* SQ[i] = sum_{j<=i} 1/(P[j]-1) */
static long NP;

static long pi_le(u64 t) {    /* #{primes <= t} */
    long lo = 0, hi = NP;
    while (lo < hi) { long m = (lo + hi) / 2; if (P[m] <= t) lo = m + 1; else hi = m; }
    return lo;
}
static double sq_range(u64 a, u64 b) {   /* sum of 1/(q-1) over primes q in (a, b] */
    if (b <= a) return 0;
    long i = pi_le(a), j = pi_le(b);
    return (j ? SQ[j - 1] : 0) - (i ? SQ[i - 1] : 0);
}
static u64 FB[64];            /* FB[k] = k!+1, saturated at 2^63 */
static u64 fb(u64 k) { return k < 64 ? FB[k] : FB[63]; }

int main(int argc, char **argv) {
    u64 XMAX = argc > 1 ? (u64)strtod(argv[1], NULL) : 1000000000ULL;
    if (XMAX < 10000 || XMAX > 1000000000ULL) { fprintf(stderr, "need 1e4 <= XMAX <= 1e9\n"); return 1; }
    u64 L = XMAX / 5 + 10;    /* q <= (x-1)/p with p >= 5; p = 2, 3 only need q < 2p */
    uint8_t *comp = calloc(L + 1, 1);
    if (!comp) { perror("calloc"); return 1; }
    for (u64 i = 2; i * i <= L; i++) if (!comp[i]) for (u64 j = i * i; j <= L; j += i) comp[j] = 1;
    NP = 0;
    for (u64 i = 2; i <= L; i++) NP += !comp[i];
    P = malloc(NP * sizeof *P); SQ = malloc(NP * sizeof *SQ);
    if (!P || !SQ) { perror("malloc"); return 1; }
    double s = 0, c = 0; long k = 0;
    for (u64 i = 2; i <= L; i++)
        if (!comp[i]) {
            double y = 1.0 / (double)(i - 1) - c, t = s + y;   /* compensated sum */
            c = (t - s) - y; s = t;
            P[k] = (uint32_t)i; SQ[k] = s; k++;
        }
    free(comp);
    u64 f = 1; FB[0] = 2;
    for (int n = 1; n < 64; n++) {
        if (f > (1ULL << 63) / (u64)n) f = 1ULL << 63; else f *= (u64)n;
        FB[n] = f >= (1ULL << 63) ? f : f + 1;
    }

    printf("# x F(x) [Ja26 formula]   untruncated terms at u = 6 and u = 35\n");
    for (u64 x = 10000; x <= XMAX; x *= 10) {
        u64 xm = x - 1;
        double F = 0, bad = 0;
        for (long i = 0; i < NP; i++) {
            u64 p = P[i];
            if (p * p > xm) break;
            /* squares p^2 < x */
            u64 u = p * p;
            long R = 0;
            for (u64 n = 1; n < p; n++) R += (fb(n) >= u);
            F += (double)R / (double)(p * (p - 1));
            if (p >= 5 && fb(p - 1) >= u) F += 1.0 / (double)p;
            if (p % 4 == 3 && p > 3 && fb((p - 1) / 2) >= u) F += 0.5 / (double)p;
            /* pairs p < q, pq < x */
            u64 Q = xm / p;
            /* n = (q-1)/2 family: q = 3 mod 4, p < q < 2p, no factorial condition */
            u64 qtop = (2 * p - 1 < Q) ? 2 * p - 1 : Q;
            for (long j = i + 1; j < NP && P[j] <= qtop; j++)
                if (P[j] % 4 == 3) {
                    F += 0.5 / (double)(p - 1);
                    u64 n = (P[j] - 1) / 2;
                    if (fb(n) < p * P[j]) bad += 0.5 / (double)(p - 1);   /* no witness possible */
                }
            if (p < 5) continue;                  /* the other terms vanish for p = 2, 3 */
            /* Wilson: q <= ((p-1)!+1)/p */
            u64 W = fb(p - 1) / p;
            F += sq_range(p, W < Q ? W : Q);
            /* n = (p-1)/2 */
            if (p % 4 == 3) {
                u64 H = fb((p - 1) / 2) / p;
                F += 0.5 * sq_range(p, H < Q ? H : Q);
            }
            /* generic: R(p,q) = p - n0(pq), n0(u) = min{n : n!+1 >= u}; n0 = kk for
               B_{kk-1} < pq <= B_kk, i.e. q in (B_{kk-1}/p, B_kk/p] */
            for (u64 kk = 2; kk <= p - 1; kk++) {
                u64 lo = fb(kk - 1) / p, hi = fb(kk) / p;
                if (lo < p) lo = p;
                if (hi > Q) hi = Q;
                if (lo >= Q) break;
                F += (double)(p - kk) / (double)(p - 1) * sq_range(lo, hi);
            }
        }
        printf("%llu %.4f %.4f\n", (unsigned long long)x, F, bad);
    }
    return 0;
}
