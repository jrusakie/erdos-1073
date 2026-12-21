/*
 * model.c -- finite-x prediction of the heuristic model (proof.md section 4).
 *
 * The model is the one of B. Jain (Zenodo 10.5281/zenodo.25141004, section 5); this is an
 * independent implementation used to test it against the new data (x up to 1e14).
 *
 * For a prime p and 1 <= n <= p-1 put
 *     P_p(n) = 1                   if n = p-1                (Wilson),
 *            = [p = 3 mod 4] / 2   if n = (p-1)/2            ((n!)^2 = (-1)^((p+1)/2) mod p),
 *            = 1/p                 otherwise,
 * the "probability" that p | n!+1, independently over primes; p^e | n!+1 has conditional
 * probability p^-(e-1) given p | n!+1.  For u = p1^e1 * ... * pk^ek (p1 < ... < pk, all >= 5)
 * the expected number of witnesses (n < p1) is
 *     W(u) = sum_{n < p1} prod_i P_{p_i}(n) p_i^-(e_i - 1).
 * For i >= 2 the factor P_{p_i}(n) differs from 1/p_i only at n = (p_i - 1)/2, which is < p1
 * iff p_i <= 2 p1 - 1, and these indices are distinct, so
 *     W(u) = p1^-(e1-1) * prod_{i>=2} p_i^-e_i * ( a(p1) + sum_{i>=2} c(p1, p_i) p_i ),
 *     a(p) = sum_{n<p} P_p(n) = 2 - 3/p + [p = 3 mod 4]/2,
 *     c(p1, q) = w(q) ([q = 3 mod 4]/2 - 1/q) if q <= 2 p1 - 1, and 0 otherwise,
 * where w(q) = P_{p1}((q-1)/2) = 1 if q = 2 p1 - 1 and 1/p1 otherwise.
 *
 * E(x) = sum of W(u) over all composite u < x coprime to 6, exactly: a depth-first enumeration
 * of every prime factor of u except the largest, and for a largest prime q with exponent 1 a
 * sum over q using S(t) = sum_{q<=t} 1/q, exact from a sieve for t <= T0 = 1e8 and
 * S(T0) + loglog t - loglog T0 beyond (Mertens' remainder at 1e8 is about 4e-6, an effect
 * below one unit on the totals), and the prefix sums of [q = 3 mod 4].  p = 2, 3 are excluded
 * (n!+1 is odd for n >= 2, and 3 | n!+1 with n < 3 forces n!+1 = 3).
 *
 * Output, for x on the grid {1, 2, 5} * 10^k: E2 (u = pq), Esq (u = p^2), E3, E4, E5, E6
 * (Omega(u) = 3, 4, 5 and >= 6, squarefree or not) and the total.  code/model_check.py
 * recomputes every column by direct summation over all u < x at x = 1e5 and 1e6.
 *
 * History: until 2026-12-21 the squarefree loops for Omega >= 3 stopped one level too early
 * ("p2*p2 > r2" instead of "p2 >= r2"), which lost most of the Omega = 3 term; found by the
 * third referee report (notes/review_proof_3.md, issue 1).  The program was then rewritten
 * as the exact enumeration above, which also removed three simplifications of the old version
 * (Omega <= 5 only; generic weight for Omega = 4, 5; non-squarefree u only for Omega <= 3).
 *
 * Usage: model XMAX     Compile: clang -O3 -o code/bin/model code/model.c -lm
 */
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

static uint32_t *P;       /* primes up to T0 */
static double *SP;        /* SP[i]  = sum_{j<=i} 1/P[j]          */
static int32_t *C3;       /* C3[i]  = #{j<=i : P[j] = 3 mod 4}    */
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
    P = malloc(NP * sizeof *P); SP = malloc(NP * sizeof *SP); C3 = malloc(NP * sizeof *C3);
    if (!P || !SP || !C3) { perror("malloc"); exit(1); }
    long k = 0; double s = 0; int32_t c3 = 0;
    for (uint32_t i = 2; i <= lim; i++)
        if (!comp[i]) { P[k] = i; s += 1.0 / i; c3 += (i % 4 == 3); SP[k] = s; C3[k] = c3; k++; }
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

static double corr(double p1, double q) { /* c(p1, q) */
    if (q > 2 * p1 - 1) return 0.0;
    double w = (q == 2 * p1 - 1) ? 1.0 : 1.0 / p1;
    return w * ((((long)q % 4 == 3) ? 0.5 : 0.0) - 1.0 / q);
}
/* sum of c(p1, q) over primes q in (lo, hi]; q0 = 2 p1 - 1 = 1 mod 4 has c = -1/q0 */
static double corr_sum(double p1, double lo, double hi) {
    double s = 0, R = fmin(2 * p1 - 3, hi);
    if (R > lo) s += (0.5 * (C3le(R) - C3le(lo)) - (S(R) - S(lo))) / p1;
    double q0 = 2 * p1 - 1;
    if (q0 > lo && q0 <= hi && is_prime(q0)) s -= 1.0 / q0;
    return s;
}

#define KMAX 64
static double xm;                         /* u < x  <=>  u <= xm = x-1 */
static double E[KMAX];                    /* E[k] = sum of W(u) over Omega(u) = k (k >= 3) */
static double E2, Esq;

static void add(int omega, double w) { E[omega < KMAX ? omega : KMAX - 1] += w; }

/* Prefix m = p1^e1 * ... (largest prime plast = P[ilast], Omega(m) = omega), followed by at
 * least one more prime > plast.  F = p1^-(e1-1) * prod_{i>=2} p_i^-e_i,  H = sum_{i>=2} c(p1,p_i) p_i. */
static void dfs(double m, int omega, long ilast, double plast, double p1, double a, double F, double H) {
    double t = floor(xm / m);
    if (t <= plast) return;
    /* u = m * q with one more prime q in (plast, t] */
    double w = F * ((a + H) * (S(t) - SP[ilast]) + corr_sum(p1, plast, t));   /* SP[ilast] = S(plast) */
    if (omega == 1) E2 += w; else add(omega + 1, w);
    /* u = m * q^e * (more primes > q), or u = m * q^e with e >= 2 */
    for (long j = ilast + 1; j < NP; j++) {
        double q = P[j];
        if (m * q * q > xm) break;
        double cq = corr(p1, q) * q, mq = m * q, qpow = q;
        for (int e = 1;; e++) {
            if (e >= 2) add(omega + e, F / qpow * (a + H + cq));
            dfs(mq, omega + e, j, q, p1, a, F / qpow, H + cq);
            if (mq * q > xm) break;
            mq *= q; qpow *= q;
        }
    }
}

int main(int argc, char **argv) {
    if (argc < 2) { fprintf(stderr, "usage: model XMAX\n"); return 1; }
    double XMAX = atof(argv[1]);
    uint32_t lim = 100000000u;
    if (2 * sqrt(XMAX) > lim) { fprintf(stderr, "XMAX too large for T0\n"); return 1; }
    sieve(lim);

    static const double mult[] = {1, 2, 5};
    printf("# x E2 Esq E3 E4 E5 E6 Etotal\n");
    for (int k = 2; k <= 16; k++)
        for (int mi = 0; mi < 3; mi++) {
            double x = mult[mi] * pow(10.0, k);
            if (x > XMAX * 1.0000001) break;
            xm = x - 1;
            E2 = Esq = 0;
            for (int i = 0; i < KMAX; i++) E[i] = 0;
            for (long i = 2; i < NP; i++) {         /* p1 = P[i] >= 5 */
                double p1 = P[i];
                if (p1 * p1 > xm) break;
                double a = a_of(p1), m = p1, F = 1;
                for (int e1 = 1;; e1++) {           /* m = p1^e1, F = p1^-(e1-1) */
                    if (e1 == 2) Esq += a * F; else if (e1 >= 3) add(e1, a * F);
                    dfs(m, e1, i, p1, p1, a, F, 0.0);
                    if (m * p1 > xm) break;
                    m *= p1; F /= p1;
                }
            }
            double E6 = 0;
            for (int i = 6; i < KMAX; i++) E6 += E[i];
            double tot = E2 + Esq + E[3] + E[4] + E[5] + E6;
            printf("%.0f %.6f %.6f %.6f %.6f %.6f %.6f %.6f\n", x, E2, Esq, E[3], E[4], E[5], E6, tot);
            fflush(stdout);
        }
    return 0;
}
