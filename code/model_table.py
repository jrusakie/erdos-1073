#!/usr/bin/env python3
"""model_table.py MODEL_OUTPUT LIST  --  the tables of proof.md section 4.2.

Compares the model's prediction E(x) (output of code/bin/model: truncated weight W, with the
untruncated weight W0 in the last seven columns) with the exact list of members
(data/list_X.txt).  For each power of ten from 10^4 to the end of the list it prints E(x), A(x),
A/E, the model's pq term E2 against the observed products of two distinct primes, and the
Omega >= 3 terms E3 + ... + E6 against the observed members with Omega(u) >= 3.  It reports
max |A/E - 1| on the grid {1, 2, 5}*10^k for 10^9 <= x <= X and at the powers of ten, the
truncation T(x) = E0(x) - E(x) (E0 = untruncated model), and the Omega = 2 part E2 + Esq next to
F(x) of [Ja26, Table 1], which models the same members with other conventions.

Usage: python3 code/model_table.py data/model_1e14.txt data/list_100000000000000.txt
"""
import bisect
import sys

# F(x) of B. Jain (Zenodo 10.5281/zenodo.25141004), Table 1, x = 10^4 ... 10^12
JAIN_F = {10 ** 4: 18.5, 10 ** 5: 49.5, 10 ** 6: 122.8, 10 ** 7: 297.1, 10 ** 8: 720.0,
          10 ** 9: 1771.4, 10 ** 10: 4443.8, 10 ** 11: 11371.8, 10 ** 12: 29643.9}


def read_model(path):
    rows = []
    for line in open(path):
        if line.startswith('#'):
            continue
        v = line.split()
        e = list(map(float, v[1:8]))
        u = list(map(float, v[8:15]))
        rows.append({'x': int(v[0]), 'E2': e[0], 'Esq': e[1], 'Ebig': sum(e[2:6]), 'E': e[6],
                     'U2': u[0], 'Usq': u[1], 'Ubig': sum(u[2:6]), 'U': u[6]})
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


def is_pow10(x):
    return str(x).rstrip('0') == '1'


def main():
    rows = read_model(sys.argv[1])
    us, kinds, X = read_list(sys.argv[2])
    pre = {'pq': [0], 'sq': [0], 'big': [0]}
    for k in kinds:
        for key in pre:
            pre[key].append(pre[key][-1] + (k == key))

    def fmt(v, spec):
        return format(v, spec).replace(',', ' ')

    print("Model E(x) (indices with n!+1 >= u only) against the data:")
    print("| x | E(x) | A(x) | A/E | E2(x) | observed pq | ratio | E3+...+E6 | observed Omega>=3 "
          "| ratio |")
    worst_grid, worst_pow = (0, 1.0), (0, 1.0)
    for r in rows:
        x = r['x']
        if x > X:
            break
        i = bisect.bisect_left(us, x)              # members u < x
        r['A'], r['pq'], r['sq'], r['big'] = i, pre['pq'][i], pre['sq'][i], pre['big'][i]
        q = i / r['E']
        if x >= 10 ** 9:
            if abs(q - 1) > abs(worst_grid[1] - 1):
                worst_grid = (x, q)
            if is_pow10(x) and abs(q - 1) > abs(worst_pow[1] - 1):
                worst_pow = (x, q)
        if is_pow10(x) and x >= 10 ** 4:
            print(f"| 10^{len(str(x)) - 1} | {fmt(r['E'], ',.1f')} | {fmt(i, ',')} | {q:.3f} | "
                  f"{fmt(r['E2'], ',.1f')} | {fmt(r['pq'], ',')} | {r['pq'] / r['E2']:.3f} | "
                  f"{r['Ebig']:.1f} | {r['big']} | {r['big'] / r['Ebig']:.3f} |")
    print(f"max |A/E - 1| on the grid {{1,2,5}}*10^k, 10^9 <= x <= {X}: "
          f"{100 * abs(worst_grid[1] - 1):.2f} % (x = {worst_grid[0]}, A/E = {worst_grid[1]:.4f})")
    print(f"max |A/E - 1| at the powers of ten, 10^9 <= x <= {X}: "
          f"{100 * abs(worst_pow[1] - 1):.2f} % (x = {worst_pow[0]}, A/E = {worst_pow[1]:.4f})")

    print("\nTruncation T(x) = E0(x) - E(x), E0 = model without the condition n!+1 >= u:")
    print("| x | E0(x) | A/E0 | T(x) | T/E0 | T in Omega>=3 |")
    for r in rows:
        if r['x'] > X:
            break
        if is_pow10(r['x']) and r['x'] >= 10 ** 4:
            T = r['U'] - r['E']
            print(f"| 10^{len(str(r['x'])) - 1} | {fmt(r['U'], ',.1f')} | {r['A'] / r['U']:.3f} | "
                  f"{T:.1f} | {100 * T / r['U']:.2f} % | {r['Ubig'] - r['Ebig']:.1f} |")

    print("\nOmega = 2 part E2 + Esq against F(x) of [Ja26, Table 1] and the observed count:")
    print("| x | E2+Esq | F(x) [Ja26] | F - (E2+Esq) | relative | observed Omega=2 | obs/(E2+Esq) |")
    for r in rows:
        if r['x'] in JAIN_F:
            e = r['E2'] + r['Esq']
            F = JAIN_F[r['x']]
            obs = r['pq'] + r['sq']
            print(f"| 10^{len(str(r['x'])) - 1} | {fmt(e, ',.1f')} | {fmt(F, ',.1f')} | "
                  f"{F - e:.1f} | {100 * (F - e) / e:.2f} % | {fmt(obs, ',')} | {obs / e:.3f} |")


if __name__ == '__main__':
    main()
