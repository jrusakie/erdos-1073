# Referee report on `proof.md` (Erdős #1073), review 5

- **Reviewed file:** `proof.md` as committed in e861975 (HEAD): 668 lines, 44 121 bytes, SHA-256 `98fabc20fecfdcdf…`. Line numbers refer to this version. The working tree was clean when I started.
  - `submission/body.md` is not in git (`.gitignore`, `submission/`). I read it as it is on disk: 117 lines, SHA-256 `2bfe7d665aa7caf0…`.
- **Scope**, as requested:
  - (A) follow-up of issues 1–2 and nits 3.1–3.10 of `notes/review_proof_4.md`;
  - (B) an adversarial check of `git diff 86d2a21 e861975`:
    - `code/model.c`: the truncation, the closing sums, the Lucy_Hedgehog tables, and whether "exact up to floating-point rounding" holds;
    - `code/model_naive.c` and `code/model_check.py --deep`, plus a check of my own at points they do not cover;
    - §4.1 (the five conventions against Jain's printed F(x)), §4.2 (every number and table), §0 item 3, the bound O((log x)²/loglog x) and the comparison with [Ja26];
    - the nit fixes: Remark 4.3, the formal version of Lemma 6, Bonferroni, §6, thread counts and timings, `prime_counts.c`;
    - `README.md`, `code/README.md`, `COMPROBACIONES.md` (check 9, with and without `--deep`), the new section of `RESEARCH.md`, and `submission/body.md`.
  - The placeholders [[V14]], [[B10]] and [[REVIEWS]] are ignored.
- **Method:** I derived the results by hand first, then checked them with programs of my own, written from scratch (see "Computations"). I did not take the commit message, `RESEARCH.md` or code comments as evidence. All data files were opened read-only.
- **Limits:**
  - I changed no repository file apart from this report, and used only read-only git commands (`status`, `log`, `diff`, `show`, `check-ignore`).
  - Everything ran on one thread, and no run took more than about 2 minutes. `verify_sweep` at 10^14 used 13 cores the whole time.
  - I compiled `model.c`, `model_naive.c` and `prime_counts.c` into the session scratchpad. My builds of `model` and `model_naive` have the same SHA-256 as those in `code/bin/`. I ran `code/bin/model` and `code/bin/model_naive` only through check 9.
  - I did not run or rebuild `sweep`, `verify_sweep`, `brute` or `check_table`, and did not touch `data/raw/ver_pairs_100000000000000.txt` or `scratch/`.
  - Network: none. I read [Ja26] from the local copy `notes/raw/jain_zenodo_25141004/erdos-1073-factorial.pdf` (SHA-256 `5e73fb240906bf44…`). Nothing was published. 64 GB of disk were free at the end.

## Verdict

| Severity | Count | Items |
|---|---|---|
| FATAL | 0 | — |
| SERIOUS | 0 | — |
| MINOR | 2 | 1, 2 |
| Nits | 8, in one list | 3 |
| OK | — | review 4's two issues and ten nits, all fixed (table below); items 4–11 |

**No FATAL or SERIOUS error.** None of the findings affects Theorem 1, the exact values of A(x), the lists, §4.3, §5 or the formal statements.

**The new model computation is right.** I checked it three ways:
- My own direct sum reproduces all 14 columns of `model.c` at every grid point up to 10^10, including 5·10^9 and 10^10, which `--deep` does not reach. It agrees both with the default sieve limit and with the limit lowered so that both kinds of Lucy table are used.
- An independent formula reproduces the truncated part T(x) = E⁰ − E to 2·10^{−6} at every grid point up to 10^14.
- The Lucy tables in double precision are within 2·10^{−13} of my double-double tables.

So "exact up to floating-point rounding" is justified. Every number in the §4.2 tables, the grid claims, the T table and the comparison with Jain (0.32–0.02 %) is correct.

**Two MINOR problems**, both in the text around correct numbers:
1. "E⁰ … slightly closer than E at 10^9 and 10^10" understates the case.
   - E⁰ is closer to A at 10 of the 16 grid points, and 3–15 times closer at 10^9 and 10^10. On the grid maximum it is also better (1.48 % against 1.72 %).
   - The totals cannot separate E and E⁰, since T(x) < √E(x) at every grid point. The Ω ≥ 3 counts can, and they favour E. The paper should rest its case on them.
2. Convention 5 says that Jain imposes n!+1 ≥ u everywhere. His term for n = (q−1)/2 has no truncation condition, and his Table 1 includes it.
   - Read this way, the printed formula reproduces all seven of his values from 10^4 to 10^10 to the printed digit, which confirms the paper's reading of the garbled formula.
   - Conventions 1–3 account for 5.0 of the 5.6 units of offset at 10^9. The untruncated term at u = 6 and u = 35 accounts for the remaining 0.625.
   - Convention 2 also omits the index n = (q−1)/2.

**Eight nits** (item 3):
- the truncation bound is not sharp;
- an Ω ≥ 3 excess of 2.5σ at 10^14 is waved away as "small counts";
- 0.027 after Bonferroni is still below 0.05;
- the 10^14 verifier timing cites a log entry that does not exist yet;
- a timing in `model_naive.c`;
- residues of review 4's nits 5–6 in `code/README.md` and `Stewart.lean`;
- two slips in `RESEARCH.md`.

**Review 4.** Both issues and all ten nits are fixed. Issues 1–2 of this report and nits 3.2, 3.3, 3.6 and 3.7 are residues of those fixes.

---

## Issues

### 1. MINOR: §4.2 understates how much closer the untruncated E⁰ is to A(x)

**Location:** `proof.md` l. 418–420: "E⁰ is within 1.48 % of A on the same grid, slightly closer than E at 10^9 and 10^10. But it counts indices that cannot be witnesses, and its Ω ≥ 3 part is a third too large there".

**Problems.**
- E⁰ is closer to A than E at 10 of the 16 grid points: every point from 10^9 to 2·10^12 except 2·10^10. E is closer at 2·10^10 and at the six points from 5·10^12 on.
- At 10^9 and 10^10 the difference is not slight: 0.50 % against 1.72 %, and 0.08 % against 1.17 %. At 10^11 and 10^12 it is 0.46 % against 0.98 %, and 0.22 % against 0.45 %.
- On the paper's own headline measure, the maximum over the grid, E⁰ also does better: 1.48 % against 1.72 %.
- The cause is a coincidence. At 10^9 the observed products pq exceed E₂ by 23.5 (1 786 against 1 762.5). The impossible Ω = 2 part of T, T₂ + T_sq = 21.2 + 0.4, nearly fills that gap.

| x | A(x) | E(x) | A/E − 1 | E⁰(x) | A/E⁰ − 1 | closer | T/√E |
|---|---|---|---|---|---|---|---|
| 10^9 | 1 837 | 1 805.9 | +1.72 % | 1 846.2 | −0.50 % | E⁰ | 0.95 |
| 2·10^9 | 2 402 | 2 373.6 | +1.20 % | 2 416.5 | −0.60 % | E⁰ | 0.88 |
| 5·10^9 | 3 465 | 3 416.1 | +1.43 % | 3 462.6 | +0.07 % | E⁰ | 0.80 |
| 10^10 | 4 562 | 4 509.1 | +1.17 % | 4 558.4 | +0.08 % | E⁰ | 0.73 |
| 2·10^10 | 5 926 | 5 962.7 | −0.62 % | 6 014.7 | −1.48 % | E | 0.67 |
| 5·10^10 | 8 696 | 8 651.6 | +0.51 % | 8 707.3 | −0.13 % | E⁰ | 0.60 |
| 10^11 | 11 602 | 11 489.8 | +0.98 % | 11 548.4 | +0.46 % | E⁰ | 0.55 |
| 2·10^11 | 15 409 | 15 285.5 | +0.81 % | 15 347.0 | +0.40 % | E⁰ | 0.50 |
| 5·10^11 | 22 462 | 22 351.2 | +0.50 % | 22 416.6 | +0.20 % | E⁰ | 0.44 |
| 10^12 | 29 985 | 29 851.2 | +0.45 % | 29 919.6 | +0.22 % | E⁰ | 0.40 |
| 2·10^12 | 39 989 | 39 930.2 | +0.15 % | 40 001.6 | −0.03 % | E⁰ | 0.36 |
| 5·10^12 | 58 709 | 58 792.4 | −0.14 % | 58 868.0 | −0.27 % | E | 0.31 |
| 10^13 | 78 773 | 78 911.6 | −0.18 % | 78 990.3 | −0.28 % | E | 0.28 |
| 2·10^13 | 105 805 | 106 060.1 | −0.24 % | 106 142.0 | −0.32 % | E | 0.25 |
| 5·10^13 | 156 916 | 157 095.5 | −0.11 % | 157 181.9 | −0.17 % | E | 0.22 |
| 10^14 | 211 588 | 211 758.9 | −0.08 % | 211 848.7 | −0.12 % | E | 0.20 |

**Why it matters.** The sentence suggests that the truncation leaves the fit of the totals about where it was. In fact the totals favour E⁰ up to 2·10^12. The paper's case for E is correct, but it should rest on the right evidence:
- The totals cannot separate E from E⁰. T(x) is below one Poisson standard deviation √E(x) at every grid point (last column).
- The Ω ≥ 3 counts can. At 10^9 and 10^10 the observed 44 and 72 lie 1.9σ and 2.4σ below E⁰'s Ω ≥ 3 part (58.9 and 96.0). They lie only 0.6σ and 0.05σ above E's (40.1 and 71.6).

**Fix:** replace l. 418–420 with, for example: "E⁰ is within 1.48 % of A on the same grid. It is closer to A than E at 10 of the 16 points (0.50 % against 1.72 % at 10^9, 0.08 % against 1.17 % at 10^10), because its impossible Ω = 2 part happens to fill the excess of observed products pq there. The totals cannot separate the two: T(x) is below √E(x), one Poisson standard deviation, at every grid point. The Ω ≥ 3 counts can. E⁰'s Ω ≥ 3 part is a third too large at 10^9 and 10^10: the observed 44 and 72 are 1.9 and 2.4 standard deviations below its 58.9 and 96.0, and on the grid the observed counts are 0.71–1.01 times it. E⁰ also counts indices that cannot be witnesses."

### 2. MINOR: Jain's term for n = (q−1)/2 carries no truncation condition, so convention 5 and the account of the offset are inaccurate

**Locations:**
- `proof.md` l. 374 (convention 5): "both sums impose n!+1 ≥ u (he does it through R(p,q) and indicator functions)";
- l. 369–370 (convention 2): "his generic count R(p,q) includes n = p−1 and n = (p−1)/2, on top of the family terms";
- l. 424–426: "A nearly constant offset of 5.6–7.3 units is what conventions 1–3 of §4.1 produce";
- l. 364–365: "our reading, since the text layer of the PDF garbles its layout".

**Problems.**
- **Jain's formula.** In the text layer of [Ja26, §5], the four pair terms of F(x) are:
  - R(p,q)/((p−1)(q−1));
  - 1_{p≥5}·1_{(p−1)!+1≥pq}/(q−1);
  - 1_{p≡3 (4), p>3}·1_{((p−1)/2)!+1≥pq}/(2(q−1));
  - 1_{q≡3 (4), q<2p}/(2(p−1)).

  The square terms are analogous. The last pair term, which is the half-factorial family modulo q (n = (q−1)/2), has no factorial indicator. The sum also runs over all primes p, which is why the factors 1_{p≥5} and 1_{p>3} are needed.
- **Effect.** The untruncated term matters for exactly two u, neither of which can have a witness:
  - u = 35 = 5·7, where n = 3 and 3!+1 = 7 < 35. The weight is 1/(2·4) = 1/8.
  - u = 6 = 2·3, where n = 1 and 1!+1 = 2 < 6. The weight is 1/(2·1) = 1/2, and this is the only nonzero term with p < 5.

  Together they add 0.625 to F(x) for every x ≥ 35.
- **His Table 1 includes them.** I evaluated the printed formula read this way pair by pair (`jainF.c`), for x = 10^4, …, 10^10:

  | x | 10^4 | 10^5 | 10^6 | 10^7 | 10^8 | 10^9 | 10^10 |
  |---|---|---|---|---|---|---|---|
  | printed formula (mine) | 18.47 | 49.51 | 122.85 | 297.06 | 720.01 | 1 771.43 | 4 443.78 |
  | [Ja26, Table 1] | 18.5 | 49.5 | 122.8 | 297.1 | 720.0 | 1 771.4 | 4 443.8 |

  - All seven values match to the printed digit.
  - Each alternative reading misses all seven values (the lists run from 10^4 to 10^10):
    - truncating the q-term at u = 35 only gives 18.35, 49.39, 122.72, 296.93, 719.88, 1 771.30 and 4 443.65;
    - truncating it at u = 35 and u = 6 gives 17.85, 48.89, 122.22, 296.43, 719.38, 1 770.80 and 4 443.15;
    - dropping only the (2, 3) term gives values 0.5 below the matching ones, for example 1 770.93 at 10^9.
  - So convention 5 is wrong as stated. On the other hand, the paper's reading of the garbled formula is confirmed, and it can now say so.
- **The offset.** Changing our E₂ + E_sq into his F one convention at a time (`jainF.c`, `jainF2.c`) gives:

  | step | 10^9 | 10^10 |
  |---|---|---|
  | our E₂ + E_sq | 1 765.796 | 4 437.570 |
  | conv. 1: denominators (p−1), (q−1) | +1.605 | +1.794 |
  | conv. 2: R(p,q) also counts n = p−1 and (p−1)/2 | +2.997 | +3.371 |
  | R(p,q) also counts n = (q−1)/2 for q ≡ 3 (mod 4), on top of the q-term (not in the list) | +0.108 | +0.111 |
  | conv. 3: no correction for q ≡ 1 (mod 4) (n = (q−1)/2 counted as generic; Wilson term at q = 2p−1) | +0.298 | +0.308 |
  | untruncated q-term at u = 35 | +0.125 | +0.125 |
  | q-term at (p, q) = (2, 3), u = 6 | +0.500 | +0.500 |
  | = printed F(x) | 1 771.428 | 4 443.778 |

  - Conventions 1–3, with convention 2 extended to n = (q−1)/2, produce 5.01 of the 5.63 units at 10^9 and 5.58 of the 6.21 at 10^10. The remaining 0.625 is the untruncated q-term.
  - At 10^11 and 10^12, Jain's values also include his Mertens approximation for q > 5·10^9, whose error he states is below 1. So the offsets of 6.8 and 7.3 units are not pure convention effects either.
- **Convention 2** omits n = (q−1)/2. R(p,q) counts that index on top of the q-term when q ≡ 3 (mod 4), which adds 0.11 units (row 4 above).

**Fix:**
- Convention 2: "his generic count R(p,q) counts every n < p with n!+1 ≥ pq, including n = p−1, n = (p−1)/2 and n = (q−1)/2, on top of the family terms; we count every index once;".
- Convention 5: "both sums impose n!+1 ≥ u (he does it through R(p,q) and indicator functions), except in his term for n = (q−1)/2, which has none. Since his sum runs over all primes, this adds 1/2 for u = 6 and 1/8 for u = 35, neither of which can have a witness."
- l. 364–365: "our reading of the PDF's text layer, which garbles the layout; read this way, the formula reproduces his Table 1 to the printed digit at x = 10^4, …, 10^10".
- l. 424–426: "Of this offset (5.6 units at 10^9 and 6.2 at 10^10), conventions 1–3 produce 5.0 and 5.6 units, mostly through convention 2, and convention 5 the remaining 0.625. At 10^11 and 10^12 his values also include his Mertens approximation for q > 5·10^9."
- `body.md` l. 84 can stay as it is. Its phrase "counts only witnesses with n!+1 ≥ u" is then literally one of the differences.

### 3. Nits

1. **The truncation bound, l. 358–360:** "changes the total by O((log x)²/loglog x)".
   - This is a valid upper bound. Each of the O(log x/loglog x) affected indices contributes at most Σ_{u<x} g_n(u)/u = O(log x).
   - It is not the order. Index n contributes about Σ_{u<x, P⁻(u)>n} 1/u ≍ log x/log n, and summing over n ≤ N(x) ≈ log x/loglog x gives (log x/loglog x)².
   - Numerically, (log x/loglog x)² is 46.7 at 10^9 and 86.2 at 10^14, against T = 40.3 and 89.8. The stated (log x)²/loglog x is 141.7 and 299.2.
   - Fix: write "O((log x/loglog x)²)".
2. **The Ω ≥ 3 excess at 10^14, l. 406–407:** "with no trend; these counts are small (44 to 689)".
   - At 689, one Poisson standard deviation is 4 %. The excess at 10^14, 689 against 627.5, is 2.5σ, with a one-sided Poisson tail of 0.008.
   - It is not confined to one point:
     - from 2·10^12 on, the ratio is 1.05–1.10 at all six grid points;
     - on the disjoint ranges [10^12, 10^14) and [10^13, 10^14) the counts are 469 against 412.9 (2.8σ) and 293 against 260.6 (2.0σ);
     - by Ω at 10^14: 648 against 599.9 for Ω = 3 (2.0σ), and 41 against 27.6 for Ω ≥ 4 (2.6σ).
   - The cumulative grid points are nested, so "no trend" is weak evidence either way.
   - Fix: report the excess and its size, and leave its origin open: a fluctuation, the rule p^{−(e−1)}, or independence across three primes. "Small counts" does not explain it.
3. **Bonferroni, l. 519–522 and `body.md` l. 80.**
   - 0.027 is still below 0.05, so the correction alone does not make the deviation insignificant. Reading it as a fluctuation rests on its absence in the larger range (3.16·10^6, 10^7) and on the pooled p-value of 0.18.
   - My values: χ² = 21.307 with 7 degrees of freedom gives p = 0.00334; Bonferroni gives 0.0267 and Šidák 0.0264.
   - Fix: "0.027 after Bonferroni's correction, still below 0.05; we read it as a fluctuation because it does not persist …".
4. **`code/README.md` l. 39–40:** "`verify_sweep` with 13 threads … 10^14 in about 4 h (`data/verification.log`)".
   - The log has no 10^14 entry yet. The run (pid 27588) had been going for 2 h 34 min at 06:04 on 2026-12-21.
   - The figure is a projection (1 232 s at 10^13 × about 12).
   - Fix: put in the logged time once V14 is in. Do the same for `COMPROBACIONES.md` l. 101, "hasta 10¹⁴ están en `data/verification.log`", which predates this commit.
5. **`code/model_naive.c` l. 14:** "about a minute for X = 2e9". My build took 24.7 s, with another computation using 13 of the 15 cores. `code/README.md` l. 48 says "about 25 s".
6. **`lean/Erdos1073/Stewart.lean`, docstrings at l. 7–9 and 191–192.**
   - They still call the count over [0, p) (`Finset.range p`) "the number g(p) of witnesses". For p = 2 that count is 2, while g(2) = 1.
   - `proof.md` l. 172–173 now has it right. The file is unchanged since 53e175c.
   - Fix: "(for odd p this is g(p); `g_cube_le` states it for g)".
7. **`code/README.md` l. 61:** `check_lean.sh` checks "that every theorem uses only `propext`, `Classical.choice` and `Quot.sound`". This is the wording that review 4's nit 5 fixed in §6. Write "the main theorems (21; the others enter through them)".
8. **`RESEARCH.md` l. 227 and l. 244.**
   - "El término con Ω ≥ 3 queda entre 0,93 y 1,10 veces lo observado" inverts the ratio. The observed counts are 0.93–1.10 times the prediction.
   - "0,0033 × 8 = 0,027": 0.0033 × 8 = 0.0264. The unrounded p-value 0.00334 gives 0.0267.

---

## Follow-up of review 4

| # | Review 4 issue | Status at HEAD | Text relied on |
|---|---|---|---|
| 1 | SERIOUS: E(x) counts indices with n!+1 < u | Fixed | l. 342–345: "A witness of u satisfies n < P⁻(u) (Lemma 1) and n!+1 ≥ u, so the expected number of witnesses of u is W(u) = Σ_{n < P⁻(u), n!+1 ≥ u} …". `model.c` l. 14–17 (W with n!+1 ≥ u, W0 without) and l. 26–30 (truncation through g_n(u)). The main table (l. 391–401) and the grid sentence (l. 403–407) use the truncated E. E⁰ and T(x) are shown separately (l. 409–420). §0 l. 70–72 and `README.md` l. 27–30: "within 1.72 % … within 0.45 % from 10^12 on". I reproduced all of these (items 5, 7). Residues: issue 1 and nit 3.2 here. |
| 2 | MINOR: E(x) is a variant of Jain's model; the 0.13 % comparison | Fixed | §4.1 heading (l. 338): "[heuristic; our version of the model of [Ja26, §5]]". l. 363–374: "Relation to [Ja26]", five conventions. The 0.13 % comparison is gone. l. 422–425 compare with truncation on both sides: "1 765.8, 4 437.6, 11 365.0 and 29 636.6 … higher by 0.32, 0.14, 0.06 and 0.02 %". `model.c` l. 4–5: "our version of the model of B. Jain". `README.md` l. 27: "Our finite-x version of Jain's model". `body.md` l. 1: "(re-derived and tested)"; l. 84: "its second-order conventions differ slightly from his". Residue: issue 2 here. |
| 3.1 | "computed exactly" | Fixed | §0 l. 71, `README.md` l. 28 and `body.md` l. 84: "evaluated by exact enumeration". With the Lucy tables the prime sums are exact up to rounding (item 5), so the phrase is now accurate. |
| 3.2 | Mertens "below one unit" | Fixed (moot) | l. 379–383: "These come from a sieve for t ≤ 10^8 and, beyond, from tables of Σ_{q≤⌊N/k⌋} 1/q … built by the Lucy_Hedgehog recursion … So E(x) is exact up to floating-point rounding." Mertens' formula is no longer used. From 86d2a21 to e861975, E⁰ dropped by 0.018 at 10^13 and 0.146 at 10^14; that is the old approximation's error, within review 4's bounds (0.09 and 0.71). |
| 3.3 | "rises steadily" | Fixed | l. 406–407: "The members with Ω(u) ≥ 3 are 0.93–1.10 times E_{≥3} …, with no trend". Residue: nit 3.2 here. |
| 3.4 | The regression test never reaches the Mertens branch | Fixed | l. 384–387: "With the option `--deep` it also compares them with `code/model_naive.c` … at every grid point up to 2·10^9, with the sieve limit 10^8 and with the limit lowered to 10^5, so that the Lucy tables are used." I ran it: `MODEL CHECK OK`, maximal difference 0 (item 6). |
| 3.5 | §6 "every theorem" | Fixed | l. 635–636: "prints the axioms of the main theorems above (21; the auxiliary ones enter through them)". The three auxiliary results are used by printed theorems (item 9). Residue: `code/README.md` l. 61 (nit 3.7). |
| 3.6 | Lemma 6, formal version, for p = 2 | Fixed | l. 172–173: "(`card_witnesses_cube_le`, which counts n ∈ [0, p)) gives g(p)³ ≤ 27p² for odd p, and `g_cube_le` (`Lemma5.lean`) states it for g itself". Residue: the `Stewart.lean` docstrings (nit 3.6). |
| 3.7 | B^∓ undefined | Fixed | l. 458: "B^∓(p) = [m! ≡ ∓1 (mod p)], and B⁻(p) + B⁺(p) = [p ≡ 3 (mod 4)]". |
| 3.8 | χ² reporting | Fixed | l. 519–522: "0.003 is the smallest of eight p-values from disjoint subsamples (four ranges, two classes), 0.027 after Bonferroni's correction". `body.md` l. 80: "One of eight disjoint subsamples (p ≡ 1 (mod 4), 10^6 < p ≤ 3.16·10^6) gives 0.003, which is 0.027 after Bonferroni's correction; the deviation does not persist up to 10^7." Residue: the wording (nit 3.3). |
| 3.9 | Thread count | Fixed | `code/README.md` l. 38: "`sweep` with 14 threads X = 10^12 in 24 s, 10^13 in 4.4 min, 10^14 in 44 min". `body.md` l. 57: "found in 44 minutes with 14 threads". The sweep logs show threads=14 and 24.3 s, 263.5 s and 2 625.4 s. |
| 3.10 | `prime_counts` timing | Fixed | `code/prime_counts.c` l. 13: "(default 1e14; one thread, about 11 s for 1e14)". My `-O2` build took 10.1 s. |

---

## Checked and found correct

### 4. OK: `code/model.c`, by hand

- **Truncation** (header l. 26–30; `dfs` l. 202–213; `trunc_one` l. 184–188).
  - The term of index n is g_n(u)/u, and f_n(p) ≠ 1 only for p = n+1 and p = 2n+1.
  - Since n < P⁻(u), p = n+1 can only be p1.
  - The prime 2n+1 ≤ 33 (n ≤ 16 at 10^14) is tracked by the bit mask, which `main` seeds with p1 (l. 278). It gives f_n = 0 when 2n+1 ≡ 1 (mod 4) (`if (g == 0) continue`).
  - Prime powers enter once per distinct prime, as W = Σ Π P_p(n) p^{−(e−1)} requires.
- **Closing sum** over the largest prime q ∈ (plast, t], with u = mq.
  - Index n is removed if and only if mq > n!+1, that is, q > ⌊B[n]/m⌋. This holds because q is an integer, and the division is exact integer division.
  - The removed part is g_n(m)/m·(S(t) − S(max(⌊B[n]/m⌋, plast))), plus V2[n] − 1/(2n+1) when q = 2n+1 lies in that range. f_n(q) = q is impossible there, since q > p1 > n.
  - The early `break` once ⌊B[n]/m⌋ ≥ t is valid, because B[n] = n!+1 increases.
  - The branch for exponents e ≥ 2 and the prime powers p1^{e1} use `trunc_one` on explicit u.
- **Lucy tables.** The sums S(⌊N/m⌋) are needed for N = x−1 (`LX`) and N = n!+1 (`LB[n]`), with m < N/T0 ≤ √N.
  - The guards hold: `main` requires 2√XMAX ≤ T0 (l. 238–239), `lucy_new` exits if √N > T0 (l. 116), and `S_of` exits when an entry is missing (l. 140–143).
  - At start-up the table for N = T0 is compared with the sieve (l. 243–250).
- **Overflow.** In the loop at l. 215–218, m·q ≤ 2(x−1) by Bertrand, far below 2^64. All sums are compensated.
- I re-derived W(p,q) and a(p) of §4.1 in the three cases q > 2p−1, q ≤ 2p−3 and q = 2p−1. Both agree with the closed form in the header (l. 19–24).

### 5. OK: `code/model.c` by computation, and "exact up to floating-point rounding"

- **Rerun at 10^14.** My build reproduces `data/model_1e14.txt` byte for byte in 112 s, with a self-test deviation of 9.33·10^{−15}. This matches `data/raw/model_1e14_v6.log`.
  - `data/model_1e14.txt` is identical to `data/raw/model_1e14_v6.txt`.
  - `shasum -a 256 -c data/SHA256SUMS` gives 7 × OK.
- **`mydirect.c`, my direct sum, written from scratch.**
  - It factors every u < 10^10 coprime to 6 and computes 2u·W(u) = Σ_n 2g_n(u) in integers, index by special index.
  - All 14 columns are identical, as printed, at all 25 grid points from 10^2 to 10^10. They match both `data/model_1e14.txt` (T0 = 10^8, so `LX` is used for x > 5·10^8) and `model 1e10 2e5` (T0 = 2·10^5, so `LX` and `LB[10..13]` are used).
  - This covers 5·10^9 and 10^10, which `--deep` does not reach.
- **`tcheck.c`: T(x) = E⁰ − E by a different method.**
  - For each index n it sums over the u with P⁻(u) > max(n, 3), using Möbius inversion over the small primes and the special primes n+1 and 2n+1.
  - The prime sums come from my own Lucy tables in double-double arithmetic.
  - At all 37 grid points from 10^2 to 10^14, T, T₂, T_sq and T_{≥3} agree with `model.c`'s U − E columns to within 2·10^{−6}, the rounding of the printed digits. For example, T(10^9) = 40.302047 and T(10^14) = 89.806279.
- **Rounding of the Lucy tables.**
  - I copied `lucy_new` verbatim. Its double-precision table for N = 10^14 − 1 differs from my double-double table by at most 1.9·10^{−13}.
  - The prefixes that use the tables carry a weight of about 1.8·10^5 at 10^14 (review 4), so the effect on E(10^14) is below 4·10^{−8}.
  - "Exact up to floating-point rounding" is therefore justified, and so are the six printed decimals.

### 6. OK: `code/model_naive.c` and `model_check.py --deep`

- **`model_naive.c`** factors every u < X coprime to 6 with a segmented sieve and evaluates W and W0 from the definition.
  - The special indices are the values p_i − 1 and (p_i − 1)/2 that lie in [1, p1 − 1], with duplicates removed; the only coincidence is (q−1)/2 = p1 − 1 for q = 2p1 − 1.
  - Every other index counts 1/u, and the first valid index comes from n!+1 ≥ u.
  - It shares only the definition of W with `model.c`: no closed forms, prime sums or Lucy tables. I found no error.
  - X ≤ 4·10^9 is enforced (l. 66).
- **`model_check.py --deep`** runs `model_naive 2e9`, `model 2e9` and `model 2e9 1e5`. It requires the same grid points from all three and a maximal difference of 10^{−5}; the short test allows 10^{−4}.
  - At T0 = 10^5 both kinds of table are built: `LX` for x > 5·10^5, and `LB[10..12]`. At T0 = 10^8 only `LX` is built, for x > 5·10^8.
- **Check 9**, run with the repository binaries as `COMPROBACIONES.md` says:
  - `python3 code/model_check.py`: `MODEL CHECK OK` in 4.5 s, with all 14 columns equal at 10^5 and 10^6;
  - `--deep`: `MODEL CHECK OK` in 30.3 s, with maximal difference 0 for both runs at all 23 grid points.

### 7. OK: the §4.2 tables and grid claims, §0 item 3 and `README.md` (apart from issue 1 and nit 3.2)

- `model_table.py` and my own parser (`gridstats.py`, which checks that every factorization multiplies back to u) reproduce every entry of the main table and of the T table. They also confirm:
  - max |A/E − 1| = 1.721 % at 10^9, 0.977 % from 10^11 on, and 0.448 % from 10^12 on;
  - 1.72, 1.17, 0.98, 0.45, 0.18 and 0.08 % at the powers of ten;
  - pq/E₂ = 0.9942–1.0134, and Ω ≥ 3 against E_{≥3} = 0.932–1.098;
  - for E⁰, a maximum of 1.475 % (at 2·10^10), and observed/E⁰_{≥3} = 0.747 and 0.751 at 10^9 and 10^10 (0.712–1.015 on the grid);
  - E₂ + E_sq = 1 765.80, 4 437.57, 11 365.00 and 29 636.60, against Jain's F(x) (0.32, 0.14, 0.06 and 0.02 %);
  - at 10^14, 648 members with Ω = 3 and 41 with Ω ≥ 4.
- §0 l. 70–72, `README.md` l. 27–30 and `body.md` l. 84 quote the same figures. "At 10^14 it predicts 211 759 members" is E(10^14) = 211 758.9.

### 8. OK: §4.1 (apart from issue 2 and nit 3.1)

- W(u) (l. 345) is the right expected count: a witness needs n < P⁻(u) (Lemma 1) and u ≤ n!+1.
- The three cases of W(p,q) check out (item 4).
- The justification of convention 3 is right. (q−1)! = (−1)^{(q−1)/2}·((q−1)/2)!², so ((q−1)/2)!² ≡ −1 for q ≡ 1 (mod 4). Then ((q−1)/2)! is a square root of −1 and cannot be −1 itself.
- Conventions 1, 3 and 4 match the printed formula.
- l. 426–427 is fair: "[Ja26] also reports an earlier evaluation without the truncation conditions; it is not specified enough to compare". Without truncation the printed formula gives 1 795.6 at 10^9 for p ≥ 5 (review 4), not Jain's 1 789.6, and [Ja26] says no more about that evaluation.

### 9. OK: the nit fixes in `proof.md`, and the §5 note

- **Remark 4.3, l. 458.** B⁻ + B⁺ = [p ≡ 3 (mod 4)] holds because m!² ≡ (−1)^{(p+1)/2}.
- **Lemma 6, formal version, l. 169–174.**
  - For odd p, n = 0 is not a witness (0!+1 = 2), so the count over [0, p) is g(p).
  - `g_cube_le` (`Lemma5.lean` l. 31–36) applies `Finset.card_le_card` to `Ico 1 p ⊆ range p`.
- **§6, l. 635–636.** `CheckAxioms.lean` has 21 `#print axioms` lines. The three auxiliary results are used by printed theorems:
  - `factorial_add_one_le_pow` in `cardFactors_factorial_add_one_le`;
  - `memB_iff` in `A_eq_card` and `card_le_A`;
  - the soundness of `certOK` in `card_le_A`.
- **χ² table.** My series gives p = 0.758, 0.996, 0.405, 0.584, 0.003, 0.634, 0.365, 0.248, 0.184 and 0.539, as printed.
- **The §5 note on 251 638 incidences** (l. 601–603).
  - `data/raw/pairs_1000000000000.txt` has 251 637 data lines. It contains (n, q) = (2, 3) and no q = 2.
  - Jain's procedure records every n with n! ≡ −1 (mod q) for each prime q ≤ X/2, so it also records (1, 2).
  - 251 637 + 1 = 251 638, as the note says.

### 10. OK: timings, thread counts and `prime_counts.c`

| Claim | Measured or logged |
|---|---|
| `model` at 10^14, "about 2 min" | 112 s; the log says 1:46 |
| `model_naive` at 2·10^9, "about 25 s" | 24.7 s (but see nit 3.5) |
| check 9, "unos segundos" / "medio minuto" | 4.5 s / 30.3 s |
| `prime_counts` (`-O2`), "about 11 s" | 10.1 s; its counts match `data/verification.log` and §5 |
| `sweep` with 14 threads: 24 s, 4.4 min, 44 min | the logs show threads=14 and 24.3 s, 263.5 s, 2 625.4 s |
| `verify_sweep` with 13 threads: 2 min, 21 min | `data/verification.log`: v3 at 10^12 in 122 s and at 10^13 in 1 232 s |

### 11. OK: `COMPROBACIONES.md`, `RESEARCH.md` and `body.md`, apart from the issues and nits

- **Check 9:** the commands and the expected output are as written (item 6).
- **`RESEARCH.md` l. 218–246**, apart from nit 3.8. These figures are right:
  - T(x) = 40.3 (2.2 %) and 89.8 (0.04 %);
  - 1.72, 0.98 and 0.45 %, and n ≤ 16;
  - "desviación 9·10⁻¹⁵";
  - "0,02 … 0,15" for the old approximation;
  - "23 puntos";
  - "1 min 46 s";
  - 0.32, 0.14, 0.06 and 0.02 %.
- **`body.md`:**
  - l. 1: "(re-derived and tested)";
  - l. 80: the pooled p-values and the subsample clause;
  - l. 84: all figures, including "within 0.32 % of Jain's own finite sum at 10^9, …, 10^12".

---

## Not verified

- **The placeholders [[V14]], [[B10]] and [[REVIEWS]],** as instructed. `verify_sweep` at 10^14 was still running, so completeness in (10^13, 10^14] still rests on `sweep.c` alone. The 10^14 timing in `code/README.md` is not logged yet (nit 3.4).
- **Jain's F(x) at 10^11 and 10^12.** My pair-by-pair evaluation would need a prime list up to 2·10^10, several GB. His values there also contain his Mertens approximation. So the offsets of 6.8 and 7.3 units are not split by convention.
- **E(x) beyond 10^10 by a second full enumeration.** Beyond 10^10 the check rests on four things:
  - the code review (item 4);
  - the independent computation of T = E⁰ − E (item 5);
  - the rounding bound for the Lucy tables;
  - the agreement of E⁰ with the previous version up to the known Mertens error.
- **Sources other than [Ja26].** These are unchanged since review 4, and I used no network. [Ja26] was read from the PDF's text layer; my reading of F(x) is confirmed by reproducing his Table 1 (issue 2).
- **Check 10 (`check_remark43.c`), the Lean build and `CheckAxioms.lean`.** I did not re-run them. None of these files changed in e861975 (`git diff --stat 86d2a21 e861975`). I read the Lean statements cited in nits 3.6–3.7 and in item 9.
- **`sweep`, `verify_sweep`, `brute`, `check_table` and `run_main.sh`.** I did not run them, as the brief excludes them. So `body.md` l. 111 ("about a minute" for A(10^8)) is unchecked.
- **The cause of the Ω ≥ 3 excess** (nit 3.2).

## Computations

All runs used one thread, each under about 2 minutes, while `verify_sweep` used 13 cores. The programs are in the session scratchpad, which is temporary and outside the repository.

| Program | What it does | Time |
|---|---|---|
| `bin/model` (my `-O3` build of `code/model.c`, same SHA-256 as `code/bin/model`) | rerun at 10^14, compared byte for byte with `data/model_1e14.txt`; `model 1e10 2e5`, which uses Lucy tables for x−1 and for n!+1, n = 10…13 (item 5) | 112 s; 0.1 s |
| `code/model_check.py` with `code/bin/model` and `code/bin/model_naive` | check 9, short and `--deep` (item 6) | 4.5 s; 30.3 s |
| `bin/model_naive` (my `-O3` build, same SHA-256 as `code/bin/model_naive`) | timing at 2·10^9 (nit 3.5) | 24.7 s |
| `mydirect.c` | independent direct sum, in integers, over every u < 10^10 coprime to 6; all 14 columns compared with `model.c` (T0 = 10^8 and 2·10^5) at 25 grid points (item 5) | 123 s |
| `tcheck.c` | T, T₂, T_sq and T_{≥3} by rough-number sums with Möbius inversion and double-double Lucy tables, at 37 grid points up to 10^14; `model.c`'s double table against double-double at N = 10^14 − 1 (item 5) | 1.9 s to 10^12; 63 s to 10^14 |
| `jainF.c`, `jainF2.c` | Jain's printed F(x) and our E₂ + E_sq pair by pair, with the step-by-step split of issue 2, at 10^4, …, 10^10 | under 1 s up to 10^9; 8.9 s at 10^10 |
| `gridstats.py` | my own list parser: A, pq, squares and Ω ≥ 3 against E and E⁰ on the grid (issue 1, item 7) | 2 s |
| inline Python | the E/E⁰ table with T/√E (issue 1); the Ω ≥ 3 excess by Ω and by range, with Poisson tails (nit 3.2); old against new E⁰ (follow-up 3.2) | seconds |
| inline Python | χ² tail with 7 degrees of freedom, Bonferroni and Šidák (nit 3.3, item 9) | instant |
| `bin/prime_counts` (`-O2`) | timing at 10^14 (item 10) | 10.1 s |
| `pdftext.swift` | the text layer of [Ja26], via PDFKit | seconds |
