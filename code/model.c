/*
 * model.c -- finite-x prediction of the heuristic model (proof.md section 4).
 *
 * The model is our version of the model of B. Jain (Zenodo 10.5281/zenodo.25141004, section 5);
 * the differences in convention are listed in proof.md section 4.1.  This is an independent
 * implementation used to test it against the data (x up to 1e14).
 *
 * For a prime p and 1 <= n <= p-1 put
 *     P_p(n) = 1                   if n = p-1                (Wilson),
 *            = [p = 3 mod 4] / 2   if n = (p-1)/2            ((n!)^2 = (-1)^((p+1)/2) mod p),
 *            = 1/p                 otherwise,
 * the "probability" that p | n!+1, independently over primes; p^e | n!+1 has conditional
 * probability p^-(e-1) given p | n!+1.  For u = p1^e1 * ... * pk^ek (p1 < ... < pk, all >= 5)
 * the expected number of witnesses is
 *     W(u)  = sum over 1 <= n < p1 with n!+1 >= u of  prod_i P_{p_i}(n) p_i^-(e_i - 1)
 * (a witness has n < p1 by Lemma 1, and u | n!+1 needs n!+1 >= u).  W0(u) denotes the same sum
 * without the condition n!+1 >= u (the "untruncated" weight of the earlier versions).
 *
 * Closed form of W0.  For i >= 2 the factor P_{p_i}(n) differs from 1/p_i only at
 * n = (p_i - 1)/2, which is < p1 iff p_i <= 2 p1 - 1, and these indices are distinct, so
 *     W0(u) = p1^-(e1-1) * prod_{i>=2} p_i^-e_i * ( a(p1) + sum_{i>=2} c(p1, p_i) p_i ),
 *     a(p) = sum_{n<p} P_p(n) = 2 - 3/p + [p = 3 mod 4]/2,
 *     c(p1, q) = w(q) ([q = 3 mod 4]/2 - 1/q) if q <= 2 p1 - 1, and 0 otherwise,
 * where w(q) = P_{p1}((q-1)/2) = 1 if q = 2 p1 - 1 and 1/p1 otherwise.
 *
 * Truncation.  The term of index n equals g_n(u)/u with g_n(u) = prod_{p | u} f_n(p),
 *     f_n(p) = p P_p(n) = p if p = n+1,  p [p = 3 mod 4]/2 if p = 2n+1,  1 otherwise,
 * so W(u) = W0(u) - sum_{n < p1, n!+1 < u} g_n(u)/u.  Only n with n!+1 < x matter (n <= 16 for
 * x <= 1e14), and f_n(p) != 1 only for p <= 2n+1 <= 37, which a bit mask of the small primes
 * dividing u records.
 *
 * Enumeration.  E(x) = sum of W(u) over all composite u < x coprime to 6, and E0(x) the same
 * with W0: a depth-first enumeration of every prime factor of u except the largest, and for a
 * largest prime q with exponent 1 a sum over q by prime sums S(t) = sum_{q<=t} 1/q and prefix
 * sums of [q = 3 mod 4].  S(t) is exact: from a sieve for t <= T0 (default 1e8); beyond, t is
 * floor(N/m) with N = x-1 or N = n!+1 and m < N/T0 <= sqrt(N), and S(t) comes from a table of
 * S(floor(N/k)), k <= sqrt(N), built by the Lucy_Hedgehog recursion in floating point (as in
 * prime_counts.c, with weight 1/p instead of 1; at start-up the table for N = T0 is compared
 * with the sieve).  The only errors are floating-point roundings; the sums are compensated
 * (Kahan).  p = 2, 3 are excluded (n!+1 is odd for n >= 2, and 3 | n!+1 with n < 3 forces
 * n!+1 = 3).
 *
 * Output, for x on the grid {1, 2, 5} * 10^k: E2 (u = pq), Esq (u = p^2), E3, E4, E5, E6
 * (Omega(u) = 3, 4, 5 and >= 6, squarefree or not) and Etotal for W, then the same seven
 * columns (U2 ... Utotal) for W0.  code/model_check.py compares every column with a direct
 * summation over all u < x at x = 1e5 and 1e6 and, with --deep, with code/bin/model_naive at
 * every grid point up to 2e9, also for T0 = 1e5 (so that the Lucy tables are exercised).
 *
 * History.  Until 2026-12-21 the squarefree loops for Omega >= 3 stopped one level too early,
 * which lost most of the Omega = 3 term (third referee report, notes/review_proof_3.md,
 * issue 1); the program was then rewritten as an exact enumeration.  The fourth report
 * (notes/review_proof_4.md, issue 1) pointed out that W0 counts indices n with n!+1 < u, which
 * cannot be witnesses; the truncation, the exact prime sums beyond 1e8 (in place of Mertens'
 * approximation) and the deeper regression test were added then.
 *
 * Usage: model XMAX [T0]     Compile: clang -O3 -o code/bin/model code/model.c -lm
 */
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef uint64_t u64;

static u64 T0;            /* sieve limit */
static int32_t *PI;       /* PI[t] = #{primes <= t}, t <= T0 */
static uint32_t *P;       /* the primes up to T0 */
static double *SP;        /* SP[i] = sum_{j<=i} 1/P[j] */
static int32_t *C3;       /* C3[i] = #{j <= i : P[j] = 3 mod 4} */
static long NP;

typedef struct { double s, c; } Acc;      /* compensated sum */
static void acc_add(Acc *A, double x) {
    double y = x - A->c, t = A->s + y;
    A->c = (t - A->s) - y;
    A->s = t;
}

static void sieve(u64 lim) {
    uint8_t *comp = calloc(lim + 1, 1);
    PI = malloc((lim + 1) * sizeof *PI);
    if (!comp || !PI) { perror("alloc"); exit(1); }
    for (u64 i = 2; i * i <= lim; i++)
        if (!comp[i]) for (u64 j = i * i; j <= lim; j += i) comp[j] = 1;
    NP = 0;
    for (u64 i = 0; i <= lim; i++) { if (i >= 2 && !comp[i]) NP++; PI[i] = (int32_t)NP; }
    P = malloc(NP * sizeof *P); SP = malloc(NP * sizeof *SP); C3 = malloc(NP * sizeof *C3);
    if (!P || !SP || !C3) { perror("malloc"); exit(1); }
    long k = 0; int32_t c3 = 0; Acc s = {0, 0};
    for (u64 i = 2; i <= lim; i++)
        if (!comp[i]) {
            P[k] = (uint32_t)i; acc_add(&s, 1.0 / (double)i); c3 += (i % 4 == 3);
            SP[k] = s.s; C3[k] = c3; k++;
        }
    free(comp);
    T0 = lim;
}
static int is_prime(u64 n) { return n >= 2 && n <= T0 && PI[n] != PI[n - 1]; }
static double S_small(u64 t) { return t >= 2 ? SP[PI[t] - 1] : 0.0; }    /* t <= T0 */
static double C3le(u64 t) { return t >= 2 ? C3[PI[t] - 1] : 0.0; }       /* t <= T0 */

/* ---- Lucy_Hedgehog table of S(floor(N/k)), in floating point ---- */
typedef struct { u64 N, r; double *lo, *hi; } Lucy;   /* lo[v] = S(v), hi[k] = S(floor(N/k)) */

static double harm1(u64 v) {              /* sum_{k=2}^{v} 1/k */
    if (v < 64) { double s = 0; for (u64 k = v; k >= 2; k--) s += 1.0 / (double)k; return s; }
    double x = (double)v, y = 1.0 / (x * x);
    return log(x) + (0.57721566490153286061 - 1.0) + 0.5 / x
           - y * (1.0 / 12 - y * (1.0 / 120 - y / 252));
}
static Lucy *lucy_new(u64 N) {
    Lucy *L = malloc(sizeof *L);
    u64 r = (u64)sqrt((double)N);
    while (r * r > N) r--;
    while ((r + 1) * (r + 1) <= N) r++;
    if (!L || r > T0) { fprintf(stderr, "lucy: N too large\n"); exit(1); }
    L->N = N; L->r = r;
    L->lo = malloc((r + 1) * sizeof(double)); L->hi = malloc((r + 1) * sizeof(double));
    if (!L->lo || !L->hi) { perror("malloc"); exit(1); }
    for (u64 v = 0; v <= r; v++) L->lo[v] = harm1(v);
    L->hi[0] = 0;
    for (u64 k = 1; k <= r; k++) L->hi[k] = harm1(N / k);
    for (u64 p = 2; p <= r; p++) {        /* sieve out the multiples of p, as in prime_counts.c */
        if (!is_prime(p)) continue;
        u64 p2 = p * p, kmax = N / p2 < r ? N / p2 : r;
        double sp = L->lo[p - 1], ip = 1.0 / (double)p;
        for (u64 k = 1; k <= kmax; k++) {
            u64 d = k * p;
            L->hi[k] -= ip * ((d <= r ? L->hi[d] : L->lo[N / d]) - sp);
        }
        for (u64 v = r; v >= p2; v--) L->lo[v] -= ip * (L->lo[v / p] - sp);
    }
    return L;
}
static void lucy_free(Lucy *L) { if (L) { free(L->lo); free(L->hi); free(L); } }

/* S(t) for t = floor(N/m); beyond T0 from the table L of N */
static double S_of(u64 t, u64 m, const Lucy *L) {
    if (t <= T0) return S_small(t);
    if (!L || m > L->r || L->N / m != t) {
        fprintf(stderr, "S_of: no table entry for t=%llu m=%llu\n",
                (unsigned long long)t, (unsigned long long)m);
        exit(2);
    }
    return L->hi[m];
}

/* ---- the model ---- */
static double a_of(u64 p) { return 2.0 - 3.0 / (double)p + (p % 4 == 3 ? 0.5 : 0.0); }
static double corr(u64 p1, u64 q) {       /* c(p1, q) */
    if (q > 2 * p1 - 1) return 0.0;
    double w = (q == 2 * p1 - 1) ? 1.0 : 1.0 / (double)p1;
    return w * ((q % 4 == 3 ? 0.5 : 0.0) - 1.0 / (double)q);
}
/* sum of c(p1, q) over primes q in (lo, hi]; q0 = 2 p1 - 1 = 1 mod 4 has c = -1/q0 */
static double corr_sum(u64 p1, u64 lo, u64 hi) {
    double s = 0;
    u64 R = 2 * p1 - 3 < hi ? 2 * p1 - 3 : hi;
    if (R > lo) s += (0.5 * (C3le(R) - C3le(lo)) - (S_small(R) - S_small(lo))) / (double)p1;
    u64 q0 = 2 * p1 - 1;
    if (q0 > lo && q0 <= hi && is_prime(q0)) s -= 1.0 / (double)q0;
    return s;
}

#define NMAX 18                           /* 18! < 2^53 */
#define KMAX 64
static u64 B[NMAX + 1];                   /* B[n] = n!+1 */
static u64 S2[NMAX + 1];                  /* 2n+1 if it is a prime >= 5, else 0 */
static double V2[NMAX + 1];               /* P_{2n+1}(n) = [2n+1 = 3 mod 4]/2 */
static Lucy *LB[NMAX + 1];                /* tables for N = n!+1, where needed */
static Lucy *LX;                          /* table for N = x-1, where needed */
static int NT;                            /* largest n with n!+1 < x-1 */
static u64 xm;                            /* u < x  <=>  u <= xm = x-1 */
static Acc U[KMAX], TR[KMAX];             /* W0 sums and removed (truncated) parts, by class:
                                             0 = pq, 1 = p^2, k >= 3 = Omega(u) */

static int nmax_of(u64 p1) { return p1 - 1 < (u64)NT ? (int)(p1 - 1) : NT; }
static double gfac(int n, u64 p1, u64 mask) {   /* g_n(u): smallest prime p1, small primes in mask */
    double g = (p1 == (u64)n + 1) ? (double)p1 : 1.0;
    if (S2[n] && ((mask >> S2[n]) & 1)) g *= (double)S2[n] * V2[n];
    return g;
}
/* sum over n < p1 with n!+1 < u of g_n(u)/u, for one explicit u */
static double trunc_one(u64 u, u64 p1, u64 mask) {
    double g = 0;
    for (int n = 1, nm = nmax_of(p1); n <= nm && B[n] < u; n++) g += gfac(n, p1, mask);
    return g / (double)u;
}
static int cls_of(int omega) { return omega < KMAX ? omega : KMAX - 1; }

/* Prefix m = p1^e1 * ... (largest prime plast = P[ilast], Omega(m) = omega, small primes in
 * mask), followed by at least one more prime > plast.
 * F = p1^-(e1-1) * prod_{i>=2} p_i^-e_i,  H = sum_{i>=2} c(p1,p_i) p_i. */
static void dfs(u64 m, int omega, long ilast, u64 plast, u64 p1, double a, double F, double H,
                u64 mask) {
    u64 t = xm / m;
    if (t <= plast) return;
    /* u = m * q with one more prime q in (plast, t] */
    int cls = (omega == 1) ? 0 : cls_of(omega + 1);
    double St = S_of(t, m, LX), Sp = SP[ilast];           /* SP[ilast] = S(plast) */
    acc_add(&U[cls], F * ((a + H) * (St - Sp) + corr_sum(p1, plast, t)));
    double tr = 0;                         /* indices n < p1 with n!+1 < m q, i.e. q > B[n]/m */
    for (int n = 1, nm = nmax_of(p1); n <= nm; n++) {
        u64 fl = B[n] / m;
        if (fl >= t) break;                /* B increases with n */
        double g = gfac(n, p1, mask);
        if (g == 0) continue;
        u64 lo = fl > plast ? fl : plast;
        double s = St - (fl > plast ? S_of(fl, m, LB[n]) : Sp);
        if (S2[n] > lo && S2[n] <= t) s += V2[n] - 1.0 / (double)S2[n];   /* q = 2n+1 */
        tr += g * s;
    }
    if (tr != 0) acc_add(&TR[cls], tr / (double)m);
    /* u = m * q^e * (more primes > q), or u = m * q^e with e >= 2 */
    for (long j = ilast + 1; j < NP; j++) {
        u64 q = P[j];
        if (m * q > xm / q) break;         /* m q^2 > xm */
        double cq = corr(p1, q) * (double)q, qpow = (double)q;
        u64 mq = m * q, mask2 = q < 64 ? mask | (1ULL << q) : mask;
        for (int e = 1;; e++) {
            if (e >= 2) {
                int c = cls_of(omega + e);
                acc_add(&U[c], F / qpow * (a + H + cq));
                double x = trunc_one(mq, p1, mask2);
                if (x != 0) acc_add(&TR[c], x);
            }
            dfs(mq, omega + e, j, q, p1, a, F / qpow, H + cq, mask2);
            if (mq > xm / q) break;
            mq *= q; qpow *= (double)q;
        }
    }
}

int main(int argc, char **argv) {
    if (argc < 2) { fprintf(stderr, "usage: model XMAX [T0]\n"); return 1; }
    u64 XMAX = (u64)strtod(argv[1], NULL);
    u64 lim = argc > 2 ? (u64)strtod(argv[2], NULL) : 100000000ULL;
    if (XMAX < 100 || lim < 1000 || 2 * sqrt((double)XMAX) > (double)lim) {
        fprintf(stderr, "need 2*sqrt(XMAX) <= T0\n"); return 1;
    }
    sieve(lim);

    /* self-test of the Lucy recursion against the sieve, at N = T0 */
    Lucy *L0 = lucy_new(T0);
    double dev = 0;
    for (u64 v = 1; v <= L0->r; v++) dev = fmax(dev, fabs(L0->lo[v] - S_small(v)));
    for (u64 k = 1; k <= L0->r; k++) dev = fmax(dev, fabs(L0->hi[k] - S_small(T0 / k)));
    fprintf(stderr, "Lucy table at N = %llu: max deviation from the sieve %.3g\n",
            (unsigned long long)T0, dev);
    if (dev > 1e-9) { fprintf(stderr, "Lucy self-test failed\n"); return 2; }
    lucy_free(L0);

    u64 f = 1;
    for (int n = 1; n <= NMAX; n++) {
        f *= (u64)n; B[n] = f + 1;
        u64 q = 2 * (u64)n + 1;
        S2[n] = (q >= 5 && is_prime(q)) ? q : 0;
        V2[n] = (q % 4 == 3) ? 0.5 : 0.0;
        LB[n] = (B[n] < XMAX && B[n] / 5 > T0) ? lucy_new(B[n]) : NULL;
    }

    static const u64 mult[] = {1, 2, 5};
    printf("# x E2 Esq E3 E4 E5 E6 Etotal U2 Usq U3 U4 U5 U6 Utotal"
           "   (E = truncated weight W, U = untruncated weight W0)\n");
    for (u64 p10 = 100; p10 <= XMAX; p10 *= 10)
        for (int mi = 0; mi < 3; mi++) {
            u64 x = mult[mi] * p10;
            if (x > XMAX) break;
            xm = x - 1;
            NT = 0;
            while (NT < NMAX && B[NT + 1] < xm) NT++;
            LX = (xm / 5 > T0) ? lucy_new(xm) : NULL;
            for (int i = 0; i < KMAX; i++) U[i] = TR[i] = (Acc){0, 0};
            for (long i = 2; i < NP; i++) {         /* p1 = P[i] >= 5 */
                u64 p1 = P[i];
                if (p1 > xm / p1) break;
                double a = a_of(p1), F = 1;
                u64 m = p1, mask = p1 < 64 ? 1ULL << p1 : 0;
                for (int e1 = 1;; e1++) {           /* m = p1^e1, F = p1^-(e1-1) */
                    if (e1 >= 2) {
                        int c = (e1 == 2) ? 1 : cls_of(e1);
                        acc_add(&U[c], a * F);
                        double y = trunc_one(m, p1, mask);
                        if (y != 0) acc_add(&TR[c], y);
                    }
                    dfs(m, e1, i, p1, p1, a, F, 0.0, mask);
                    if (m > xm / p1) break;
                    m *= p1; F /= (double)p1;
                }
            }
            lucy_free(LX); LX = NULL;
            double e[7], u[7];
            int idx[5] = {0, 1, 3, 4, 5};
            for (int k = 0; k < 5; k++) { u[k] = U[idx[k]].s; e[k] = U[idx[k]].s - TR[idx[k]].s; }
            u[5] = e[5] = 0;
            for (int i = 6; i < KMAX; i++) { u[5] += U[i].s; e[5] += U[i].s - TR[i].s; }
            u[6] = e[6] = 0;
            for (int k = 0; k < 6; k++) { u[6] += u[k]; e[6] += e[k]; }
            for (int k = 0; k < 7; k++) if (e[k] < 0 && e[k] > -1e-9) e[k] = 0;   /* rounding */
            printf("%llu", (unsigned long long)x);
            for (int k = 0; k < 7; k++) printf(" %.6f", e[k]);
            for (int k = 0; k < 7; k++) printf(" %.6f", u[k]);
            printf("\n");
            fflush(stdout);
        }
    return 0;
}
