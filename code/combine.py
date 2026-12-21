#!/usr/bin/env python3
"""
combine.py -- Erdos problem #1073, exact computation, stage 2.

Input: the pair file written by sweep.c (lines "n q v": q prime, q | n!+1, n < q,
n*q < X, v = q-adic valuation of n!+1 capped at max{a : q^a < X}).

Output: every composite u < X that divides n!+1 for some n, with all its witnesses n.

Correctness (proof.md, Lemma 1 and section 5): if u < X is composite and u | n!+1, then
each prime power q^e || u satisfies q > n, n < X/q and q^e < X, so (n, q, v) with
v >= e is in the pair file.  Hence u is a product of prime powers listed for the same
n, and enumerating those products recovers every u.  Conversely every product we
build divides n!+1 (the valuations are true lower bounds), so nothing spurious appears.

Usage: combine.py PAIRFILE X OUT_LIST [OUT_COUNTS]
"""
import sys
from collections import defaultdict


def read_pairs(path):
    X = None
    groups = defaultdict(list)
    with open(path) as fh:
        for line in fh:
            if line.startswith("#"):
                if "X=" in line:
                    X = int(line.split("X=")[1].split()[0])
                continue
            n, q, v = map(int, line.split())
            groups[n].append((q, v))
    return X, groups


def composite_divisors_below(pp, X):
    """All d < X built from prime powers in pp = [(q, vmax)], with Omega(d) >= 2."""
    pp = sorted(pp)
    out = []

    def rec(i, d, omega, fact):
        if i == len(pp):
            if omega >= 2:
                out.append((d, tuple(fact)))
            return
        q, vmax = pp[i]
        rec(i + 1, d, omega, fact)          # exponent 0
        dd = d
        for e in range(1, vmax + 1):
            dd *= q
            if dd >= X:
                break
            fact.append((q, e))
            rec(i + 1, dd, omega + e, fact)
            fact.pop()

    rec(0, 1, 0, [])
    return out


def main():
    pairfile, X_arg, out_list = sys.argv[1], int(sys.argv[2]), sys.argv[3]
    out_counts = sys.argv[4] if len(sys.argv) > 4 else None
    X, groups = read_pairs(pairfile)
    if X is not None and X != X_arg:
        sys.exit(f"pair file was computed for X={X}, not {X_arg}")
    X = X_arg
    found = {}
    for n, pp in groups.items():
        for d, fact in composite_divisors_below(pp, X):
            if d in found:
                found[d][0].append(n)
            else:
                found[d] = ([n], fact)
    us = sorted(found)
    with open(out_list, "w") as fh:
        fh.write(f"# composite u < {X} dividing n!+1 for some n; columns: u, witnesses n (all), factorization\n")
        for u in us:
            wits, fact = found[u]
            fs = "*".join(f"{q}^{e}" if e > 1 else f"{q}" for q, e in fact)
            fh.write(f"{u} {','.join(map(str, sorted(wits)))} {fs}\n")
    print(f"A({X}) = {len(us)}")
    if out_counts:
        grid = []
        k = 1
        while k <= X:
            for m in (1, 1.5, 2, 3, 5, 7):
                g = int(m * k)
                if 10 <= g <= X:
                    grid.append(g)
            k *= 10
        grid = sorted(set(grid))
        import bisect
        with open(out_counts, "w") as fh:
            fh.write("# x A(x)  (A(x) = number of composite u < x dividing some n!+1)\n")
            for g in grid:
                fh.write(f"{g} {bisect.bisect_left(us, g)}\n")


if __name__ == "__main__":
    main()
