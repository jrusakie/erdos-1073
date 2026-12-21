#!/usr/bin/env python3
"""
constants.py -- numerical values of the constants in Theorem 1 of proof.md.

c1 = sum_{s>=2} (s+1) * log((s+1)/2)^(s-1) / (s-1)!          (crude explicit form)
c0 = sum_{s>=2} I_s(1/(s+1))                                     (sharp form)

where I_s(alpha) is the density (in units of x/log x) of integers u <= x with exactly
s prime factors (with multiplicity), all >= x^alpha:
    I_1(g) = 1  (0 < g <= 1),
    I_s(a) = int_a^{1/s} I_{s-1}(t/(1-t)) dt / (t(1-t)).
Pure Python, no dependencies.
"""
import math


def c1(terms=60):
    return sum((s + 1) * math.log((s + 1) / 2) ** (s - 1) / math.factorial(s - 1) for s in range(2, terms))


def make_I(smax, N=20000):
    """Tabulate I_s on uniform grids of [0, 1/s] (exclusive of 0) for s <= smax."""
    tables = {1: None}

    def I(s, g):
        if s == 1:
            return 1.0 if 0 < g <= 1 + 1e-15 else 0.0
        grid, vals = tables[s]
        top = 1.0 / s
        if g >= top:
            return 0.0
        h = grid[1] - grid[0]
        k = int((g - grid[0]) / h)
        k = max(0, min(k, len(grid) - 2))
        w = (g - grid[k]) / h
        return vals[k] * (1 - w) + vals[k + 1] * w

    for s in range(2, smax + 1):
        top = 1.0 / s
        lo = 1e-3 * top
        h = (top - lo) / N
        grid = [lo + i * h for i in range(N + 1)]
        f = [I(s - 1, t / (1 - t)) / (t * (1 - t)) for t in grid]
        vals = [0.0] * (N + 1)
        for i in range(N - 1, -1, -1):          # cumulative trapezoid from the top
            vals[i] = vals[i + 1] + 0.5 * h * (f[i] + f[i + 1])
        tables[s] = (grid, vals)
    return I


def c0(smax=12):
    I = make_I(smax)
    parts = [(s, I(s, 1.0 / (s + 1))) for s in range(2, smax + 1)]
    return sum(v for _, v in parts), parts


if __name__ == "__main__":
    print(f"c1 = {c1():.6f}")
    total, parts = c0()
    for s, v in parts:
        print(f"  I_{s}(1/{s+1}) = {v:.6f}")
    print(f"c0 = {total:.6f}   (log 2 = {math.log(2):.6f})")
