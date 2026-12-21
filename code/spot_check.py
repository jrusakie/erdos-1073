#!/usr/bin/env python3
"""
spot_check.py LISTFILE [K] [SEED]  --  simple, independent spot check of a final table.

Picks K random rows (default 20) of data/list_X.txt and checks each one with Python's exact
integers, without using any of the C programs:
  * the listed factors multiply to u and are prime, and there are at least two of them
    (so u is composite);
  * u divides n! + 1 for the listed witness n (computed as 1*2*...*n mod u).
Prints one line per row and a final "K/K OK" when everything checks.
"""
import random
import sys


def is_prime(n):
    if n < 2:
        return False
    small = [2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37]
    for p in small:
        if n % p == 0:
            return n == p
    d, s = n - 1, 0
    while d % 2 == 0:
        d //= 2
        s += 1
    for a in small:                      # deterministic for n < 3.3e24
        x = pow(a, d, n)
        if x in (1, n - 1):
            continue
        for _ in range(s - 1):
            x = x * x % n
            if x == n - 1:
                break
        else:
            return False
    return True


def main():
    path = sys.argv[1]
    k = int(sys.argv[2]) if len(sys.argv) > 2 else 20
    seed = int(sys.argv[3]) if len(sys.argv) > 3 else None
    rows = [line.split() for line in open(path) if not line.startswith("#")]
    rng = random.Random(seed)
    sample = rng.sample(rows, min(k, len(rows)))
    ok = 0
    for u, w, f in sample:
        u, n = int(u), int(w.split(",")[0])
        factors = []
        for part in f.split("*"):
            b, _, e = part.partition("^")
            factors += [int(b)] * (int(e) if e else 1)
        prod = 1
        for p in factors:
            prod *= p
        composite = prod == u and len(factors) >= 2 and all(is_prime(p) for p in factors)
        r = 1
        for i in range(2, n + 1):
            r = r * i % u
        divides = (r + 1) % u == 0
        good = composite and divides
        ok += good
        print(f"u = {u:>16} = {f:<24} witness n = {n:>8}: "
              f"{'compuesto' if composite else 'NO COMPUESTO'}, "
              f"{'divide a n!+1' if divides else 'NO DIVIDE'}  {'OK' if good else 'FALLO'}")
    print(f"{ok}/{len(sample)} OK")
    sys.exit(0 if ok == len(sample) else 1)


if __name__ == "__main__":
    main()
