#!/usr/bin/env python3
"""
constants.py -- numerical values of the constants in Theorem 1 of proof.md.

If g(p) = #{1 <= n <= p-1 : p | n!+1} satisfies G(Y) = sum_{p<Y} g(p) <= C Y^(1+theta)
(for instance if g(p) <= C p^theta for all p), the method of proof.md section 2 gives
A(x) <= (c(theta) + o(1)) x / log x  with

    c(theta)   = sum_{s>=2} I_s(1/(s+theta))                                 (sharp form)
    c_e(theta) = sum_{s>=2} (s+theta) * log((s+theta)/2)^(s-1) / (s-1)!       (elementary form)

theta = 1   : trivial bound g(p) <= p-1                (c0 and c1 of the first draft)
theta = 2/3 : g(p) <= 3 p^(2/3), Lemma 6 of proof.md   (Theorem 1)
theta = 1/2 : shown only for comparison (not proved here)

I_s(alpha) is the density (in units of x/log x) of integers u <= x with exactly s prime
factors (with multiplicity), all >= x^alpha:
    I_1(g) = 1  (0 < g <= 1),
    I_s(a) = int_a^{1/s} I_{s-1}(t/(1-t)) dt / (t(1-t)),
and I_2(a) = log((1-a)/a) in closed form (used as a check).
Pure Python, no dependencies.
"""
import math


def c_elem(theta, terms=80):
    return sum((s + theta) * math.log((s + theta) / 2) ** (s - 1) / math.factorial(s - 1)
               for s in range(2, terms))


def make_I(smax, N=40000):
    """Tabulate I_s on uniform grids of (0, 1/s] for s <= smax (cumulative trapezoid)."""
    tables = {}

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
        for i in range(N - 1, -1, -1):
            vals[i] = vals[i + 1] + 0.5 * h * (f[i] + f[i + 1])
        tables[s] = (grid, vals)
    return I


def c_sharp(theta, I, smax):
    parts = [(s, I(s, 1.0 / (s + theta))) for s in range(2, smax + 1)]
    return sum(v for _, v in parts), parts


if __name__ == "__main__":
    smax = 12
    I = make_I(smax)
    # closed-form check for s = 2
    for a in (1 / 3, 3 / 8, 2 / 5):
        assert abs(I(2, a) - math.log((1 - a) / a)) < 1e-6, (a, I(2, a))
    for name, theta in (("1", 1.0), ("2/3", 2 / 3), ("1/2", 0.5)):
        total, parts = c_sharp(theta, I, smax)
        print(f"theta = {name}:")
        for s, v in parts:
            if v > 5e-7:
                print(f"    I_{s}(1/({s}+{name})) = {v:.6f}")
        print(f"  c({name})   = {total:.6f}")
        print(f"  c_e({name}) = {c_elem(theta):.6f}")
