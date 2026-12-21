#!/usr/bin/env python3
"""model_check.py -- regression test for code/model.c (proof.md section 4.2).

A naive reference for the heuristic model: it enumerates every u < x coprime to 6, factors it
and computes the model weights by a direct sum over the indices n < P^-(u), without the closed
forms, prime sums and enumeration that model.c uses. It compares every column of
`code/bin/model 1e6` at x = 1e5 and 1e6: E2, Esq, E3, E4, E5, E6 for the weight W (indices with
n!+1 >= u only) and U2 ... U6 for the untruncated weight W0 (all indices n < P^-(u)).

With --deep it also runs code/bin/model_naive 2e9 (a C version of the same direct summation,
about half a minute) and compares all fourteen columns at every grid point up to 2e9 with
`code/bin/model 2e9` and with `code/bin/model 2e9 1e5`; the second run has sieve limit
T0 = 1e5, so beyond 1e5 the prime sums come from the Lucy tables (for N = x-1 and N = n!+1).

Model (as in the header of model.c): for a prime p >= 5 and 1 <= n <= p-1,
    P_p(n) = 1 if n = p-1;  [p = 3 mod 4]/2 if n = (p-1)/2;  1/p otherwise,
p^e | n!+1 has conditional probability p^-(e-1) given p | n!+1, and for
u = p1^e1 ... pk^ek with p1 < ... < pk,
    W0(u) = sum_{n=1}^{p1-1} prod_i P_{p_i}(n) p_i^-(e_i-1),   W(u) = the same over n!+1 >= u.

Usage: python3 code/model_check.py [--deep]
       (needs code/bin/model, and code/bin/model_naive for --deep)
"""
import math
import subprocess
import sys

COLUMNS = ('E2', 'Esq', 'E3', 'E4', 'E5', 'E6', 'Etotal',
           'U2', 'Usq', 'U3', 'U4', 'U5', 'U6', 'Utotal')
FACT1 = [math.factorial(n) + 1 for n in range(30)]     # n!+1; n >= 30 exceeds every u here


def spf_sieve(n):
    spf = list(range(n + 1))
    i = 2
    while i * i <= n:
        if spf[i] == i:
            for j in range(i * i, n + 1, i):
                if spf[j] == j:
                    spf[j] = i
        i += 1
    return spf


def factor(u, spf):
    f = []
    while u > 1:
        p = spf[u]
        e = 0
        while u % p == 0:
            u //= p
            e += 1
        f.append((p, e))
    return f


def P(p, n):
    if n == p - 1:
        return 1.0
    if 2 * n == p - 1:
        return 0.5 if p % 4 == 3 else 0.0
    return 1.0 / p


def weights(fac, u):
    """(W(u), W0(u)) from the definition, by a direct sum over the indices n < p1."""
    p1 = fac[0][0]
    w, w0 = 0.0, 0.0
    for n in range(1, p1):
        t = 1.0
        for p, e in fac:
            t *= P(p, n) * (1.0 / p) ** (e - 1)
        w0 += t
        if n >= 30 or FACT1[n] >= u:
            w += t
    return w, w0


def naive(x):
    spf = spf_sieve(x)
    out = dict.fromkeys(COLUMNS, 0.0)
    for u in range(25, x):
        if u % 2 == 0 or u % 3 == 0:
            continue
        fac = factor(u, spf)
        omega = sum(e for _, e in fac)
        if omega < 2:
            continue
        if omega == 2:
            key = '2' if len(fac) == 2 else 'sq'
        else:
            key = str(min(omega, 6))
        w, w0 = weights(fac, u)
        out['E' + key] += w
        out['U' + key] += w0
    out['Etotal'] = sum(out['E' + k] for k in ('2', 'sq', '3', '4', '5', '6'))
    out['Utotal'] = sum(out['U' + k] for k in ('2', 'sq', '3', '4', '5', '6'))
    return out


def table(cmd):
    res = subprocess.run(cmd, capture_output=True, text=True, check=True)
    rows = {}
    for line in res.stdout.splitlines():
        if line.startswith('#'):
            continue
        v = line.split()
        rows[int(v[0])] = dict(zip(COLUMNS, map(float, v[1:15])))
    return rows


def main():
    ok = True
    rows = table(['./code/bin/model', '1000000'])
    for x in (100000, 1000000):
        nv, m = naive(x), rows[x]
        print(f"x = {x}")
        for key in COLUMNS:
            d = abs(nv[key] - m[key])
            ok &= d <= 1e-4
            print(f"  {key:6s} naive {nv[key]:14.6f}  model.c {m[key]:14.6f}  "
                  f"{'OK' if d <= 1e-4 else 'FAIL'}")
    if '--deep' in sys.argv[1:]:
        ref = table(['./code/bin/model_naive', '2000000000'])
        for cmd in (['./code/bin/model', '2000000000'],
                    ['./code/bin/model', '2000000000', '100000']):
            got = table(cmd)
            worst = 0.0
            for x, r in ref.items():
                for key in COLUMNS:
                    worst = max(worst, abs(r[key] - got[x][key]))
            good = set(got) == set(ref) and worst <= 1e-5
            ok &= good
            print(f"{' '.join(cmd)}: {len(ref)} grid points up to 2e9, 14 columns, "
                  f"max |difference| from model_naive {worst:.1e}  {'OK' if good else 'FAIL'}")
    print("MODEL CHECK OK" if ok else "MODEL CHECK FAILED")
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
