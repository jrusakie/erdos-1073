#!/usr/bin/env python3
"""
check_counts.py LISTFILE  --  compare the counts of a final table with published values.

Counts, directly from the list, how many u are below each x, and compares with:
  * the values certified by erdosproblemaday.com (report 1073, x <= 2*10^8);
  * B. Jain's preprint (Zenodo 10.5281/zenodo.25141004): A(10^12) = 29985;
  * the pending OEIS A256519 edit (16 Dec 2026, not verified by OEIS): A(10^13) = 78773.
Only the values with x not larger than the bound of the list are compared.
"""
import bisect
import sys

PUBLISHED = [
    (10, 0, "erdosproblemaday"), (10**2, 1, "erdosproblemaday"), (10**3, 7, "erdosproblemaday"),
    (10**4, 28, "erdosproblemaday"), (10**5, 60, "erdosproblemaday"),
    (10**6, 131, "erdosproblemaday"), (10**7, 290, "erdosproblemaday"),
    (10**8, 719, "erdosproblemaday"), (15 * 10**7, 850, "erdosproblemaday"),
    (2 * 10**8, 960, "erdosproblemaday"),
    (10**12, 29985, "Jain 2026 (Zenodo)"),
    (10**13, 78773, "OEIS A256519, pending edit"),
]


def main():
    path = sys.argv[1]
    bound = None
    us = []
    for line in open(path):
        if line.startswith("#"):
            continue
        us.append(int(line.split()[0]))
    us.sort()
    # the bound X of the list is in the file name list_X.txt
    try:
        bound = int(path.rsplit("list_", 1)[1].split(".")[0])
    except (IndexError, ValueError):
        bound = us[-1] + 1
    allok = True
    for x, val, src in PUBLISHED:
        if x > bound:
            continue
        ours = bisect.bisect_left(us, x)          # number of u < x
        ok = ours == val
        allok &= ok
        print(f"A({x:>16}) = {ours:>7}   publicado: {val:>7}  ({src})  {'OK' if ok else 'DISTINTO'}")
    print(f"A({bound}) = {len(us)} según la lista")
    print("TODO COINCIDE" if allok else "HAY DIFERENCIAS")
    sys.exit(0 if allok else 1)


if __name__ == "__main__":
    main()
