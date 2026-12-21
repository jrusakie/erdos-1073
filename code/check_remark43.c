/*
 * check_remark43.c -- numerical check of Remark 4.3 of proof.md, independent of the sweep.
 *
 * For every prime 5 <= p <= P it computes f(n) = n! mod p for all 0 <= n <= p-1 directly and
 * checks every case of the proof of Remark 4.3 (m = (p-1)/2):
 *   - edge indices: 0! = 1! = 1, (p-2)! = 1, (p-1)! = -1 (Wilson), so the only witness of
 *     n! = -1 outside [2, p-3] is n = p-1;
 *   - even n in [2, p-3], n != m:  n! = -1  <=>  (p-1-n)! = +1   (the even bijection);
 *   - odd  n in [2, p-3], n != m:  n! = -1  <=>  (p-1-n)! = -1, and the same for +1;
 *   - middle index: m! is not +-1 if p = 1 (mod 4), and m! = +-1 if p = 3 (mod 4);
 *   - both identities  g(p) = 1 + E + 2 O- + B-  and  N+(p) = E + 2 O+ + B+,
 *     where g(p) = #{1 <= n <= p-1 : n! = -1} and N+(p) = #{2 <= n <= p-3 : n! = +1}.
 * It also prints two figures of Beeren-Harvey-Trudgian (arXiv:1310.2691) that this range covers:
 * the number of primes p < 10^4 with N+(p) = 0 (primes 2 and 3 included, for which [2, p-3] is
 * empty), and their Table 2 up to 10^5: the primes p = 3 (mod 4) below X, p = 3 included, and
 * those among them with ((p-1)/2)! = +1.
 * With an optional pair file (output of sweep.c: lines "n q v") it compares g(p) for all
 * 5 <= p <= P with the number of lines with q = p.
 *
 * Usage: check_remark43 [P] [PAIRFILE]      (default P = 500000; one thread, about a minute)
 * Build: clang -O2 -o code/bin/check_remark43 code/check_remark43.c
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char **argv) {
    uint64_t P = argc > 1 ? strtoull(argv[1], NULL, 10) : 500000;
    const char *pairfile = argc > 2 ? argv[2] : NULL;
    if (P < 10000) P = 10000;

    unsigned char *comp = calloc(P + 1, 1);
    uint32_t *f = malloc((P + 1) * sizeof(uint32_t));
    uint32_t *gfile = calloc(P + 1, sizeof(uint32_t));
    if (!comp || !f || !gfile) { fprintf(stderr, "out of memory\n"); return 2; }
    for (uint64_t i = 2; i * i <= P; i++)
        if (!comp[i]) for (uint64_t j = i * i; j <= P; j += i) comp[j] = 1;

    if (pairfile) {
        FILE *fp = fopen(pairfile, "r");
        if (!fp) { perror(pairfile); return 2; }
        char line[256];
        while (fgets(line, sizeof line, fp)) {
            if (line[0] == '#') continue;
            unsigned long long n, q;
            if (sscanf(line, "%llu %llu", &n, &q) == 2 && q <= P) gfile[q]++;
        }
        fclose(fp);
    }

    uint64_t nprimes = 0, failures = 0, filecmp = 0, filebad = 0;
    uint64_t nplus0_small = 2, nprimes_small = 2;    /* p = 2, 3: [2, p-3] is empty, N+ = 0 */
    uint64_t t2_primes[2] = {1, 1}, t2_plus[2] = {1, 1};  /* p = 3: 1! = +1; X = 10^4, 10^5 */
    const uint64_t t2_X[2] = {10000, 100000};

    for (uint64_t p = 5; p <= P; p += 2) {
        if (comp[p]) continue;
        nprimes++;
        const uint32_t pm1 = (uint32_t)(p - 1), m = (uint32_t)((p - 1) / 2);
        uint64_t acc = 1;
        f[0] = 1;
        for (uint64_t n = 1; n < p; n++) { acc = acc * n % p; f[n] = (uint32_t)acc; }
        int bad = 0;
        if (!(f[0] == 1 && f[1] == 1 && f[p - 2] == 1 && f[p - 1] == pm1)) bad = 1;

        uint64_t g = 0, nplus = 0, E_minus = 0, E_plus = 0, odd_minus = 0, odd_plus = 0;
        for (uint64_t n = 1; n < p; n++) if (f[n] == pm1) g++;
        for (uint64_t n = 2; n <= p - 3; n++) {
            if (f[n] == 1) nplus++;
            if (n == m) continue;
            uint64_t j = p - 1 - n;
            if (n % 2 == 0) {
                if ((f[n] == pm1) != (f[j] == 1)) bad = 1;
                if (f[n] == pm1) E_minus++;
                if (f[n] == 1) E_plus++;
            } else {
                if ((f[n] == pm1) != (f[j] == pm1)) bad = 1;
                if ((f[n] == 1) != (f[j] == 1)) bad = 1;
                if (f[n] == pm1) odd_minus++;
                if (f[n] == 1) odd_plus++;
            }
        }
        uint64_t Bm = 0, Bp = 0;
        if (p % 4 == 1) {
            if (f[m] == 1 || f[m] == pm1) bad = 1;
        } else {
            if (f[m] != 1 && f[m] != pm1) bad = 1;
            Bm = f[m] == pm1;
            Bp = f[m] == 1;
        }
        if (E_minus != E_plus || odd_minus % 2 || odd_plus % 2) bad = 1;
        if (g != 1 + E_minus + odd_minus + Bm) bad = 1;          /* odd_minus = 2 O- */
        if (nplus != E_plus + odd_plus + Bp) bad = 1;            /* odd_plus = 2 O+ */
        if (bad) { failures++; printf("FAIL p = %llu\n", (unsigned long long)p); }

        if (p < 10000) { nprimes_small++; if (nplus == 0) nplus0_small++; }
        for (int k = 0; k < 2; k++)
            if (p < t2_X[k] && p % 4 == 3) { t2_primes[k]++; if (f[m] == 1) t2_plus[k]++; }
        if (pairfile) { filecmp++; if (gfile[p] != g) { filebad++;
            printf("g mismatch p = %llu: direct %llu, pair file %u\n", (unsigned long long)p,
                   (unsigned long long)g, gfile[p]); } }
    }

    printf("primes 5 <= p <= %llu: %llu, failures of Remark 4.3 (all cases, both identities): %llu\n",
           (unsigned long long)P, (unsigned long long)nprimes, (unsigned long long)failures);
    printf("BHT: primes p < 10^4 with N+(p) = 0: %llu of %llu\n",
           (unsigned long long)nplus0_small, (unsigned long long)nprimes_small);
    for (int k = 0; k < 2; k++)
        printf("BHT Table 2: X = %llu: primes p = 3 (mod 4) below X: %llu, with ((p-1)/2)! = +1: %llu\n",
               (unsigned long long)t2_X[k], (unsigned long long)t2_primes[k],
               (unsigned long long)t2_plus[k]);
    if (pairfile)
        printf("g(p) direct vs pair file: %llu primes compared, %llu mismatches\n",
               (unsigned long long)filecmp, (unsigned long long)filebad);
    int ok = failures == 0 && filebad == 0;
    printf(ok ? "REMARK 4.3 CHECK OK\n" : "REMARK 4.3 CHECK FAILED\n");
    return ok ? 0 : 1;
}
