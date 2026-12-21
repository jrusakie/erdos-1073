#!/usr/bin/env python3
"""
pairstats.py PAIRFILE X  --  statistics of the incidences (n, q), q | n!+1, from sweep output.

For every prime q <= sqrt(X) the sweep lists ALL n < q with q | n!+1 (n < min(q, X/q) = q),
so the file determines exactly
    g(p) = #{1 <= n <= p-1 : p | n!+1}            (Hardy-Subbarao 2002, Problems C and D)
for all primes p <= sqrt(X), and
    N(y) = #{(p, q) primes : p < q <= y, q | (p-1)!+1}
for y <= sqrt(X)  (proof.md, Remark 3).

Checks (consequences of Lemma 3 of proof.md, so any failure means corrupted data):
  * every odd prime p <= sqrt(X) has the Wilson incidence n = p-1;
  * odd pairs: if n < p-1 is odd and p | n!+1 then p | (p-1-n)!+1;
  * even pairs: for even n < (p-1)/2, at most one of n, p-1-n is an incidence;
  * if p = 1 mod 4 then n = (p-1)/2 is never an incidence.

Model (proof.md section 4.3; the model of Beeren-Harvey-Trudgian 2013 transferred to g(p)):
g(p) = 1 + B + 2*Pois(1/4) + Pois(1/2), where B ~ Bernoulli(1/2) if p = 3 mod 4 (the middle
index n = (p-1)/2) and B = 0 if p = 1 mod 4.  Goodness of fit: chi-square over the bins
g = 1..7 and g >= 8 (7 degrees of freedom, no fitted parameter), for all p and by range of p;
the model mass of the bin g >= 8 is 1 - sum_{k<=7} P(g = k).

External check: [BHT13, Table 2] (arXiv:1310.2691) counts the primes p = 3 mod 4 below X,
p = 3 included, and those with ((p-1)/2)! = +1 mod p.  For p >= 5 in that class
((p-1)/2)! = +-1, and it is -1 exactly when (p-1)/2 is a witness, so the file gives both counts.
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


def chi2_sf(x, df):
    """P(chi-square with df degrees of freedom > x), by the series of the lower incomplete gamma."""
    a, y = df / 2.0, x / 2.0
    if y <= 0:
        return 1.0
    term = math.exp(-y + a * math.log(y) - math.lgamma(a + 1))
    tot, k = term, 0
    while term > 1e-17 * tot:
        k += 1
        term *= y / (a + k)
        tot += term
    return max(0.0, 1.0 - tot)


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
            if n % 2 == 0 and 2 * n < p - 1 and (p - 1 - n) in ns:
                bad += 1; print("even pair with two incidences", p, n)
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
        gmax = max(cnt)
        at_max = [p for p in ps if len(inc.get(p, [])) == gmax]
        print(f"# p = {r} mod 4, 5 <= p <= {Y}: {len(ps)} primes; mean g = {mean:.4f} (model {mmean:.4f}); "
              f"max g = {gmax}, reached by {len(at_max)} primes: {' '.join(map(str, at_max[:10]))}")
        print("#   k  observed  fraction  model")
        for k in range(1, max(cnt) + 1):
            print(f"    {k:2d} {cnt.get(k, 0):9d}  {cnt.get(k, 0) / len(ps):.5f}  {md[k] if k < len(md) else 0:.5f}")
        # chi-square over bins k = 1..7 and k >= 8 (pooled), for all p and by range of p
        bins = [(k, k) for k in range(1, 8)] + [(8, 10 ** 9)]
        ranges = [(5, Y)] + [(lo, hi) for lo, hi in ((5, 10 ** 5), (10 ** 5 + 1, 10 ** 6),
                                                    (10 ** 6 + 1, 3162277), (3162278, 10 ** 7))
                             if lo <= Y]
        for lo_p, hi_p in ranges:
            sub = [p for p in ps if lo_p <= p <= min(hi_p, Y)]
            if not sub:
                continue
            c2 = Counter(len(inc.get(p, [])) for p in sub)
            chi, df, zs = 0.0, -1, []
            for lo, hi in bins:
                o = sum(c for k, c in c2.items() if lo <= k <= hi)
                if hi < len(md):
                    e = len(sub) * sum(md[k] for k in range(lo, hi + 1))
                else:                         # last bin: the whole tail k >= lo
                    e = len(sub) * (1.0 - sum(md[k] for k in range(lo)))
                if e > 0:
                    chi += (o - e) ** 2 / e; df += 1; zs.append((o - e) / math.sqrt(e))
            print(f"#   {lo_p} <= p <= {min(hi_p, Y)}: {len(sub)} primes, chi-square (bins 1..7, >=8) = "
                  f"{chi:.2f}, {df} d.f., p-value {chi2_sf(chi, df):.4g}; z by bin: "
                  + " ".join(f"{z:+.1f}" for z in zs))

    # middle index for p = 3 mod 4 (the Bernoulli term B; Mordell: sign of ((p-1)/2)! is -1 iff h(-p) = 1 mod 4)
    ps3 = [p for p in primes if p >= 5 and p % 4 == 3]
    mid = sum(1 for p in ps3 if (p - 1) // 2 in set(inc.get(p, [])))
    print(f"# p = 3 mod 4, 5 <= p <= {Y}: middle index (p-1)/2 is a witness for {mid} of {len(ps3)} primes "
          f"(fraction {mid / len(ps3):.5f}; model 1/2)")
    # [BHT13, Table 2]: primes p = 3 mod 4 below X (p = 3 included, 1! = +1) and those with ((p-1)/2)! = +1
    for Xt in (10 ** 4, 10 ** 5, 10 ** 6, 10 ** 7):
        if Xt - 1 > Y:
            break
        cls = [p for p in ps3 if p < Xt]
        plus = sum(1 for p in cls if (p - 1) // 2 not in set(inc.get(p, [])))
        print(f"# [BHT13, Table 2] X = {Xt}: primes p = 3 mod 4 below X: {len(cls) + 1}, "
              f"with ((p-1)/2)! = +1: {plus + 1}")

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
