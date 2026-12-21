# Referee report on `proof.md` (Erdős #1073), review 3

- **Reviewed file:** `proof.md` version 3, as committed in 6b8cf91: 570 lines, 35 828 bytes, SHA-256 `0f6495663dcd2f9a…`. Line numbers refer to this version.
  - HEAD moved twice during the review (53e175c, then 7070052), and the working tree has uncommitted edits. These are covered in the Addendum, not in the line numbers.
- **Scope**, as requested:
  - (A) follow-up of issues 1–9 of `notes/review_proof_2.md`;
  - (B) an adversarial check of what is new in v3:
    - Remark 4.3, Remarks 2.3.1–2.3.2, the renumbering and the identities of §2.2;
    - every table of §§3, 4.2, 4.3 and 5 against the data files;
    - §6 against `lean/`;
    - the claims of §0 and §5.
  - Review 2 verified Theorem 1 and its constants; here they get spot checks only.
  - The placeholders [[B9]], [[B10]], [[V13]], [[V14]], [[CT13]] and [[CT14]] are ignored.
- **Method:** I derived the results by hand first, then checked them with my own scripts (see "Computations"). The scripts are kept in the session scratchpad, outside the repository. All data files were opened read-only.
- **Limits:**
  - I changed no repository file apart from this report, and used only read-only git commands (`log`, `show`, `diff`, `status`).
  - Every run used one thread and took less than 2 minutes. I ran none of the binaries in `code/bin/`, and ran `lake env lean CheckAxioms.lean` once (at 53e175c).
  - I published nothing and logged in nowhere.

## Verdict

| Severity | Count | Items |
|---|---|---|
| FATAL | 0 | — |
| SERIOUS | 1 | 1 |
| MINOR | 3 | 2, 3, 4 |
| Nits | 9, in one list | 5 |
| OK | — | the nine issues of review 2, all fixed (table below); items 6–13 |

**No FATAL error.** None of the findings affects Theorem 1, the exact values of A(x), the lists or the formal statements.

**One SERIOUS problem: the model's Ω ≥ 3 sums.**
- `code/model.c` has wrong loop bounds in its squarefree Ω ≥ 3 sums. It drops most of that contribution: 63 % of the Ω = 3 term at 10^14.
- As a result, these numbers are wrong:
  - the E(x) and A/E columns of the §4.2 table;
  - "within 1.2 %" in §0 item 3;
  - the same claims repeated in `README.md` and `RESEARCH.md`.
- The corrected model still agrees with the data: to 0.5 % at the powers of ten and to 1.4 % on the {1, 2, 5}·10^k grid. The conclusion survives, but the numbers must be recomputed.

**Three MINOR problems:**
- §4.2 describes the model computation inaccurately ("exact prime sums") and places our E(x) next to Jain's F(x), which is a different quantity.
- e_2 is attributed to [BHT13, Conjecture 2]; it comes from Conjecture 3.
- The paper cites review 2 as evidence, twice, and overstates what review 2 checked.

**Review 2.** All nine issues are fixed. Two small leftovers are listed separately:
- the e_2 citation (issue 3 here) belongs to the fix of review 2's issue 1;
- one χ² cell differs from review 2's figure, for a reason now identified (nit 5.1).

---

## Issues

### 1. SERIOUS: `code/model.c` drops most squarefree terms with Ω(u) ≥ 3

**Locations:**
- `code/model.c`, l. 115–146: the squarefree s ≥ 3 block;
- `proof.md` §4.2, the E(x) and A/E columns of the table (l. 348–358), and §0 item 3 (l. 70–71);
- outside the paper: `README.md` l. 27, `RESEARCH.md` l. 139–140 (at HEAD), and the source file `data/raw/model_1e14.txt`.

**The error.** Every loop bound in this block is one level too strict.
- For u = p1·p2·p3 with p1 < p2 < p3, a third prime exists if and only if p2 < r2 = (x−1)/(p1·p2).
- The code instead breaks when p2² > r2, which is the condition for a *fourth* prime to exist.
- The s = 3 sum therefore loses every triple with ((x−1)/p1)^{1/3} < p2 < ((x−1)/p1)^{1/2}.

The same shift affects s = 4 and s = 5:

| Line | Code | Should be |
|---|---|---|
| 119 | `if (p2 * p2 > r2) break;` | `if (p2 >= r2) break;` |
| 132 | `if (p2 * p2 * p2 > r2) continue;` | `if (p2 * p2 >= r2) continue;` |
| 136 | `if (p3 * p3 > r3) break;` | `if (p3 >= r3) break;` |
| 138 | `if (p3 * p3 * p3 > r3) continue;` | `if (p3 * p3 >= r3) continue;` |
| 142 | `if (p4 * p4 > r4) break;` | `if (p4 >= r4) break;` |

The rest of the loop structure is right:
- the top-level bounds `p1 * p1 > xm` (s = 2) and `p1 * p1 * p1 > xm` (s = 3);
- E₂, the squares and the non-squarefree Ω = 3 terms.

**Evidence.**
- **A naive reference.** `brute_e3.py` sums W(u) over all triples 5 ≤ p < q < r with pqr < x, summing every n. Its squarefree Ω = 3 part is 3.171 at x = 10^5 and 7.435 at 10^6.
  - The original code gives 1.714 and 4.112.
  - The corrected code gives 3.171 and 7.435 exactly.
- **Ω = 4 at 10^6.** The original code gives 0.16 and the corrected code 0.39. The code's own formula a(p1)/(p2·p3·p4), summed naively, gives 0.386; the remaining gap to 0.427 is explained in issue 2.
- **The unaffected terms.** E₂ and the squares agree with naive sums: 53.075 and 2.403 at 10^5, 128.239 and 2.798 at 10^6.

**Corrected values.** These come from `model.c` with the five bounds above and nothing else changed. The full output is in the scratchpad file `model_fix_1e14.txt`.

| x | E(x) v3 | E(x) corrected | A(x) | A/E v3 | A/E corrected | E₃+E₄+E₅ corrected | observed Ω ≥ 3 |
|---|---|---|---|---|---|---|---|
| 10^4 | 23.8 | 24.3 | 28 | 1.177 | 1.151 | 2.0 | 0 |
| 10^6 | 137.6 | 141.2 | 131 | 0.952 | 0.928 | 10.1 | 18 |
| 10^8 | 753.1 | 766.1 | 719 | 0.955 | 0.939 | 32.8 | 30 |
| 10^9 | 1 819.1 | 1 842.6 | 1 837 | 1.010 | 0.997 | 55.2 | 44 |
| 10^10 | 4 511.7 | 4 553.6 | 4 562 | 1.011 | 1.002 | 91.1 | 72 |
| 10^11 | 11 468.3 | 11 542.2 | 11 602 | 1.012 | 1.005 | 149.0 | 126 |
| 10^12 | 29 781.2 | 29 911.9 | 29 985 | 1.007 | 1.002 | 243.8 | 220 |
| 10^13 | 78 748.7 | 78 980.9 | 78 773 | 1.000 | 0.997 | 401.3 | 396 |
| 10^14 | 211 422.1 | 211 837.3 | 211 588 | 1.001 | 0.999 | 667.5 | 689 |

- At 10^14 the corrected terms are E₃ = 630.98, E₄ = 32.97 and E₅ = 3.55. `data/raw/model_1e14.txt` has 231.08, 19.11 and 2.12.
- The E₂ column of the §4.2 table, and its ratio column, are unaffected.
- The observed Ω ≥ 3 counts come from `data/list_100000000000000.txt`: A(x) minus the pq products minus the squares.

**Why it matters.**
- **The §0 claim is a headline result of the heuristic part, and it is false as stated.**
  - With the corrected model, max |A/E − 1| is 1.39 % (at 2·10^10) over the 16 points of the {1, 2, 5}·10^k grid in [10^9, 10^14].
  - At the six powers of ten it is 0.52 % (at 10^11).
  - A slightly weaker claim holds. With the v3 numbers, the maximum on the grid was 1.23 %, at 5·10^9.
- **The bug also hid a real agreement.**
  - The v3 model predicts 252 members with Ω ≥ 3 at 10^14, against 689 observed: a factor of 2.7 that the text does not mention.
  - The corrected model predicts 667.5.

**Fix:**
- Correct the five bounds, rerun `model.c` and replace `data/raw/model_1e14.txt`.
- Rewrite the E(x) and A/E columns of §4.2 from the new output.
- In §0 item 3, write something like "within 1.4 % of A(x) on the grid {1, 2, 5}·10^k for 10^9 ≤ x ≤ 10^14, and within 0.6 % at the powers of ten", using whatever the new run gives.
- Make the same change in `README.md` l. 27 and `RESEARCH.md` l. 139–140.
- Optional:
  - Add an Ω ≥ 3 column to the §4.2 table, comparing the corrected model with the observed counts. It is now a good test of the model.
  - Keep a naive reference like `brute_e3.py` as a regression test for `model.c` at x = 10^5 and 10^6.

### 2. MINOR: §4.2 describes the model computation inaccurately and compares it with a different quantity

**Location:** l. 344–346.

**Problems:**
- **"By exact prime sums."** This is not accurate.
  - In `model.c`, S(t) = Σ_{p≤t} 1/p is exact only for t ≤ T0 = 10^8 (l. 22 and 66–67). Beyond that it is S(T0) + log log t − log log T0, while the arguments x/p reach 2·10^13.
  - The error is small: Mertens' remainder at 10^8 is about 4·10^{−6}, so the effect on E(x) is below one unit.
- **"Split by Ω(u)."** The split is incomplete in three ways:
  - The code stops at Ω = 5.
  - Non-squarefree u enter only for Ω ≤ 3.
  - For Ω = 4 and 5 it uses the generic weight a(p1)/(p2⋯ps). This omits the half-factorial families n = (p_i−1)/2 < p1, which it does include for Ω = 3. At 10^6, the squarefree Ω = 4 term is 0.386 in that form and 0.427 with the full weight W(u) (`brute_e4_split.py`).

  Together these amount to a few units at most at 10^14, where E₄ + E₅ = 36.5 in total. They should still be stated.
- **E(x) is not Jain's F(x).**
  - The F(x) of [Ja26, Table 1] models only Ω(u) = 2 and adds truncation conditions (n!+1 ≥ pq). Jain's F/A range "0.964 to 1.001" is therefore about a different quantity.
  - It comes right after "This is our independent implementation of [Ja26, §5]", so readers will compare it directly with our A/E.
  - Our E₂ + E_sq in fact reproduces Jain's *earlier, untruncated* evaluation ([Ja26], paragraph after Table 1: 1789.6, 4463.8, 11393 and 29666 at 10^9 … 10^12). Ours gives 1787.3, 4462.5, 11393.2 and 29668.1, within 0.13 %. That is the like-for-like check.

**Fix:**
- Describe the computation as "by prime sums (exact up to 10^8; beyond, Mertens' formula anchored at the exact value at 10^8, an effect below one unit), for Ω(u) ≤ 5", and state the Ω ≥ 4 simplification.
- Replace the F/A sentence with the like-for-like comparison, for example: "For Ω(u) = 2 without truncation, our values agree with Jain's earlier evaluation to 0.13 % (1787.3 against 1789.6 at 10^9, …). His F(x) in [Ja26, Table 1] adds truncation conditions and gives F/A between 0.964 and 1.001."

### 3. MINOR: e_2 is attributed to [BHT13, Conjecture 2]

**Location:** l. 399–400: "e_1 = (3/4)e^{−3/4} = 0.354275… and e_2 = (5/8)e^{−3/4} = 0.295229… are BHT's predicted proportions of primes with N⁺(p) = 0 and 1 ([BHT13, Conjecture 2])."

**Problem.** In the arXiv source (`IncompleteWilson-4.tex`):
- Conjecture 2 (label `Conmain`) gives only the N = 0 proportion, (3/4)e^{−3/4} ≈ 0.3542749.
- The N = 1 value 0.2952291 comes from Conjecture 3 (label `ConN`, the full law). It is printed in Table 1, in the column headed "Conjecture 3", next to the observed 0.2952796.

**Fix:** write "([BHT13, Conjectures 2 and 3]; their Table 1 has 0.3542711 and 0.2952796 observed for p < 10^8)".

**Suggested addition.** The data reproduce BHT's Table 2 exactly, which is a strong external check on the pair file. The table counts the primes p ≡ 3 (mod 4) below X, including p = 3, and those among them with ((p−1)/2)! ≡ +1:

| X | primes p ≡ 3 (mod 4) | with ((p−1)/2)! ≡ +1 |
|---|---|---|
| 10^4 | 619 | 310 |
| 10^5 | 4 808 | 2 418 |
| 10^6 | 39 322 | 19 704 |
| 10^7 | 332 398 | 166 270 |

In addition, 429 of the 1 229 primes below 10^4 have N⁺(p) = 0, the figure given in BHT's text. Lines 423–425 could add "agrees exactly with [BHT13, Table 2] up to 10^7".

### 4. MINOR: the paper cites review 2 as evidence

**Locations:**
- l. 386–387: "(Verified for all p < 2·10^5 in review 2.)"
- l. 439: "found independently in review 2 with its own code".

**Problems:**
- Review 2 itself asked that the paper not cite the referee report (its issue 8, on Lemma C1). A referee report is not a citable source, and the reader cannot check it.
- The first citation overstates what review 2 checked. Review 2 checked two things:
  - the even bijection, for 5 ≤ p ≤ 2·10^5 (review 2, l. 93);
  - the structural facts of Lemma 3 for n! ≡ −1 (`gstats.c`).

  It did not check the identity N⁺(p) = E + 2O⁺ + B⁺.
- The second citation is fine as history, but belongs in `RESEARCH.md`. Also, review 2 found χ² = 21.31 where the table has 21.28 (see nit 5.1).

**Fix:**
- Replace the first citation with the authors' own check, for example "(Checked numerically for all primes 5 ≤ p ≤ 5·10^5.)".
  - I checked both identities, and every case of the proof, on that range: 41 536 primes, 0 failures.
  - Add the check to `pairstats.py` or to a small script in `code/`.
- For the second, drop "found independently in review 2 with its own code" or write "reproduced by an independent implementation".

### 5. Nits

1. **The χ² values are computed with a truncated law.**
   - The table's χ² values differ from an exact computation in the second decimal: 21.28 vs 21.31, 7.66 vs 7.64, 10.07 vs 10.08, 6.00 vs 6.01, 5.64 vs 5.63, 5.23 vs 5.22 and 9.03 vs 9.07. The p-values do not change at the printed precision.
   - The cause: `model_dist(mod4, kmax=12)` in `pairstats.py` truncates the law at 12, so the ≥ 8 bin misses a mass of 1.1·10^{−6} (class 1) and 3.0·10^{−6} (class 3).
   - Fix: compute the last bin as 1 − Σ_{k≤7}.
2. **The maximum of g in class 3** (l. 421). The value g(p) = 12 is reached by four primes: 1 089 427, 5 975 051, 7 705 331 and 8 294 159. Write "12 (four primes, the first p = 1 089 427)".
3. **Definitions in Remark 4.3** (l. 385–386).
   - E(p) and O^∓(p) must be restricted to [2, p−3], and the even count to n ≠ m.
   - The pair {1, p−2} is a pair of +1 solutions, since 1! = (p−2)! = 1. It is excluded from N⁺ by BHT's definition, not because it "never counts".
   - Suggested text: "the pair {1, p−2} lies outside [2, p−3] (it holds two trivial +1 solutions and no witness); all counts below are over [2, p−3]".
4. **"(Remark 1)"** in Remark 2.3.2 (l. 293) means Remark 2.3.1. Write the full number.
5. **The cost figure in §5.** The text says "about 0.70 X at X = 10^13".
   - The exact value of Σ_q min(q−1, ⌊(X−1)/q⌋) at X = 10^13 is 7 129 867 533 280 = 0.7130 X; at 10^12 it is 0.7147 X (`lucy.c`). Write "about 0.71 X".
   - Review 2 also wrote 0.70.
6. **The verification history in §5** (l. 487–488 and 509–510).
   - "The final version agrees with version 1 in prime counts and pairs up to 10^12": `data/raw/verify_runs.log` shows version-1 prime counts only up to 10^10.
   - "The prime counts agree" does not say with what. The verifier's counts equal π((X−1)/2) − 1, which I computed independently with Lucy_Hedgehog's method: 26 355 866, 234 954 222, 2 119 654 577, 19 308 136 141 and 177 291 661 648 for X = 10^9, …, 10^13. Say that.
7. **§0 item 4** (l. 72) says "Lemmas 1 and 3 with their consequences". At v3, the even-pair consequence and Corollary 4 were not formalized. This is fixed at 7070052 (see the Addendum).
8. **A possible addition to §0 item 2 or §5.**
   - [Ja26] says that 39 terms in (10^10, 10^12] were found by one program only (those with a prime factor ≥ 3.55·10^8). It also says that completeness in that range "rests on the first program alone" (in its description of the second program and in its closing remarks).
   - The two independent stage-1 implementations here agree exactly at 10^12, which closes that gap. One sentence would say so.
9. **Stale names outside the paper.**
   - The docstring of `code/pairstats.py` says "(proof.md, Proposition 3)"; it is now Remark 3.
   - A diary entry in `RESEARCH.md` calls the Stewart bound "Lema 8"; it is now Lemma 6.

---

## Follow-up of review 2

| # | Review 2 issue | Status in v3 | v3 text relied on |
|---|---|---|---|
| 1 | SERIOUS: §4.3 law is BHT's | Fixed (e_2 citation: issue 3) | §0 l. 44–47 ("Beeren, Harvey and Trudgian [BHT13] studied the companion congruence…") and l. 65–69 ("the model of [BHT13] transfers to g(p)"); Lemma 3, l. 99–100 ("[BHT13, Lemma 1]"); §4.3 heading, l. 366 ("the model of [BHT13] transferred to g(p)"); l. 372–375; Remark 4.3, l. 376–387; l. 389–392 ("Following [BHT13]… [BHT13, Conjecture 1]"); l. 397–400; l. 423–425 (Table 2); l. 441–442 (Table 1); references, l. 552–553. `RESEARCH.md` is corrected, and so is the even/odd slip in `notes/literature.md` §4.1. |
| 2 | MINOR: Remark 2.3.2 | Fixed | l. 291–297: the proposed text, plus "hence Y_2 ≤ √x/(log x)^{O(1)}"; l. 52: "reaches the x/log x barrier of [Ja26, Remark 3.2]". |
| 3 | MINOR: average hypothesis | Fixed | l. 280–290: "If G(Y) ≤ C·Y^{1+θ}…", "A bound for almost all p would not suffice…, but an average bound would", "the best average bound we know is G(Y) ≪ Y^{5/3}/log Y, from Lemma 6"; §0, l. 55–57. |
| 4 | MINOR: attribution of [St76] | Fixed | l. 40–43 ("as quoted in [St04]"); l. 161–163 ("[St04] quotes [St76, Th. 7.5] as g(p) < (m+1)(m+2)/2 with m = (3p)^{1/3}, about 1.04 p^{2/3}"; 3^{2/3}/2 = 1.040 is right); l. 143 ("[cited; proved here with the constant 3]"); references, l. 563–566. |
| 5 | MINOR: report the fit as it is | Fixed (see nit 5.1) | l. 427–442 (χ² by class and range; "deviation of 2–3σ … its origin is not established"; BHT's Table 1); l. 401–402 ("the model predicts a positive answer to Problem D"); l. 444–447 (`pairstats.py` checks the even pairs). |
| 6 | MINOR: novelty above 10^12 | Fixed | l. 62–63: "New: the complete list in (10^12, 10^13], an independent confirmation of A(10^13), and everything in (10^13, 10^14]". At v3 that confirmation (V13) was still pending; it is done at 53e175c. |
| 7 | MINOR: odd witnesses in pairs | Fixed | l. 106–108: "the odd witnesses n ≠ (p−1)/2 come in pairs {n, p−1−n} … (For p ≡ 3 (mod 4) the middle index (p−1)/2 is odd and is its own partner.)" Review 2's proposed "n < p−1" is unnecessary, since p−1 is even. |
| 8 | MINOR: loose ends in §5 | Fixed (see nit 5.5) | l. 456–461: cost, the shortcut n₀(q), QMAX, 5.938·10^12. The header of `code/sweep.c` now cites "Lemma 1 and section 5" and calls the Wilson check a consistency check. `data/SHA256SUMS` exists (6 entries, all OK). l. 470–471 states the counterexample without citing the report. The N(y) table is in §3 (l. 316–320). |
| 9 | Nits | Fixed | Title and l. 220: "0.59255…" and "0.592551…"; the lemmas are renumbered 5, 6, Fact 7, 8 in order of appearance; l. 301–303: "(log 4 + o(1))"; l. 197–199: "[Te15, Ch. III.6]"; l. 251–253: 0.73 / 0.99 / 1.16; l. 171, 174 and 176: the identities. |

---

## Checked and found correct

### 6. OK: Remark 4.3 (l. 376–387)

**By hand.** Let p ≥ 5 and m = (p−1)/2.
- **Edge indices.** 0! = 1! = 1, (p−2)! ≡ 1 and (p−1)! ≡ −1.
  - So the only witness outside [2, p−3] is p−1: the "1" of the formula.
  - n = 0, 1 and p−2 are trivial +1 solutions, which N⁺ excludes by definition.
- **The reflection.** n ↦ p−1−n maps [2, p−3] to itself and preserves parity, because p−1 is even. Its only fixed point is m, which lies in [2, p−3] for p ≥ 5.
- **Even pairs.** For even n ≠ m, Lemma 3 gives n!·j! ≡ −1. So n is a witness exactly when j is a +1 solution, and n and j cannot both be witnesses. This gives the common count E(p).
- **Odd pairs.** For odd n ≠ m, n!·j! ≡ +1. Each pair is a (−1, −1) pair, a (+1, +1) pair, or neither. This gives O⁻ and O⁺.
- **Middle index.** (m!)² ≡ (−1)^{m+1}.
  - If p ≡ 1 (mod 4), m is even and (m!)² ≡ −1, so m solves neither congruence.
  - If p ≡ 3 (mod 4), m is odd and m! ≡ ±1, so B⁻ + B⁺ = 1.

Both identities follow. They fail for p = 3: the middle index 1 lies outside the empty range [2, 0], so B⁻ = B⁺ = 0 ≠ [3 ≡ 3 (mod 4)]. This is why the remark needs p ≥ 5, and it says so.

**By computation.** `rem43.c` covers all 41 536 primes 5 ≤ p ≤ 5·10^5, with 0 failures, and checks:
- the edge values;
- the even bijection;
- the odd pairing for both congruences;
- the middle index in both classes;
- both identities.

In addition, 429 of the 1 229 primes below 10^4 have N⁺(p) = 0, as in BHT's text.

**The model paragraph** (l. 389–404) is right on all three points:
- "≈ p/4 pairs of each parity";
- the parameters of Pois(1/4) and Pois(1/2);
- "g(p) − 1 and N⁺(p) have the same law under the model". This holds for the marginal law; the joint law is different, because E is shared.

### 7. OK: Remark 2.3.1 (l. 280–290)

- **Step 1.** Assume G(Y) ≤ C·Y^{1+θ} for Y ≥ Y₀. Then H_s(Y) ≤ C·2^{s−1}·Y^{s+θ}/(s−1)! for s ≤ Y. So Q_s = (s−1)!·x/(C·2^{s−1}L²) and Y_s = ⌊Q_s^{1/(s+θ)}⌋ give H_s(Y_s) ≤ x/L².
- **Step 2** carries over, with log 3 replaced by log C.
  - Since θ ≤ 1, L/(s+θ) ≥ L/(S+1).
  - min Y_s ≥ L^{4/3−o(1)} still holds.
  - So s ≤ Y_s and Y_s ≥ Y₀ hold for large x, as Step 1 requires.
- **Class (c)** gives Σ I_s(1/(s+θ)), with 1/(s+θ) < 1/s.
- **c(θ) → 0** by dominated convergence: I_s(1/(s+θ)) ≤ I_s(1/(s+1)), and the sum of the latter is c(1) < ∞.
- **Values.** I_2(1/(2+θ)) = log(1+θ). My own quadrature gives c(1/2) = 0.454626 and c(1) = 0.85616.

### 8. OK: Remark 2.3.2 (l. 291–297)

Assume g(p) = O(1).
- Then H_2(Y) ≤ Σ_{p<Y} g(p)(p−2) ≪ Y²/log Y. So the requirement H_2(Y_2) ≤ x/L² forces Y_2 ≤ √x/(log x)^{O(1)}.
- The semiprimes pq < x with √x/(log x)^A ≤ p < q number ≍ (x/log x)·Σ_{√x/(log x)^A ≤ p ≤ √x} 1/p ≍ A·x·log log x/(log x)².

The statement is right, and so is the attribution of the power-saving remark to [Ja26, Remark 3.2].

### 9. OK: renumbering and cross-references

Every reference to the following points to the right statement:
- Lemmas 1, 2, 3, 5, 6 and 8, Corollary 4, Fact 7 and Theorem 1;
- Steps 1–3, Remarks 2.3.1–2.3.4, Remark 3 and Remark 4.3.

The references where the role of the lemma matters are l. 54–56 (Lemma 5 with Lemma 6), and l. 140, 223, 231, 263–268, 290, 302, 308, 397 and 444. `code/constants.py` calls the Stewart bound "Lemma 6", which is correct. The only slip is nit 5.4.

### 10. OK: §2.2 identities and constants (spot checks)

- **Substitution.** β = t/(1−t) gives dβ/β = dt/(t(1−t)), and the limits α and 1/s become α/(1−α) and 1/(s−1).
- **Closed form of I_3.** It matches quadrature to 12 digits at α = 3/11, 0.3, 0.25 and 0.2.
- **α_s.** α_s/(1−α_s) = (3/(3s+2))/((3s−1)/(3s+2)) = 3/(3s−1) = α_{s−1}.
- **Constants.**
  - I_2, …, I_6 = 0.5108256238, 0.0762014467, 0.0053060380, 0.0002124772 and 0.0000055110, with sum 0.5925510966.
  - c_e = 2.4333261316 and (log 4)·c_e = 3.373306.
  - The Buchstab check at α = 1/3 and α = 1/4 holds.
  - min Y_s/s = 0.726, 0.992 and 1.157 at 10^50, 10^100 and 10^150.
- **Lemma 6, last step.** (3t/2 + 1)(t − 1) = (3t² − t − 2)/2, as needed.
- **The "Formal version" paragraph** added in 53e175c is also correct: J ≤ H(H+1)/2 + (H+1)² ≤ 3H² for H ≥ 2, and J ≤ N for N ≤ 27.

### 11. OK: the tables of §§3, 4.3 and 5, and the E₂ column of §4.2

- **§3** (l. 316–320). I recomputed these independently from the pair file and a sieve. All values match, ratios included:
  - N(y) = 33, 169, 1 085, 6 772, 12 125 and 26 299;
  - Σ_{q≤y} π(q−1)/q = 35.1, 179.5, 1 048.7, 6 824.5, 12 194.5 and 26 501.7.
- **§4.3.** Recomputed with `gdist.py`:
  - **What matches.** All of the following match:
    - every observed and model fraction;
    - the counts 332 180 and 332 397;
    - the means 2.0018 and 2.4957;
    - the model values in the ≥ 8 bin (0.001316, printed 0.00132; 0.003012, printed 0.00301);
    - the middle-index count, 166 128/332 397 = 0.49979;
    - the z-values −2.1 (g = 5) and +2.7 (g = 6).
  - **g(p) itself.** The values in the pair file agree with my direct computation for 42 629 primes, with 0 mismatches: all 5 ≤ p ≤ 5·10^5, plus a sample of 1 093 primes in (3.16·10^6, 10^7).
  - **Maxima.** In class 1 the maximum is 14, at 2 374 649. For class 3, see nit 5.2.
- **The lists.** `data/list_100000000000000.txt` has 211 588 rows, sorted, with one witness each. Every factorization multiplies out, every factor is prime, and every witness is below P⁻(u).
  - **Composition:** 210 892 products pq; 7 squares (5², 11², 13², 47², 71², 563², 613²); 648 with Ω = 3 (644 squarefree, 4 of the form p²q); 41 with Ω ≥ 4.
  - **The "observed pq" column of §4.2** (23, 106, 682, 1 786, 4 483, 11 469, 29 758, 78 370, 210 892) matches.
  - **Agreement with the other files:**
    - the counts file;
    - the 10^12 and 10^13 lists, which are prefixes of the 10^14 list;
    - Jain's `u_1e12.txt`: identical below 10^12, u and witnesses;
    - both OEIS b-files: 4 562 terms below 10^10, and 10 000 terms ending at 70 028 999 837;
    - the brute-force files (`data/raw/brute_*.txt`) at 10^6, 10^8, 2·10^8 and 10^9.
  - "No u < 10^14 has two witnesses" holds.
- **The E₂ column of §4.2** agrees with naive sums at 10^5 and 10^6, and issue 1 does not affect it.
- **The asymptotic value.** (16+2√2)·10^7/(log 10^14)² = 181 187, which is "about 181 200" and 14.4 % below 211 588.
- **§5.**
  - The pair counts (10 738, 30 529, 87 506, 251 637, 732 657 and 2 144 567) and the numbers of modular multiplications (5 938 220 097 679 at 10^13, 59 949 504 372 099 at 10^14) match the logs.
  - QMAX = (X−1)/15 at 10^13 also matches the logs.
  - The counterexample to Lemma C1 holds: ⌊t⌋ = 586 546 685 016 ≠ 586 546 685 015.
  - `data/SHA256SUMS`: all 6 entries OK.
  - The verifier's prime counts equal π((X−1)/2) − 1 (see nit 5.6).
  - Jain's F/A range, 0.964–1.001, is quoted correctly from his Table 1 (but see issue 2).

### 12. OK: §6 (Lean)

- **Axioms.** I ran `lake env lean CheckAxioms.lean` once, at 53e175c (28.7 s). It prints only `[propext, Classical.choice, Quot.sound]` for all 15 theorems, which include the 12 of v3.
- **Build state and gaps.** Every `.olean` is newer than its source. `sorry`, `admit` and `native_decide` appear only in comments.
- **Names and statements.** Every theorem named in the §6 table exists, with the stated content. Examples: `A_10000 : A 10000 = 28`; `A_ge_cert2e8 : (960:ℝ) ≤ A 200000000`; `memB_iff`, `A_eq_card`, `certOK_sound`, `card_le_A`.
- **Definitions.** `Defs.lean` is identical to upstream formal-conjectures (`1073.lean` and `Composite.lean`), with the same toolchain (v4.34.1) and the same Mathlib revision (d13f23b7, inputRev v4.34.1).
- **Mathlib.** As §6 says, Mathlib has Chebyshev's bounds (`theta_le_log4_mul_x`, `pi_le_log4_mul_div` and `pi_ge` in `Chebyshev.lean`) and neither the PNT nor Mertens' theorems.
- **Build times.** 381 s (`Table.lean`) and 46 s (`Count.lean`) match the lake logs.

### 13. OK: honesty of §0 and §5, apart from issues 1–4

- **Prior work.** The paragraph is accurate against the sources I could read: [Ja26] and [BHT13] directly; `notes/literature.md` for [HS02], [St04] and [GLS04].
- **§0 item 1.** The improvement factor ≍ √(log x/log log x), "reaches the x/log x barrier of [Ja26, Remark 3.2]" and the sentence on the average hypothesis are all right.
- **§0 item 2** says exactly what is new.
- **§0 item 3** credits BHT; its only problem is the number discussed in issue 1.
- **§5** distinguishes certification (membership) from completeness, and says which range each independent check confirms.

---

## Not verified

- **Sources I could not read:** Stewart's thesis [St76], the TAMS version of [GLS04] and the original [HS02]. For their content I relied on `notes/literature.md` and on review 2.
- **The pending checks.** B10, V14 and CT14 were still pending at v3. For B9, V13 and CT13 I compared only their results and logs (see the Addendum): rerunning them would need the binaries I was not allowed to use.
- **The pending OEIS edit.** For its content I relied on `notes/literature.md` §6.3.
- **Completeness of the list in (10^13, 10^14].** It rests on `sweep.c` alone until V14 is done.
- **The two theorems added in 7070052.** Their axioms are unchecked, because my one CheckAxioms run predates that commit.

## Computations

All runs used one thread and took less than 2 minutes each. The scripts are in the session scratchpad, which is temporary and outside the repository.

| Script | What it does | Time |
|---|---|---|
| `rem43.c` | Remark 4.3 for 5 ≤ p ≤ 5·10^5: edge indices, both bijections, middle index, both identities. It writes g(p) to `g_check.txt`, which is compared with the pair file. | < 2 min |
| `gdist.py` | The §4.3 table, χ² with the exact tail, BHT's Table 2 and N(y) of §3, all from `data/raw/pairs_100000000000000.txt`. | 3 s |
| `listcheck.py`, `omega3.py` | Structure and composition of the lists, the prefix property, and the comparisons with Jain and the OEIS. | < 2 min |
| `lucy.c` | π((X−1)/2) − 1 and Σ_q min(q−1, ⌊(X−1)/q⌋) for X = 10^9, …, 10^13. | < 2 min |
| `consts.py`, `e3.py` | I_s, c(θ), c_e, the Step 2 table and the closed form of I_3. | seconds |
| `brute_e3.py`, `brute_e4.py`, `brute_e4_split.py` | Naive model sums for Ω = 3 and Ω = 4 at 10^5 and 10^6. | seconds |
| `model_dbg.c`, `model_fix.c`, `model_fix_one.c` | `model.c` with an extra column for the squarefree Ω = 3 term (E3sf), and with the five bounds corrected. | 115 s (grid up to 5·10^13), 70 s (10^14) |
| `pdftext` (Swift, PDFKit) | Text of [Ja26]. | seconds |
| inline Python | S(10^8) = Σ_{p≤10^8} 1/p = 3.17497523; Mertens' remainder S − log log 10^8 − M = 4.03·10^{−6} (issue 2). | 1 s |

The BHT source is arXiv:1310.2691 (source tarball, SHA-256 `7571f7b8…`).

---

## Addendum: commits 53e175c and 7070052, and the working tree

HEAD moved twice during this review. I checked the changes but kept the line numbers of v3.

**53e175c**
- `Stewart.lean` states Lemma 6 as J³ ≤ 27N² for every residue and every interval [a, a+N) with a + N ≤ p. Its theorems are `card_shift_le`, `card_factorial_eq_cube_le` and `card_witnesses_cube_le`.
  - My CheckAxioms run was at this commit: only the three standard axioms.
  - The new "Formal version" paragraph under Lemma 6 is correct (item 10).
- The §5 table now has three entries:
  - **B9 = "identical".** This agrees with my own comparison of `data/raw/brute_1000000000.txt`.
  - **V13 = "identical", prime count 177 291 661 648.** This agrees with my Lucy computation and with `data/verification.log`.
  - **CT13 = "all 78 773".** This is consistent with the log line; I did not rerun it.
- `README.md` l. 27 repeats the "1.2 %" claim (issue 1).

**7070052**
- `Elementary.lean` formalizes Lemma 2 and Corollary 4:
  - Lemma 2 is `cardFactors_factorial_add_one_le`: `cardFactors (n ! + 1) ≤ n - 1` for 2 ≤ n, proved via `factorial_add_one_le_pow`.
  - Corollary 4 is `mul_dvd_factorial_add_one_iff`: for primes p < q, `p * q ∣ (p - 1)! + 1 ↔ (q : ℤ) ∣ ((q - p)! : ℤ) - (-1) ^ (q - p)`.
  - The statements match `proof.md`, the `.olean` is newer than the source, and there is no `sorry`.
  - I did not run CheckAxioms again, since the brief allowed one run. The axioms of these two theorems are therefore unchecked by me.
- §0 item 4 now reads "Lemmas 1–3 and Corollary 4", which resolves nit 5.7.
- "Not formalized" now reads "Lemma 5, Fact 7, Lemma 8 and Theorem 1", which is correct.

**Working tree** (uncommitted, not mine). It sets CT14 = "all 211 588" in §5 and adds the matching line to `data/verification.log`. I checked only that it is consistent with A(10^14) = 211 588.

None of these changes touches issues 1–4.

**dce1285 (not reviewed).** When this report was finished, HEAD had moved again, to dce1285 ("Lean: Lemma 5 … 20 theorems"), and there were further uncommitted edits (`README.md`, `lean/CheckAxioms.lean`, `lean/Erdos1073/Lemma5.lean`, `.gitignore`). I did not review them. They do not change `code/model.c` or `data/raw/model_1e14.txt`, and the numbers of issue 1 are still in place at HEAD: `proof.md` l. 71 and 370, and `README.md` l. 27. Issues 1 and 2 therefore still apply.
