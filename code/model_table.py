#!/usr/bin/env python3
"""model_table.py MODEL_OUTPUT LIST  --  the table of proof.md section 4.2.

Compares the model's prediction E(x) (output of code/bin/model) with the exact list of members
(data/list_X.txt): for each x of the model's grid {1, 2, 5}*10^k up to the end of the list it
prints E(x), A(x), A/E, the model's pq term E2 against the observed products of two distinct
primes, and the model's Omega >= 3 terms E3 + E4 + E5 + E6 against the observed members with
Omega(u) >= 3.  It also reports max |A/E - 1| on the grid for 10^9 <= x <= X and at the powers
of ten.

Usage: python3 code/model_table.py data/model_1e14.txt data/list_100000000000000.txt
"""
import bisect
import sys


def read_model(path):
    rows = []
    for line in open(path):
        if line.startswith('#'):
            continue
        v = line.split()
        x = int(float(v[0]))
        E2, Esq, E3, E4, E5, E6, tot = map(float, v[1:8])
        rows.append((x, E2, Esq, E3 + E4 + E5 + E6, tot))
    return rows


def read_list(path):
    """Return the sorted members u and, for each, its kind: 'pq', 'sq' (p^2) or 'big' (Omega >= 3)."""
    us, kinds, X = [], [], None
    for line in open(path):
        if line.startswith('#'):
            if 'u <' in line:
                X = int(line.split('u <')[1].split()[0])
            continue
        u, _wit, fac = line.split()
        omega, distinct = 0, 0
        for f in fac.split('*'):
            e = int(f.split('^')[1]) if '^' in f else 1
            omega += e
            distinct += 1
        kind = 'pq' if (omega == 2 and distinct == 2) else 'sq' if omega == 2 else 'big'
        us.append(int(u))
        kinds.append(kind)
    return us, kinds, X


def main():
    rows = read_model(sys.argv[1])
    us, kinds, X = read_list(sys.argv[2])
    pre = {'pq': [0], 'sq': [0], 'big': [0]}
    for k in kinds:
        for key in pre:
            pre[key].append(pre[key][-1] + (k == key))
    print("| x | E(x) | A(x) | A/E | E2(x) | observed pq | ratio | E3+...+E6 | observed Omega>=3 |")
    worst_grid, worst_pow = (0, 1.0), (0, 1.0)
    for x, E2, Esq, Ebig, tot in rows:
        if x > X:
            break
        i = bisect.bisect_left(us, x)              # members u < x
        A = i
        pq, big = pre['pq'][i], pre['big'][i]
        r = A / tot
        if x >= 10 ** 9:
            if abs(r - 1) > abs(worst_grid[1] - 1):
                worst_grid = (x, r)
            if str(x).rstrip('0') == '1' and abs(r - 1) > abs(worst_pow[1] - 1):
                worst_pow = (x, r)
        if str(x).rstrip('0') == '1' and x >= 10 ** 4:
            print(f"| 10^{len(str(x)) - 1} | {tot:,.1f} | {A:,} | {r:.3f} | {E2:,.1f} | {pq:,} | "
                  f"{pq / E2:.3f} | {Ebig:.1f} | {big} |".replace(',', ' '))
    print(f"max |A/E - 1| on the grid {{1,2,5}}*10^k, 10^9 <= x <= {X}: "
          f"{100 * abs(worst_grid[1] - 1):.2f} % (x = {worst_grid[0]}, A/E = {worst_grid[1]:.4f})")
    print(f"max |A/E - 1| at the powers of ten, 10^9 <= x <= {X}: "
          f"{100 * abs(worst_pow[1] - 1):.2f} % (x = {worst_pow[0]}, A/E = {worst_pow[1]:.4f})")


if __name__ == '__main__':
    main()
