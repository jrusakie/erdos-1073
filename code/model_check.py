#!/usr/bin/env python3
"""model_check.py -- regression test for code/model.c (proof.md section 4.2).

A naive reference for the heuristic model: it enumerates every u < x coprime to 6, factors it
and computes the model weight W(u) by a direct sum over the witnesses n < P^-(u), without the
closed forms and the enumeration that model.c uses. It then compares every column of
`code/bin/model 1e6` (E2, Esq, E3, E4, E5, E6) at x = 1e5 and 1e6. Below 1e8 model.c uses only
exact prime sums, so the two must agree to rounding.

Model (as in the header of model.c): for a prime p >= 5 and 1 <= n <= p-1,
    P_p(n) = 1 if n = p-1;  [p = 3 mod 4]/2 if n = (p-1)/2;  1/p otherwise,
p^e | n!+1 has conditional probability p^-(e-1) given p | n!+1, and for
u = p1^e1 ... pk^ek with p1 < ... < pk,  W(u) = sum_{n=1}^{p1-1} prod_i P_{p_i}(n) p_i^-(e_i-1).

Usage: python3 code/model_check.py        (needs code/bin/model; a few seconds)
"""
import subprocess
import sys

COLUMNS = ('E2', 'Esq', 'E3', 'E4', 'E5', 'E6')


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


def weight(fac):
    """W(u) from the definition, by a direct sum over the witnesses n < p1."""
    p1 = fac[0][0]
    total = 0.0
    for n in range(1, p1):
        t = 1.0
        for p, e in fac:
            t *= P(p, n) * (1.0 / p) ** (e - 1)
        total += t
    return total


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
            key = 'E2' if len(fac) == 2 else 'Esq'
        else:
            key = 'E%d' % min(omega, 6)
        out[key] += weight(fac)
    return out


def model_output(xmax):
    res = subprocess.run(['./code/bin/model', str(xmax)], capture_output=True, text=True,
                         check=True)
    rows = {}
    for line in res.stdout.splitlines():
        if line.startswith('#'):
            continue
        v = line.split()
        rows[int(float(v[0]))] = dict(zip(COLUMNS, map(float, v[1:7])))
    return rows


def main():
    rows = model_output(1000000)
    ok = True
    for x in (100000, 1000000):
        nv, m = naive(x), rows[x]
        print(f"x = {x}")
        for key in COLUMNS:
            d = abs(nv[key] - m[key])
            ok &= d <= 1e-4
            print(f"  {key:4s} naive {nv[key]:14.6f}  model.c {m[key]:14.6f}  "
                  f"{'OK' if d <= 1e-4 else 'FAIL'}")
    print("MODEL CHECK OK" if ok else "MODEL CHECK FAILED")
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
