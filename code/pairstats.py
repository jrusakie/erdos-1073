#!/usr/bin/env python3
"""
pairstats.py PAIRFILE X  --  statistics of the incidences (n, q), q | n!+1, from sweep output.

For every prime q <= sqrt(X) the sweep lists ALL n < q with q | n!+1 (n < min(q, X/q) = q),
so the file determines exactly
    g(p) = #{1 <= n <= p-1 : p | n!+1}            (Hardy-Subbarao 2002, Problems C and D)
for all primes p <= sqrt(X), and
    N(y) = #{(p, q) primes : p < q <= y, q | (p-1)!+1}     (proof.md, Proposition 3)
for y <= sqrt(X).

Checks (theorems, so any failure means corrupted data):
  * every prime p <= sqrt(X) has the Wilson incidence n = p-1;
  * reflection: if n < p-1 is odd and p | n!+1 then p | (p-1-n)!+1;
  * if p = 1 mod 4 then n = (p-1)/2 is never an incidence.

Model (proof.md section 4): g(p) = 1 + B + 2*Pois(1/4) + Pois(1/2), where B ~ Bernoulli(1/2)
if p = 3 mod 4 (n = (p-1)/2) and B = 0 if p = 1 mod 4.
"""
import math
import sys
from collections import Counter


def primes_upto(n):
    s = bytearray([1]) * (n + 1)
    s[0:2] = b"\x00\x00"
    for i in range(2, int(n ** 0.5) + 1):
        if s[i]:
            s[i * i::i] = bytearray(len(range(i * i, n + 1, i)))
    return s


def pois(lam, k):
    return math.exp(-lam) * lam ** k / math.factorial(k)


def model_dist(mod4, kmax=12):
    """P(g = k) under the model, k = 0..kmax."""
    # X = 2*Pois(1/4) + Pois(1/2)
    X = [0.0] * (kmax + 1)
    for a in range(kmax + 1):
        for b in range(kmax + 1):
            if 2 * a + b <= kmax:
                X[2 * a + b] += pois(0.25, a) * pois(0.5, b)
    out = [0.0] * (kmax + 1)
    for k in range(kmax + 1):
        if mod4 == 1:
            out[k] = X[k - 1] if k >= 1 else 0.0
        else:
            out[k] = 0.5 * (X[k - 1] if k >= 1 else 0.0) + 0.5 * (X[k - 2] if k >= 2 else 0.0)
    return out


def main():
    path, X = sys.argv[1], int(float(sys.argv[2]))
    Y = math.isqrt(X - 1)                     # primes q with q*q <= X-1 have complete lists
    isp = primes_upto(Y + 1)
    inc = {}                                  # q -> list of n
    for line in open(path):
        if line.startswith("#"):
            continue
        n, q, _v = line.split()
        n, q = int(n), int(q)
        if q <= Y:
            inc.setdefault(q, []).append(n)
    primes = [p for p in range(2, Y + 1) if isp[p]]
    bad = 0
    for p in primes:
        if p == 2:          # the sweep only treats odd primes (n!+1 is odd for n >= 2)
            continue
        ns = set(inc.get(p, []))
        if p - 1 not in ns:
            bad += 1; print("missing Wilson incidence", p)
        for n in ns:
            if n < p - 1 and n % 2 == 1 and (p - 1 - n) not in ns:
                bad += 1; print("reflection fails", p, n)
        if p % 4 == 1 and (p - 1) // 2 in ns:
            bad += 1; print("p=1 mod 4 with n=(p-1)/2", p)
    print(f"# X = {X}, primes p <= {Y}: {len(primes)}, structural check failures: {bad}")

    # distribution of g(p), p >= 5, by class mod 4
    for r in (1, 3):
        ps = [p for p in primes if p >= 5 and p % 4 == r]
        cnt = Counter(len(inc.get(p, [])) for p in ps)
        mean = sum(len(inc.get(p, [])) for p in ps) / len(ps)
        md = model_dist(r)
        mmean = sum(k * md[k] for k in range(len(md)))
        print(f"# p = {r} mod 4, 5 <= p <= {Y}: {len(ps)} primes; mean g = {mean:.4f} (model {mmean:.4f}); "
              f"max g = {max(cnt)} (at p = {max(ps, key=lambda p: len(inc.get(p, [])))})")
        print("#   k  observed  fraction  model")
        for k in range(1, max(cnt) + 1):
            print(f"    {k:2d} {cnt.get(k, 0):9d}  {cnt.get(k, 0) / len(ps):.5f}  {md[k] if k < len(md) else 0:.5f}")
        # chi-square over bins k = 1..7 and k >= 8 (pooled)
        chi, df = 0.0, -1
        bins = [(k, k) for k in range(1, 8)] + [(8, 10 ** 9)]
        for lo, hi in bins:
            o = sum(c for k, c in cnt.items() if lo <= k <= hi)
            e = len(ps) * (sum(md[k] for k in range(lo, min(hi, len(md) - 1) + 1)))
            if e > 0:
                chi += (o - e) ** 2 / e; df += 1
        print(f"#   chi-square (bins 1..7, >=8) = {chi:.2f} with {df} degrees of freedom")

    # N(y)
    print("# N(y) = #{(p,q): p<q<=y, q | (p-1)!+1}  vs  model sum_{q<=y} pi(q-1)/q")
    grid = [10 ** k for k in range(2, 9)] + [2 * 10 ** k for k in range(2, 9)] + [5 * 10 ** k for k in range(2, 9)]
    grid = sorted(g for g in grid if g <= Y)
    pairs_q = sorted(q for q, ns in inc.items() for n in ns if n + 1 < q and isp[n + 1])
    pi_cnt, model, gi, Ncnt, j = 0, 0.0, 0, 0, 0
    out = []
    for q in range(2, Y + 1):
        if isp[q]:
            model += pi_cnt / q
            pi_cnt += 1
        while gi < len(grid) and q == grid[gi]:
            while j < len(pairs_q) and pairs_q[j] <= q:
                j += 1
            out.append((q, j, model))
            gi += 1
    for y, N, m in out:
        print(f"    y = {y:>10d}  N(y) = {N:7d}  model = {m:10.1f}  ratio = {N / m if m else 0:.3f}")


if __name__ == "__main__":
    main()
