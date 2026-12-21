/*
 * prime_counts.c -- two prime sums quoted in proof.md section 5, by Lucy_Hedgehog's method
 * (independent of the sieves in sweep.c and verify_sweep.c).
 *
 * For X = 10^9, ..., XMAX it prints
 *   pi((X-1)/2) - 1      the number of odd primes q <= (X-1)/2, which verify_sweep.c must
 *                        report as the number of primes processed;
 *   cost(X) = sum over primes q of min(q-1, floor((X-1)/q)), the number of pairs (n, q) with
 *                        q prime and n < min(q, X/q), and cost(X)/X.
 * With M = X-1 and s = isqrt(M): min(q-1, floor(M/q)) = q-1 for q <= s and floor(M/q) for
 * q > s, and sum_{q > s} floor(M/q) = sum_{k=1}^{floor(M/(s+1))} (pi(floor(M/k)) - pi(s)).
 *
 * Usage: prime_counts [XMAX]     (default 1e14; one thread, about two minutes for 1e14)
 * Build: clang -O2 -o code/bin/prime_counts code/prime_counts.c -lm
 */
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

static uint64_t isqrt64(uint64_t n) {
    uint64_t r = (uint64_t)sqrtl((long double)n);
    while (r * r > n) r--;
    while ((r + 1) * (r + 1) <= n) r++;
    return r;
}

/* Lucy_Hedgehog: lo[v] = pi(v) for v <= r, hi[k] = pi(N/k) for k <= r */
static void lucy(uint64_t N, uint64_t r, int64_t *lo, int64_t *hi) {
    for (uint64_t v = 1; v <= r; v++) lo[v] = (int64_t)v - 1;
    for (uint64_t k = 1; k <= r; k++) hi[k] = (int64_t)(N / k) - 1;
    for (uint64_t p = 2; p <= r; p++) {
        if (lo[p] == lo[p - 1]) continue;              /* p not prime */
        int64_t sp = lo[p - 1];
        uint64_t p2 = p * p;
        uint64_t kmax = r < N / p2 ? r : N / p2;
        for (uint64_t k = 1; k <= kmax; k++) {
            uint64_t kp = k * p;
            int64_t sub = kp <= r ? hi[kp] : lo[N / kp];
            hi[k] -= sub - sp;
        }
        if (p2 <= r)
            for (uint64_t v = r; v >= p2; v--) lo[v] -= lo[v / p] - sp;
    }
}

int main(int argc, char **argv) {
    double XMAXd = argc > 1 ? atof(argv[1]) : 1e14;
    printf("# X  pi((X-1)/2)-1  cost(X)  cost(X)/X\n");
    for (uint64_t X = 1000000000ULL; (double)X <= XMAXd * 1.0000001; X *= 10) {
        uint64_t M = X - 1, r = isqrt64(M);
        int64_t *lo = malloc((r + 2) * sizeof *lo), *hi = malloc((r + 2) * sizeof *hi);
        if (!lo || !hi) { fprintf(stderr, "out of memory\n"); return 2; }
        lucy(M, r, lo, hi);
        int64_t pi_half = hi[2] - 1;                   /* pi(floor(M/2)) minus the prime 2 */
        /* sum_{q <= s} (q-1), s = r, from a sieve */
        unsigned char *comp = calloc(r + 1, 1);
        if (!comp) { fprintf(stderr, "out of memory\n"); return 2; }
        long double cost = 0;
        for (uint64_t i = 2; i <= r; i++) {
            if (comp[i]) continue;
            cost += (long double)(i - 1);
            for (uint64_t j = i * i; j <= r; j += i) comp[j] = 1;
        }
        uint64_t K = M / (r + 1);
        int64_t pis = lo[r];
        for (uint64_t k = 1; k <= K; k++) {
            uint64_t v = M / k;
            int64_t piv = k <= r ? hi[k] : lo[v];
            cost += (long double)(piv - pis);
        }
        printf("%llu %lld %.0Lf %.4Lf\n", (unsigned long long)X, (long long)pi_half, cost,
               cost / (long double)X);
        fflush(stdout);
        free(lo); free(hi); free(comp);
    }
    return 0;
}
