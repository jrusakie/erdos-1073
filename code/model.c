/*
 * model.c -- finite-x prediction of the heuristic model (proof.md section 4).
 *
 * The model is the one of B. Jain (Zenodo 10.5281/zenodo.25141004, section 5); this is an
 * independent implementation used to test it against the new data (x up to 1e14 and beyond).
 *
 * For a prime p and 1 <= n <= p-1 put
 *     P_p(n) = 1                   if n = p-1                (Wilson),
 *            = [p = 3 mod 4] / 2   if n = (p-1)/2            ((n!)^2 = (-1)^((p+1)/2) mod p),
 *            = 1/p                 otherwise,
 * the "probability" that p | n!+1, independently over primes.  For a squarefree u with
 * primes p1 < p2 < ... < ps the expected number of witnesses (n < p1) is
 *     W(u) = sum_{n < p1} prod_i P_{p_i}(n)
 *          = a(p1)/(p2...ps) + corrections at n = (p_i - 1)/2 < p1   (i >= 2),
 *     a(p) = sum_{n<p} P_p(n) = 2 - 3/p + [p = 3 mod 4]/2,
 * and P(u in the set) = W(u) up to second-order terms (negligible after summation).
 * For prime powers: p^2 | n!+1 has conditional probability 1/p given p | n!+1.
 *
 * Output, for x on a grid:  E2 (pq), Esq (p^2), E3 (three prime factors, incl. p^2 q, p q^2,
 * p^3), E4, E5 (squarefree), total.  p = 2, 3 are excluded (n!+1 is odd for n >= 2, and
 * 3 | n!+1 with n < 3 forces n!+1 = 3).  Sums over the largest prime use S(t) = sum_{q<=t} 1/q,
 * exact from a sieve for t <= T0 = 1e8 and S(T0) + loglog t - loglog T0 beyond.
 *
 * Usage: model XMAX     Compile: clang -O3 -o code/bin/model code/model.c -lm
 */
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

static uint32_t *P;       /* primes up to T0 */
static double *SP;        /* SP[i]  = sum_{j<=i} 1/P[j]      */
static double *SP2;       /* SP2[i] = sum_{j<=i} 1/P[j]^2    */
static int32_t *C3;       /* C3[i]  = #{j<=i : P[j] = 3 mod 4} */
static uint8_t *comp;     /* comp[n] != 0 iff n composite (n <= T0) */
static long NP;
static double T0;

static void sieve(uint32_t lim) {
    comp = calloc(lim + 1, 1);
    if (!comp) { perror("calloc"); exit(1); }
    comp[0] = comp[1] = 1;
    for (uint64_t i = 2; i * i <= lim; i++)
        if (!comp[i]) for (uint64_t j = i * i; j <= lim; j += i) comp[j] = 1;
    NP = 0;
    for (uint32_t i = 2; i <= lim; i++) if (!comp[i]) NP++;
    P = malloc(NP * sizeof *P); SP = malloc(NP * sizeof *SP);
    SP2 = malloc(NP * sizeof *SP2); C3 = malloc(NP * sizeof *C3);
    long k = 0; double s = 0, s2 = 0; int32_t c3 = 0;
    for (uint32_t i = 2; i <= lim; i++)
        if (!comp[i]) {
            P[k] = i; s += 1.0 / i; s2 += 1.0 / ((double)i * i); c3 += (i % 4 == 3);
            SP[k] = s; SP2[k] = s2; C3[k] = c3; k++;
        }
    T0 = lim;
}

static long pi_le(double t) {             /* #{primes <= t}, t <= T0 */
    if (t < 2) return 0;
    long lo = 0, hi = NP;
    while (lo < hi) { long m = (lo + hi) / 2; if (P[m] <= t) lo = m + 1; else hi = m; }
    return lo;
}
static double S(double t) {               /* sum_{q <= t} 1/q */
    if (t < 2) return 0;
    if (t <= T0) { long i = pi_le(t); return i ? SP[i - 1] : 0; }
    return SP[NP - 1] + log(log(t)) - log(log(T0));
}
static double C3le(double t) {            /* #{q <= t prime, q = 3 mod 4}, t <= T0 */
    long i = pi_le(t); return i ? C3[i - 1] : 0;
}
static double a_of(double p) { return 2.0 - 3.0 / p + (((long)p % 4 == 3) ? 0.5 : 0.0); }
static int is_prime(double n) { return n >= 2 && n <= T0 && !comp[(uint32_t)n]; }

/* sum over primes q in (lo, hi] (hi <= T0) of ([q=3 mod 4]/2 - 1/q) */
static double mordell_sum(double lo, double hi) {
    if (hi <= lo) return 0;
    return 0.5 * (C3le(hi) - C3le(lo)) - (S(hi) - S(lo));
}

int main(int argc, char **argv) {
    if (argc < 2) { fprintf(stderr, "usage: model XMAX\n"); return 1; }
    double XMAX = atof(argv[1]);
    uint32_t lim = 100000000u;
    if (2 * sqrt(XMAX) > lim) { fprintf(stderr, "XMAX too large for T0\n"); return 1; }
    sieve(lim);

    static const double mult[] = {1, 2, 5};
    printf("# x E2 Esq E3 E4 E5 Etotal\n");
    for (int k = 2; k <= 16; k++)
        for (int mi = 0; mi < 3; mi++) {
            double x = mult[mi] * pow(10.0, k);
            if (x > XMAX * 1.0000001) break;
            double xm = x - 1;                      /* u < x  <=>  u <= x-1 */
            double E2 = 0, Esq = 0, E3 = 0, E4 = 0, E5 = 0;
            for (long i = 2; i < NP; i++) {         /* p1 = P[i] >= 5 */
                double p1 = P[i];
                if (p1 * p1 > xm) break;
                double a = a_of(p1);
                double q0 = 2 * p1 - 1;             /* (q0-1)/2 = p1-1; q0 = 1 mod 4 always */
                /* ---- s = 2 ---- */
                E2 += a * (S(floor(xm / p1)) - S(p1));
                E2 += mordell_sum(p1, fmin(2 * p1 - 3, floor(xm / p1))) / p1;
                if (is_prime(q0) && p1 * q0 <= xm) E2 -= 1.0 / q0;
                Esq += a / p1;
                if (p1 * p1 * p1 > xm) continue;
                /* ---- s = 3, prime powers ---- */
                E3 += a / p1 * (S(floor(xm / (p1 * p1))) - S(p1));            /* p^2 q */
                {
                    long jq = pi_le(floor(sqrt(xm / p1)));
                    while (jq > 0 && p1 * (double)P[jq - 1] * P[jq - 1] > xm) jq--;
                    if (jq > i + 1) E3 += a * (SP2[jq - 1] - SP2[i]);         /* p q^2 */
                }
                E3 += a / (p1 * p1);                                           /* p^3 */
                /* ---- s >= 3 squarefree ---- */
                for (long j = i + 1; j < NP; j++) {                            /* p2 */
                    double p2 = P[j];
                    double r2 = xm / (p1 * p2);
                    if (p2 * p2 > r2) break;
                    double tail3 = S(floor(r2)) - S(p2);                       /* sum 1/p3 */
                    E3 += a / p2 * tail3;
                    if (p2 <= 2 * p1 - 1) {                                    /* n = (p2-1)/2 < p1 */
                        double w1 = (p2 == q0) ? 1.0 : 1.0 / p1;
                        double m2 = ((long)p2 % 4 == 3 ? 0.5 : 0.0) - 1.0 / p2;
                        E3 += w1 * m2 * tail3;
                    }
                    {                                                          /* n = (p3-1)/2 < p1 */
                        double R = fmin(2 * p1 - 3, floor(r2));
                        if (R > p2) E3 += mordell_sum(p2, R) / (p1 * p2);
                        if (q0 > p2 && q0 <= r2 && is_prime(q0)) E3 -= 1.0 / (p2 * q0);
                    }
                    if (p2 * p2 * p2 > r2) continue;
                    for (long l = j + 1; l < NP; l++) {                        /* p3 */
                        double p3 = P[l];
                        double r3 = r2 / p3;
                        if (p3 * p3 > r3) break;
                        E4 += a / (p2 * p3) * (S(floor(r3)) - S(p3));
                        if (p3 * p3 * p3 > r3) continue;
                        for (long m = l + 1; m < NP; m++) {                    /* p4 */
                            double p4 = P[m];
                            double r4 = r3 / p4;
                            if (p4 * p4 > r4) break;
                            E5 += a / (p2 * p3 * p4) * (S(floor(r4)) - S(p4));
                        }
                    }
                }
            }
            double tot = E2 + Esq + E3 + E4 + E5;
            printf("%.0f %.2f %.2f %.2f %.2f %.2f %.2f\n", x, E2, Esq, E3, E4, E5, tot);
            fflush(stdout);
        }
    return 0;
}
