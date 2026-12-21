# Referee report on `proof.md` (Erdős #1073), review 4

- **Reviewed file:** `proof.md` version 4, as committed in 86d2a21 (HEAD): 621 lines, 41 114 bytes, SHA-256 `15a8174fae91e770…`. Line numbers refer to this version.
  - The working tree has one uncommitted edit to `proof.md`, not mine: three lines at the end of the note under the §5 table, on Jain's 251 638 incidences. I checked it separately (item 12).
- **Scope**, as requested:
  - (A) follow-up of issues 1–4 and nits 5.1–5.9 of `notes/review_proof_3.md`;
  - (B) an adversarial check of everything changed since review 3 (`git diff 6b8cf91 HEAD`, which includes dce1285 and d6f0ed5):
    - `code/model.c` (rewritten) and `data/model_1e14.txt`;
    - §0 item 3 and §4.1–4.2, against the data and against [Ja26];
    - §4.3: Remark 4.3, `code/check_remark43.c`, the [BHT13] claims, the χ² table and `code/pairstats.py`;
    - §5: prime counts, cost, verifier history, Jain's 39 terms;
    - §6 and `Elementary.lean`, `Lemma5.lean`, `Stewart.lean`;
    - `README.md`, `code/README.md`, `COMPROBACIONES.md` (checks 9 and 10) and `submission/body.md` (not in git).
  - The placeholders [[V14]], [[B10]] and [[REVIEWS]] are ignored. Theorem 1 and its constants were verified in review 2 and spot-checked in review 3; I did not redo that.
- **Method:** I derived the results by hand first, then checked them with programs of my own, written from scratch (see "Computations"). I did not take the commit message, `RESEARCH.md` or code comments as evidence. All data files were opened read-only.
- **Limits:**
  - I changed no repository file apart from this report, and used only read-only git commands (`log`, `show`, `diff`, `status`, `check-ignore`).
  - Everything ran on one thread; no run took more than about 4 minutes. I ran no binary from `code/bin/`: `model.c`, `check_remark43.c` and `prime_counts.c` were compiled into the session scratchpad. I did not run `sweep`, `verify_sweep`, `brute` or `check_table`, and did not touch `data/raw/ver_pairs_100000000000000.txt` or `scratch/`. `lake env lean CheckAxioms.lean` was run once.
  - Network: only the arXiv source of [BHT13], read-only, into the scratchpad. Nothing was published and I logged in nowhere. 64 GB of disk were free at the end.

## Verdict

| Severity | Count | Items |
|---|---|---|
| FATAL | 0 | — |
| SERIOUS | 1 | 1 |
| MINOR | 1 | 2 |
| Nits | 10, in one list | 3 |
| OK | — | review 3's four issues and nine nits, all fixed (table below); items 4–15 |

**No FATAL error.** None of the findings affects Theorem 1, the exact values of A(x), the lists, §4.3, §5 or the formal statements.

**One SERIOUS problem: the model sum E(x) counts impossible events.**
- E(x) gives weight to indices n with n!+1 < u. Such an n can never be a witness of u. Jain's finite-x model F(x) removes these events ("truncation conditions"); `model.c` does not.
- The excess is 40.3 units at 10^9 (2.2 % of E(x)) and 89.8 at 10^14 (0.04 %). At 10^9, 18.8 of the 58.9 units predicted for Ω(u) ≥ 3 are impossible events.
- Without these events, max |A/E − 1| is 1.72 % (at 10^9), both on the {1, 2, 5}·10^k grid and at the powers of ten. The paper claims 1.48 % and 0.50 %. The observed/predicted ratio for Ω ≥ 3 becomes 0.93–1.10 with no trend, so "the ratio rises steadily" from 0.75 to 1.01 describes an artifact.
- The model still agrees with the data to within 2 %, and the gap shrinks with x (0.08 % at 10^14). The numbers and the reading of the Ω ≥ 3 counts must change.

**One MINOR problem:** E(x) implements the model of [Ja26, §5] only to leading order. Its second-order conventions differ from Jain's, so the "0.13 %" agreement with Jain's earlier evaluation compares two different models. Review 3 proposed that comparison as like-for-like; that was wrong.

**Review 3.** All four issues and all nine nits are fixed. Review 3's nit 5.6 rested on a misreading of the run log; the paper's new wording is right (see the table).

---

## Issues

### 1. SERIOUS: E(x) counts indices n with n!+1 < u, which cannot be witnesses

**Locations:**
- `code/model.c` l. 14 and 22–26: W(u) and E(x) carry no size condition; hence `data/model_1e14.txt`;
- `proof.md` §4.2: the definition of E(x) (l. 357–359), the A/E and E_{≥3} columns of the table (l. 372–382), and l. 384–387 (the 1.48 % and 0.50 % figures, and the Ω ≥ 3 sentence);
- `proof.md` §0 item 3 (l. 70–72);
- outside the paper: `README.md` l. 27–29 and `submission/body.md` §3 ("Jain's model for A(x) …").

**The problem.**
- W(u) = Σ_{n<P⁻(u)} Π_{p^e‖u} P_p(n)·p^{−(e−1)} sums over every n < P⁻(u). If n!+1 < u, then u ∤ n!+1, since u cannot divide a smaller positive integer. The model still gives such n positive weight. Examples:
  - n = 1 is a generic index for every prime ≥ 5, so it contributes exactly 1/u to every u, although 1!+1 = 2.
  - The Wilson index n = p−1 at small p. 4!+1 = 25, so no u = 5q has the witness 4, yet each 5q gets 1/q from it. Likewise 6!+1 = 721 for 7q with q > 103, and 10!+1 = 3 628 801 for 11q with q > 329 891.
  - For u < 10^14 only n ≤ 16 can have n!+1 < u (17! > 10^14), so the excess is a sum over n ≤ 16.
- Jain's finite-x model removes these events for Ω(u) = 2. His F(x) ([Ja26, §5], the formula before Table 1) contains R(p,q) = #{1 ≤ n < p : n!+1 ≥ pq} and the indicators 1_{(p−1)!+1 ≥ pq} and 1_{((p−1)/2)!+1 ≥ pq}. §4.2 mentions these conditions (l. 368) but neither applies them nor says what they change.

**Evidence.** I computed the excess T(x) = Σ_{u<x} Σ_{n<P⁻(u), n!+1<u} w_n(u), where w_n(u) is the model weight of n for u, in two independent ways:
- by enumeration: every u < 2·10^9 coprime to 6, factored by a segmented sieve, with the weight of every index (`indep_trunc.c`);
- by formula: for each n ≤ 16, Möbius inversion over the primes ≤ n, with the special weights at p = n+1 and p = 2n+1 and Σ 1/p for the prime part (`trunc_mass.c`).

The two agree to 4·10^{−5} at every grid point up to 2·10^9. The formula gives T(x) up to 10^14, split into T₂ (u = pq), T_sq and T_{≥3}:

| x | E(x) | T(x) | T/E | A(x) | A/E (paper) | A/(E−T) | obs. Ω ≥ 3 | E_{≥3} | T_{≥3} | ratio (paper) | ratio, truncated |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 10^9 | 1 846.2 | 40.3 | 2.18 % | 1 837 | 0.995 | 1.017 | 44 | 58.9 | 18.8 | 0.747 | 1.097 |
| 10^10 | 4 558.4 | 49.2 | 1.08 % | 4 562 | 1.001 | 1.012 | 72 | 95.9 | 24.4 | 0.751 | 1.006 |
| 10^11 | 11 548.4 | 58.6 | 0.51 % | 11 602 | 1.005 | 1.010 | 126 | 155.2 | 30.4 | 0.812 | 1.010 |
| 10^12 | 29 919.6 | 68.4 | 0.23 % | 29 985 | 1.002 | 1.004 | 220 | 251.5 | 36.9 | 0.875 | 1.025 |
| 10^13 | 78 990.4 | 78.7 | 0.10 % | 78 773 | 0.997 | 0.998 | 396 | 410.8 | 43.9 | 0.964 | 1.079 |
| 10^14 | 211 848.8 | 89.8 | 0.04 % | 211 588 | 0.999 | 0.999 | 689 | 679.1 | 51.6 | 1.015 | 1.098 |

On the full grid (16 points from 10^9 to 10^14):
- max |A/E − 1| is 1.48 % (at 2·10^10), as printed, and max |A/(E−T) − 1| is 1.72 % (at 10^9);
- at the powers of ten the printed maximum is 0.50 % (at 10^9). After truncation it is 1.72 % (at 10^9), and the gap falls steadily: 1.72, 1.17, 0.98, 0.45, 0.18 and 0.08 %;
- for u = pq, the printed ratio at 10^9 is 1.001, while pq/(E₂ − T₂) = 1.013 (T₂ = 21.2);
- for Ω ≥ 3, the truncated ratio lies between 0.93 (at 2·10^10) and 1.10 (at 10^14), with no trend.

**Why it matters.**
- §0 item 3, `README.md` and `body.md` present "within 0.5 % at the powers of ten" as the outcome of testing the model. At 10^9 that figure is a partial cancellation: impossible events inflate E by 2.2 %, and the data exceed the truncated model by 1.7 %.
- l. 386–387 reads a trend into the Ω ≥ 3 counts. At 10^9, 32 % of E_{≥3} is impossible mass; once it is removed, the trend disappears.
- Review 3 missed this. It accepted the untruncated E(x) and proposed the "0.6 % at the powers of ten" wording (its issue 1).

**Fix:**
- In `model.c`, drop the indices with n!+1 < u. For x ≤ 10^14 only n ≤ 16 are affected. For the largest prime q the condition is q ≥ (n!+1)/m, so it only shortens the prime sums of those n (and removes a few small u from the enumerated part). Alternatively, compute T(x) separately and print E − T as an extra column. Then rerun and regenerate `data/model_1e14.txt`.
- Make the truncated model the main comparison, or show both and label them. §0 item 3, `README.md` l. 28–29 and `body.md` §3 could then read: "within 1.8 % of A(x) on the grid {1, 2, 5}·10^k for 10^9 ≤ x ≤ 10^14, with the gap falling from 1.7 % at 10^9 to 0.1 % at 10^14" (use whatever the new run gives).
- Replace l. 386–387 with the truncated Ω ≥ 3 ratios (about 0.93–1.10, no trend), or drop the sentence.
- Say in §4.2 that the untruncated sum exceeds the truncated one by T(x): 40 at 10^9, 90 at 10^14.

### 2. MINOR: E(x) is a variant of Jain's model, not an implementation of it, and the 0.13 % comparison is not like-for-like

**Locations:**
- `proof.md` l. 364–367: "This is our independent implementation of [Ja26, §5]. For Ω(u) = 2 without truncation conditions, our values … agree to 0.13 % with Jain's earlier evaluation";
- `proof.md` l. 70–71: "we test [Ja26, Conj. 5.2]: the model's finite-x prediction";
- `code/model.c` l. 4–5: "The model is the one of B. Jain … this is an independent implementation";
- `README.md` l. 27–28: "Jain's model for A(x), computed exactly at finite x";
- `submission/body.md`: "his heuristic (reproduced and tested)"; "Jain's model for A(x) (his Conjecture 5.2), computed exactly at finite x … At 10^14 it predicts 211 849 members against 211 588, and 679 with three or more prime factors against 689".

**Problems.**
- The two models agree to leading order: the four families and the constant 16 + 2√2 are the same (I re-derived the 8 : 8 : 2 : (2√2−2) split). The second-order terms differ. As I read the printed formula for F(x) in [Ja26, §5] (the PDF's text layer garbles its layout), Jain's model:
  1. uses 1/((p−1)(q−1)) for a generic n, 1/(q−1) for the Wilson family, and 1/(2(q−1)) and 1/(2(p−1)) for the two half-factorial families; §4.1 uses 1/p and 1/q;
  2. counts every n < p in R(p,q), including n = p−1 and n = (p−1)/2, and adds the Wilson and half-factorial terms on top; §4.1 removes those indices from the generic count (a(p) = 2 − 3/p + …);
  3. makes no correction for q ≡ 1 (mod 4), where n = (q−1)/2 can never be a witness; §4.1 subtracts 1/q there (and for q = 2p−1);
  4. omits Ω(u) ≥ 3, which §4.2 adds with its own rule p^{−(e−1)};
  5. truncates (issue 1).
- **Effect on the 0.13 % comparison.** [Ja26] describes the earlier evaluation as F(x) "with no truncation conditions" (and a cruder approximation for q > 5·10^9, which does not matter at 10^9 and 10^10).
  - The printed formula without truncation gives 1 795.6 at 10^9 and 4 471.5 at 10^10 for p ≥ 5. With p = 2 and 3 included it gives 1 802.5 and 4 478.6.
  - Our E₂ + E_sq is 1 787.3 and 4 462.5. Jain's stated values are 1 789.6 and 4 463.8.
  - Jain's values are not reproducible from the printed formula. The closest variant I found, with p − 3 generic indices, gives 1 790.4 and 4 465.8. [Ja26] does not specify that evaluation further.
  - So the 0.13 % is the distance between two models that differ by 0.2–0.9 % at 10^9, depending on how Jain's formula is read. It checks neither of them.
- **The like-for-like comparison** has truncation on both sides. With the truncation of issue 1, our E₂ + E_sq is 1 765.8, 4 437.6, 11 365.0 and 29 636.6 at 10^9, …, 10^12. Jain's F(x) is 1 771.4, 4 443.8, 11 371.8 and 29 643.9. The differences are 5.6, 6.2, 6.8 and 7.3 units (0.32 %, 0.14 %, 0.06 % and 0.02 %). A nearly constant offset of a few units is what conventions 1–3 produce: each changes the weight of a pair by O(1/(pq)), and Σ_{5≤p<q, pq≤x} 1/((p−1)(q−1)) is 2.5 at 10^9 and 2.8 at 10^10.
- `body.md` attributes to Jain a prediction for Ω ≥ 3 that his model does not make, and calls his heuristic "reproduced".
- Review 3 (its issue 2) proposed this comparison as "the like-for-like check", with the wording now in the paper. That was my predecessor's error; I correct it here.

**Fix:**
- Call E(x) "our version of the model of [Ja26, §5]", and list conventions 1–5 in §4.1, one line each. Make the same change in the header of `model.c`, in `README.md` and in `body.md` ("re-derived and tested" instead of "reproduced and tested"; "our finite-x version of the model" instead of "Jain's model … computed exactly").
- After fixing issue 1, replace l. 365–367 with the truncated comparison, for example: "With the truncation conditions of [Ja26], our E₂ + E_sq is 0.02–0.3 % below his F(x) at 10^9, …, 10^12; the difference comes from conventions 1–3." If the untruncated comparison stays, say that the two models differ in their second-order terms and that Jain's earlier evaluation is not fully specified.

### 3. Nits

1. **"Computed exactly"** (§0 l. 71, `README.md` l. 28, `body.md` §3). Beyond 10^8, S(t) comes from Mertens' formula, as §4.2 itself says. Write "computed by exact enumeration, with prime sums exact up to 10^8".
2. **"An effect below one unit on E(x)"** (l. 361–362; `model.c` l. 25–26). This holds if 0 ≤ R(t) ≤ R(10^8) for 10^8 < t ≤ 2·10^13, where R(t) = S(t) − log log t − M.
   - My exact sieve gives R(t) between 4.1·10^{−7} and 4.0·10^{−6} on the grid up to 10^10. So `model.c`'s S(t) is too large there, by 1.2·10^{−6} to 3.6·10^{−6}.
   - The weight multiplying this error, Σ F·(a+H) over the prefixes whose t exceeds 10^8, is 21 639 at 10^13 and 176 789 at 10^14. With an error of at most R(10^8) = 4.03·10^{−6}, the effect is at most 0.09 and 0.71 units.
   - Positivity of R(t) beyond 10^10 is not shown here. The classical explicit bound |R(t)| < 1/(2 log² t) (Rosser–Schoenfeld) is of order 10^{−3} at these t and would not give one unit.
   - Fix: state the assumption, or cite a numerical verification of R(t) > 0 up to 2·10^13.
3. **"Rises steadily"** (l. 386–387). This is true at the powers of ten only. On the full grid the printed ratio falls three times: from 0.751 to 0.712 (at 2·10^10), from 0.870 to 0.838 (at 5·10^11) and from 0.964 to 0.949 (at 2·10^13). The point is moot once issue 1 is fixed.
4. **The regression test never reaches the Mertens branch.** `model_check.py` stops at x = 10^6, where t ≤ 10^6 < 10^8. My enumeration up to 2·10^9 covers that branch (item 4). Add one test point above 10^8, or say what the test covers.
5. **§6, l. 591: "prints the axioms of every theorem above".** `CheckAxioms.lean` prints 21 theorems. `factorial_add_one_le_pow`, `memB_iff` and the soundness theorem of `certOK`, all mentioned in the table, are covered only through the theorems that use them. Add the missing lines, or write "of the main theorems".
6. **Lemma 6, "Formal version", l. 172.** `card_witnesses_cube_le` counts n ∈ [0, p) (`Finset.range p`). For p = 2 that set is {0, 1}, while g(2) = 1. The inequality still holds, and `g_cube_le` (`Lemma5.lean`) states it for g exactly. Write "for odd p this is g(p)³ ≤ 27p²; `g_cube_le` states it for g".
7. **Remark 4.3, l. 416–417.** B^∓(p) is used but defined only implicitly. Add "B^∓(p) = [m! ≡ ∓1 (mod p)]".
8. **χ² reporting** (l. 475–478 and `body.md` §3).
   - 0.003 is the smallest of eight p-values from disjoint subsamples (four ranges, two classes). With Bonferroni's correction it becomes 0.027. Saying so supports "we read it as a fluctuation".
   - `body.md` reports only the pooled p-values, 0.18 and 0.54. Add the subsample deviation in one clause, as `proof.md` does.
9. **Thread count.** `body.md` §2 says "found in 44 minutes on 13 cores", and `code/README.md` l. 37 says "with 13 threads". The run log `data/raw/sweep_100000000000000.log` (not in git) shows threads=14 and 2 625.4 s, and `run_main.sh` defaults to 14. Write "14 threads".
10. **`prime_counts` timing.** The header of `code/prime_counts.c` (l. 13) says "about two minutes for 1e14", and `code/README.md` says "about 11 s". My `-O2` build took 10.9 s.

---

## Follow-up of review 3

| # | Review 3 issue | Status at HEAD | Text relied on |
|---|---|---|---|
| 1 | SERIOUS: `model.c` drops most Ω ≥ 3 terms | Fixed (but see issue 1 here) | `model.c` is rewritten as an exact depth-first enumeration (l. 22–26, 109–127), verified independently (item 4). `data/model_1e14.txt` is regenerated. §4.2 (l. 357–364), the table (l. 372–382) and l. 384–387 use the new numbers, as do §0 l. 70–72 and `README.md` l. 27–29. The old simplifications (Ω ≤ 5 only, generic weight for Ω = 4 and 5) are gone. |
| 2 | MINOR: §4.2 description; comparison with F(x) | Fixed as proposed (but see issue 2 here) | l. 360–362: "sums over the largest prime with Σ_{q≤t} 1/q, which is exact for t ≤ 10^8; beyond, it uses Mertens' formula anchored at the exact value at 10^8". l. 365–369: "For Ω(u) = 2 without truncation conditions, our values … agree to 0.13 % with Jain's earlier evaluation … His F(x) … adds truncation conditions (n!+1 ≥ pq), omits Ω(u) ≥ 3 and gives F/A between 0.964 and 1.001". |
| 3 | MINOR: e_2 attributed to [BHT13, Conj. 2] | Fixed | l. 433–434: "([BHT13, Conjectures 2 and 3]; their Table 1 has 0.3542711 and 0.2952796 observed for p < 10^8)". The suggested addition is there too: l. 459–462, "The data reproduce [BHT13, Table 2] exactly up to 10^7 …". |
| 4 | MINOR: review 2 cited as evidence | Fixed | l. 417–420: "(Checked numerically, every case of this proof and both identities, for all 41 536 primes 5 ≤ p ≤ 5·10^5 by `code/check_remark43.c` …)"; l. 476: "reproduced by an independent implementation". The reviews are named only as files, at l. 5–7. |
| 5.1 | χ² with a truncated law | Fixed | l. 469–473 give the exact-tail values (mine: 4.190, 0.955, 7.236, 5.628, 21.307, 5.215, 7.642, 9.070, 10.077, 6.010). `pairstats.py` now computes the last bin as 1 − Σ_{k≤7}. |
| 5.2 | maximum of g in class 3 | Fixed | l. 455: "12 (four primes, the first p = 1 089 427)". |
| 5.3 | definitions in Remark 4.3 | Fixed | l. 404–407: "Outside [2, p−3] the only witness is n = p−1 (Wilson): … the indices 0, 1 and p−2 are trivial solutions of n! ≡ +1, which N⁺ excludes, and hold no witness. All counts below are over [2, p−3]."; l. 408–409: "the even witnesses n ≠ m". Small leftover: nit 3.7. |
| 5.4 | "(Remark 1)" | Fixed | l. 306: "(Remark 2.3.1)"; likewise l. 57 and 144. |
| 5.5 | cost "0.70 X" | Fixed | l. 494–495: "about 0.71 X at X = 10^13 (exactly 7 129 867 533 280, by `code/prime_counts.c`)". |
| 5.6 | verifier history and prime counts | Fixed; review 3's premise was wrong | l. 523–530: "That number must be π((X−1)/2) − 1, which `code/prime_counts.c` computes independently by Lucy_Hedgehog's method: … the counts reported up to 10^13 are exactly these. … Version 1 and the final version both give pair lists identical to `sweep.c` at 10^12; version 1 did not report prime counts." This matches the logs (item 11). Review 3 wrote that `verify_runs.log` "shows version-1 prime counts only up to 10^10". That log carries no version labels, and the curated `data/verification.log` attributes its 10^9 and 10^10 lines to v3. Version 1 has a single run, at 10^12, without a prime count. |
| 5.7 | §0 item 4 | Fixed | l. 73–77: "Lemmas 1–3 and Corollary 4, the counting Lemma 5 and Lemma 6 (the two inputs of Step 1 of Theorem 1; Lemma 6 in the exact form J³ ≤ 27N²), …". |
| 5.8 | Jain's 39 terms | Fixed | l. 540–543: "In [Ja26] the second program covered (10^10, 10^12] only for prime factors below 3.55·10^8, so 39 terms of that range, and its completeness, rest on one program [Ja26, §4]. Here two independent implementations of stage 1 agree exactly at 10^12 (and beyond), which closes that gap." |
| 5.9 | stale names | Fixed | The `code/pairstats.py` docstring says "(proof.md, Remark 3)". `RESEARCH.md` l. 60 says "(Lema 8, hoy Lema 6; …)", and l. 132 explains the renumbering. |

---

## Checked and found correct

### 4. OK: `code/model.c` (rewritten) and `data/model_1e14.txt`

**By hand.**
- The decomposition in the header (l. 14–20) is right.
  - For i ≥ 2, P_{p_i}(n) differs from 1/p_i only at n = (p_i−1)/2, which is < p1 if and only if p_i ≤ 2p1−1. These indices are distinct for distinct p_i.
  - This gives W(u) = F·(a(p1) + Σ_{i≥2} c(p1, p_i)·p_i), with F = p1^{−(e1−1)}·Π_{i≥2} p_i^{−e_i}, a(p) = 2 − 3/p + [p ≡ 3 (4)]/2, and c(p1, q) = w(q)·([q ≡ 3 (4)]/2 − 1/q), where w = 1 for q = 2p1−1 and 1/p1 otherwise.
  - q = 2p1−1 is always ≡ 1 (mod 4), so c·q = −1 there. That is the "− [q = 2p−1]/q" of l. 343.
- **Enumeration.** `dfs` enumerates every prime factor except the largest, with multiplicity, in increasing order.
  - If the largest prime has exponent 1, it is summed by S(t) − S(plast), with t = ⌊(x−1)/m⌋ (l. 113). If its exponent is ≥ 2, it is enumerated (l. 116–125). Prime powers p1^{e1} are handled in `main`.
  - Each composite u < x coprime to 6 is reached exactly once. The break conditions are exact, since all products stay below 2^53.
- **The S(t) approximation.** S(t) is exact for t ≤ 10^8; beyond, it is S(10^8) + log log t − log log 10^8 (l. 77–78). The correction sums use exact prefix counts, since 2p1 − 1 < 2·10^7 (l. 92–96 and 133).

**By computation.**
- `model_check.py` (check 9), run with my own build of `model.c` (same SHA-256 as `code/bin/model`): `MODEL CHECK OK`, all six columns equal to 6 decimals at 10^5 and 10^6.
- `indep_model.c` is my independent check. It factors every u < 2·10^9 coprime to 6 with a segmented sieve and computes W(u) by listing the special indices. It uses no closed form a(p) or c(p1, q) and no prime sums.
  - It agrees with `model.c` to all printed digits at every grid point up to 10^6.
  - Up to 2·10^9 the difference is at most 3·10^{−6}; for example E₂(10^9) = 1 783.625407 against 1 783.625409. This range exercises the Mertens branch, since t reaches 4·10^8.
- Rerun at 10^14 (241 s): the output is byte for byte `data/model_1e14.txt`. That file is also identical to `data/raw/model_1e14_v5.txt`, and its entry in `data/SHA256SUMS` is OK.

### 5. OK: the §4.2 table and the numbers around it (apart from issues 1 and 2)

- `model_table.py` and my own parser (`listgrid.py`) reproduce every entry of the table, and max |A/E − 1| = 1.48 % at 2·10^10 and 0.50 % at 10^9 for the untruncated E(x).
- E₂ + E_sq = 1 787.33, 4 462.45, 11 393.20 and 29 668.12 at 10^9, …, 10^12, as printed.
- Jain's numbers are quoted correctly: F/A from 0.964 to 1.001 (his Table 1), and 1789.6, 4463.8, 11393 and 29666 (the paragraph after Table 1).
- (16+2√2)·10^7/(log 10^14)² = 181 187: "about 181 200", 14 % below A(10^14).
- The composition at 10^14 is right: 210 892 products pq, 7 squares, 648 with Ω = 3, 41 with Ω ≥ 4, and no u with two witnesses (211 588 rows, sorted).

### 6. OK: §4.1

- W(p, q) (l. 343) and a(p) follow from P_p(n) as stated. For q ≤ 2p−3 the index n = (q−1)/2 is generic for p, so it carries 1/p. For q = 2p−1 it is the Wilson index, and q ≡ 1 (mod 4) leaves −1/q.
- The asymptotic split 8 : 8 : 2 : (2√2−2) and the constant 16 + 2√2 = 18.828… are right (re-derived with Jain's Lemma 5.1).

### 7. OK: Remark 4.3 (l. 404–420) and `code/check_remark43.c`

- **By hand:**
  - the edge indices: 0! = 1! = 1, (p−2)! ≡ 1, (p−1)! ≡ −1;
  - the reflection n ↦ p−1−n: it preserves [2, p−3] and parity, and its only fixed point is m;
  - the even bijection (n!·j! ≡ −1 for even n);
  - the odd pairs (n!·j! ≡ +1);
  - the middle index ((m!)² ≡ (−1)^{m+1});
  - both identities.
- **The program.** It computes n! mod p directly and checks each of these cases and both identities. It also reproduces BHT's 429 of 1 229 (counting p = 2 and 3 with N⁺ = 0, as BHT's count over all primes below 10^4 requires) and their Table 2 up to 10^5. Given the pair file, it also compares g(p).
- **Check 10:** `REMARK 4.3 CHECK OK`, 41 536 primes, 0 failures, 65 s. With `data/raw/pairs_100000000000000.txt`: 41 536 values of g(p) compared, 0 mismatches.
- **The model paragraph** (l. 422–438) is right:
  - about p/4 pairs of each parity;
  - Pois(1/4) and Pois(1/2);
  - the mixture (3/4)·Q(N) + (1/4)·Q(N−1), which is BHT's Conjecture 3;
  - e_1 = (3/4)e^{−3/4} = 0.3542749 and e_2 = (5/8)e^{−3/4} = 0.2952291;
  - the means 2 and 5/2, and G(Y) ~ (9/4)π(Y).

### 8. OK: the [BHT13] claims

Checked against the arXiv source of 1310.2691 (tarball SHA-256 `7571f7b8…`, the same as in review 3):
- Conjecture 1 (label `con1`) is about the middle index; Conjecture 2 (`Conmain`) gives (3/4)e^{−3/4}; Conjecture 3 (`ConN`) gives the full law.
- Table 1 (p < 10^8): 0.3542711 observed against 0.3542749 predicted, and 0.2952796 against 0.2952291.
- Table 2: 619/310, 4 808/2 418, 39 322/19 704 and 332 398/166 270, and 0.5000344769 at 10^10. Its event is ((p−1)/2)! ≡ +1, the complement of the middle witness, as l. 458 says.
- "429 of the 1229 primes less than 10^4", and Lemma 1.

### 9. OK: the §4.3 tables, the χ² table and §3

`pairstats.py` reproduces every number, and so does my independent `gdist.py`:
- **χ² and p-values:**
  - class 1: 4.190 (0.758), 7.236 (0.405), 21.307 (0.0033), 7.642 (0.365), 10.077 (0.184);
  - class 3: 0.955 (0.9955), 5.628 (0.584), 5.215 (0.634), 9.070 (0.248), 6.010 (0.539);
  - z = −2.12 at g = 5 and +2.75 at g = 6.
- **The rest of the table:**
  - the means, 2.0018 and 2.4957;
  - the maxima: 14 at 2 374 649, and 12 at 1 089 427, 5 975 051, 7 705 331 and 8 294 159;
  - the middle index: 166 128 of 332 397;
  - [BHT13, Table 2], exactly up to 10^7;
  - 0 structural violations among the 664 578 odd primes.
- **N(y) (§3):** 33, 169, 1 085, 6 772, 12 125 and 26 299, against 35.1, 179.5, 1 048.7, 6 824.5, 12 194.5 and 26 501.7.
- My run of the new `pairstats.py` differs from the old output `data/raw/pairstats_1e14.txt` only in the old truncated-law values and in labels.

### 10. OK: §5 prime counts and cost

- **`prime_counts.c`.** I read the code: Lucy_Hedgehog's method for π((X−1)/2) − 1, and the cost as Σ_{q≤r}(q−1) + Σ_k (π(M/k) − π(r)). My `-O2` build ran in 10.9 s and reproduces `data/raw/prime_counts_1e14.txt`:
  - prime counts 26 355 866, 234 954 222, 2 119 654 577, 19 308 136 141, 177 291 661 648 and 1 638 923 764 566;
  - costs 721 578 596, 7 188 912 635, 71 661 265 278, 714 654 895 564, 7 129 867 533 280 (0.7130 X) and 71 154 566 384 525 (0.7115 X).
- **`pcount.c`**, written independently (a direct sieve for X ≤ 10^11, and my own Lucy-type recursion up to 10^14), gives the same values.
- The verifier's counts in the logs, up to 10^13, equal these.
- "(log 2 + o(1)) X" is the right asymptotic. The slow approach (0.715, 0.713, 0.712 at 10^12, 10^13, 10^14) is the expected correction of order 1/log X.

### 11. OK: the verifier history and the brute-force entries

- The paper's account (l. 526–530) matches `data/verification.log` and the raw `data/raw/verify_runs.log`:
  - v1: one run, at 10^12, IDENTICAL, 715 s, no prime count;
  - v2: IDENTICAL at 10^11, then DIFFERENT at 10^12 (251 641 pairs, 4 duplicated);
  - v2-fixed: 10^11 and 10^12, with prime counts;
  - v3: 10^9, …, 10^13, with prime counts.

  The raw log has no version labels, but its order, pair counts, hashes and times match the curated log line by line.
- **My own brute force** (`mybrute.c`) uses one thread, a segmented least-prime-factor sieve, every composite u < X and every n < P⁻(u), and no code from the repository.
  - It gives A = 131, 719 and 960 at 10^6, 10^8 and 2·10^8.
  - Hashed by the same pipeline as `run_brute.sh`, its output gives 97143cd4f5bb48bb, 1336ea9e91158ffb and 766cc69ce5da4320. These equal the hashes of the list restricted to u < X, and the values in `data/verification.log`.
  - At 10^9 I checked only the list side (2e410711fde08ead).
- The `check_table` lines match `data/raw/queue.log`.

### 12. OK: Jain's 39 terms, Jain's list, and the uncommitted §5 sentence

- l. 540–543 match [Ja26, §4]. The second program "reproduces exactly the 251,523 incidences … and its product step reproduces exactly the 29,946 terms all of whose prime factors are below 3.55·10^8", and 29 985 − 29 946 = 39. They also match Jain's closing remark on completeness.
- Jain's `u_1e12.txt` (29 985 rows) equals our list below 10^12 in u and witness: same SHA-256 prefix, 2c8ccdcf7fc248f0.
- **Working tree, §5:** "[Ja26] reports 251 638 incidences at 10^12; his procedure also records q = 2 with n = 1 …". This is right.
  - Jain's step (1) runs n = 1, …, L_q with L_2 = 1, and 1! ≡ −1 (mod 2).
  - Our 10^12 pair file has 251 637 pairs, including (2, 3) but not (1, 2).

### 13. OK: §6, §0 item 4 and the Lean files

- **CheckAxioms**, run once with `LEAN_NUM_THREADS=1` (98 s): 21 theorems, each depending only on `[propext, Classical.choice, Quot.sound]`.
- **Build state.** Every `.olean` is newer than its source. `sorry`, `admit` and `native_decide` occur only in comments.
- **`Elementary.lean`** matches Lemma 2 and Corollary 4:
  - `cardFactors_factorial_add_one_le (hn : 2 ≤ n) : cardFactors (n ! + 1) ≤ n - 1`;
  - `mul_dvd_factorial_add_one_iff`: p·q ∣ (p−1)!+1 ↔ (q : ℤ) ∣ (q−p)! − (−1)^{q−p}, for primes p < q.
- **`Lemma5.lean`** matches Lemma 5:
  - `g p` is `((Finset.Ico 1 p).filter (fun n => p ∣ n ! + 1)).card`, exactly the g of §0;
  - `H_finite_and_ncard_le` shows, for every Y, that the set of composite u with a witness, Ω(u) = s ≥ 2 and minFac u < Y is finite, with ncard ≤ Σ_{p<Y, p prime} g(p)·C(p+s−4, s−1);
  - `card_le_sum_g_choose` gives the same bound for finite subsets, and `g_cube_le` gives g(p)³ ≤ 27p².
- **`Stewart.lean`** proves `card_factorial_eq_cube_le` for every c ∈ ZMod p (c = 0 included) and every [a, a+N) with a + N ≤ p. This is more general than Lemma 6. For `card_witnesses_cube_le`, see nit 3.6.
  - The proof follows l. 173–177. In Lean, N > 27 forces H ≥ 3; the paper's "for H ≥ 2" is also true (at H = 2, 3 + 9 = 12 = 3·2²).
- **l. 597–601.** Step 3(a) uses only Lemma 1 and τ(m) ≤ m. So "the inputs of Theorem 1 that are specific to factorials, Lemmas 1, 2, 5 and 6, are all formal" is right.
- **Theorem count.** The commit message of dce1285 says 20 theorems. d6f0ed5 added `H_finite_and_ncard_le`, which makes 21: the number in `README.md`, in check 5 of `COMPROBACIONES.md` and in `body.md`.

### 14. OK: `COMPROBACIONES.md` checks 9 and 10

Both pass as written (items 4 and 7). I compiled into the scratchpad instead of `code/bin/`, so as not to modify the repository. My `model` binary has the same SHA-256 as `code/bin/model`. I ran `model_check.py` from a scratch directory whose `code/bin/model` points to that binary.

### 15. OK: `README.md`, `code/README.md` and `submission/body.md`, apart from issues 1–2 and the nits

- The values of A(x), the composition at 10^14, the 2 144 567 pairs, "identical to Jain's list below 10^12", "21 theorems" and the axioms.
- Jain's results as `body.md` states them: A(x) ≪ x/√(log x·log log x); A(x) ≥ π(log x/log log x) − 2 (his Proposition 2.3); the list of 29 985 terms; the constant 16 + 2√2; and "cannot go below x/log x".
- The improvement factor ≍ √(log x/log log x), the proof idea (Steps 1–3), the N(y) ratio "0.99 at y = 5·10^6" (26 299/26 501.7 = 0.992) and 49.98 % for the middle index.
- `code/README.md` describes `model.c` accurately ("prime sums exact up to 10^8, Mertens beyond").
- `data/SHA256SUMS`: all 7 entries OK.

---

## Not verified

- **Sources I could not read:** [HS02], [St76], the TAMS version of [GLS04], [Mo61], the erdosproblemaday.com report and the pending OEIS edit. For these I relied on `notes/literature.md` and on the earlier reviews.
- **The exact form of Jain's F(x).** I read it from the PDF's text layer, which garbles the layout of displayed formulas. Issue 2 states my reading; its conclusion does not depend on the details.
- **The pending runs** V14 and B10, and the [[REVIEWS]] text. Completeness of the list in (10^13, 10^14] rests on `sweep.c` alone until V14 is done.
- **R(t) > 0 for 10^10 < t ≤ 2·10^13** (nit 3.2). My sieve stops at 10^10.
- **The Lean build** ("about 10 minutes on one core") and `code/check_lean_defs.sh`, which needs network. I relied on the existing `.olean` files and one CheckAxioms run.
- **`check_table`, `sweep` and `run_main.sh`.** I compared only their logs and outputs, since the brief excludes running them. The `body.md` claim that `run_main.sh 100000000 4` takes about a minute is unchecked; my own brute force does confirm A(10^8) = 719.

## Computations

All runs used one thread; the longest took about 4 minutes. The programs are in the session scratchpad, which is temporary and outside the repository.

| Program | What it does | Time |
|---|---|---|
| `bin/model` (from `code/model.c`, `-O3`) | check 9 (`model_check.py`); rerun at 10^14, compared byte for byte with `data/model_1e14.txt` | 4.3 s; 241 s |
| `indep_model.c` | independent model sum over every u < 2·10^9 coprime to 6, compared with `model.c` on the grid (item 4) | 32 s |
| `indep_trunc.c` | the same, with the impossible part per class (issue 1) | 49 s |
| `trunc_mass.c` | T(x), T₂, T_sq and T_{≥3} by formula, on the grid up to 10^14 (issue 1) | 1 s |
| `truncgrid.py` | the table of issue 1, from `data/model_1e14.txt`, the 10^14 list and the output of `trunc_mass` | 2 s |
| `jain_untrunc.c` | Jain's F(x) without truncation, in several variants, at 10^6, …, 10^10 (issue 2) | 10 s |
| `mertens.c` | exact S(t) and R(t) on the grid 10^8, …, 10^10, and the error of `model.c`'s S(t) (nit 3.2) | 12 s |
| `model_mw.c` | `model.c` plus the weight of the prefixes that use Mertens' formula, at 10^13 and 10^14 (nit 3.2); at 10^14 its other columns are again identical to `data/model_1e14.txt` | 44 s; 230 s |
| `listgrid.py` | my own list parser: A, pq, squares and Ω ≥ 3 on the grid | seconds |
| `gdist.py` | the §4.3 tables, χ² with the exact tail, the middle index, BHT's Table 2, structural checks and N(y) | seconds |
| `bin/check_remark43` (`-O2`) | check 10, and the comparison with the pair file | 65 s each |
| `bin/prime_counts` (`-O2`) | prime counts and cost up to 10^14 | 10.9 s |
| `pcount.c` | independent prime counts and cost: direct sieve up to 10^11, my own Lucy-type recursion up to 10^14 | 66 s |
| `mybrute.c` | brute force from the definition at 10^6, 10^8 and 2·10^8, hashed like `run_brute.sh` | 0.5 s, 35 s, 94 s |
| `pdftext.swift` | the text of [Ja26], via PDFKit | seconds |
| `lake env lean CheckAxioms.lean` | once, with `LEAN_NUM_THREADS=1` | 98 s |
