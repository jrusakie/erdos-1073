# Referee report on `proof.md` (Erdős #1073), review 2

- **Reviewed file:** `proof.md` (version 2): 397 lines, 23 147 bytes, SHA-256 `93343ccd…77be83b9`, mtime 2026-12-21 02:10 CET. Line numbers below refer to this version.
- **Scope**, in the order requested:
  - (A) §2;
  - (B) follow-up of the 12 issues of `notes/review_proof_1.md`;
  - (C) §§1, 3 and 4;
  - (D) novelty and honesty of §0.

  Placeholders `[[…]]` are ignored.
- **Method:** I re-derived every step by hand, then checked it with my own scripts. The scripts are kept outside the repository, in the session scratchpad (temporary):

  | Script | What it does |
  |---|---|
  | `consts_ref2.py` | Own quadrature for I_s, c(θ) and c_e(θ) (issue 14). |
  | `gstats.c` | Exact g(p) for every prime p ≤ 2·10^5, with the structural facts of Lemma 3 and Lemma 8 checked. |
  | `gsample.c`, `gdist_check.py` | Spot-check of the authors' g(p) above 10^6, and goodness of fit by range. They read `data/raw/pairs_10000000000000.txt` read-only. |
  | `pdftext.swift` | Extracts the text of three papers: [Ja26] (repository copy), Beeren–Harvey–Trudgian (arXiv:1310.2691v1) and [GLS04] (arXiv:math/0403422). |

  - The last two PDFs were downloaded to the scratchpad. Their SHA-256 match those in `notes/literature.md`, Appendix B.
  - I ran `code/constants.py` only after my own computation, to compare.
- **Limits:**
  - I changed no repository file apart from this report.
  - I ran no git command, published nothing and logged in nowhere.
  - Every run was single-threaded and took at most 25 s.

## Verdict

**No FATAL error.** Theorem 1 is correct:

- A(x) ≤ (c + o(1)) x/log x, with c = Σ_{s≥2} I_s(3/(3s+2)) = 0.592551…;
- the elementary constant is c_e = 2.433326….

**What I checked:**
- Lemma 5, Lemma 8, Fact 7 (upper-bound form), Lemma 6, every step of the proof of Theorem 1, and Remark 2.3.1;
- every constant, recomputed independently. All published digits are right.

**One SERIOUS problem.** The "new" limiting law for g(p) in §4.3 (and §0, item 3) is already, as a heuristic, in Beeren–Harvey–Trudgian 2013 [BHT13]:

- the same pairing lemma, the same Poisson parameters and the same Bernoulli(1/2) middle term;
- the same full distribution (their Conjecture 3) and the same numbers, 0.3542749 and 0.2952291;
- all of it for the companion congruence n! ≡ +1 (mod p), with data up to 10^8.

The repository's own `notes/literature.md` (§4.1) records BHT's Conjecture 2 with the constant (3/4)e^{−3/4}, but `proof.md` does not cite the paper.

**Eight MINOR issues (2–9; issue 9 collects nits)**, mostly local:
- Remark 2.3.2 contradicts Remark 2.3.1 and misquotes Jain;
- Remark 2.3.1 can be strengthened to an average hypothesis;
- [St76] is wrongly attributed;
- the fit of §4.3 is reported too favourably;
- §0 overstates the novelty of the counts above 10^12;
- the wording of Lemma 3 needs a fix;
- §5 and `code/` have loose ends.

**Review 1:**
- 9 issues fixed: 1, 2, 4, 5, 6, 7, 8, 9 and 12 (issue 5 still lacks a bibliographic reference);
- 2 partly fixed: 3 and 10;
- 1 moot: 11.

---

## Issues

### 1. SERIOUS: the limiting law of §4.3 is the Beeren–Harvey–Trudgian model

**Locations:** §0 item 3 (l. 54–57); §4.3 heading "new as far as we know" (l. 307) and l. 313–325; the reference list (entry missing).

**The source.** J. Beeren, D. Harvey and T. Trudgian, *An incomplete variant of Wilson's congruence*, arXiv:1310.2691v1, 10 Oct 2013.

**What it studies.** They count the nontrivial solutions 2 ≤ r ≤ p−3 of

  (p−1)(p−2)⋯(p−r) ≡ −1 (mod p).

Since (p−1)⋯(p−r) = (p−1)!/(p−1−r)! ≡ −1/(p−1−r)!, these are exactly the n = p−1−r ∈ [2, p−3] with **n! ≡ +1 (mod p)**: the companion count of g(p).

**What it contains:**

- **Lemma 1:** T_r·T_{p−r−1} ≡ (−1)^{r+1}. This is the reflection of Lemma 3 here, with the same consequences: odd r come in pairs (both solutions or neither), and an even pair holds at most one solution, with probability 2/p.
- **The model:** "p/4 + O(1)" independent events of probability 1/p (odd pairs) and as many of probability 2/p (even pairs). These are the Pois(1/4) and Pois(1/2) of §4.3.
- **Lemma 2 and Conjecture 1:** for p ≡ 3 (mod 4), ((p−1)/2)! ≡ +1 for half of the primes. Their data give 0.5000345 for p < 10^10. This is the Bernoulli(1/2) term B.
- **Conjecture 2:** the proportion of primes with no nontrivial solution is (3/4)e^{−3/4} ≈ 0.3542749.
- **Conjecture 3:** the full law,

  P(N) = (3/4)·e^{−3/4}·2^{−N}·Σ_k 1/(k!(N−2k)!) + (1/4)·e^{−3/4}·2^{−(N−1)}·Σ_k 1/(k!(N−1−2k)!).

  This is the law of B + 2·Pois(1/4) + Pois(1/2), mixed over the two classes mod 4.
- **Table 1:** all 5 761 455 primes below 10^8. For example, the observed share is 0.3542711 against 0.3542749 predicted for N = 0, and 0.2952796 against 0.2952291 for N = 1.
- **Credit:** the acknowledgement credits R. Heath-Brown with part of the argument.

**Consequences.**

- *Same predictions.* Under the model, g(p) − 1 has exactly BHT's law. The values e_1 = (3/4)e^{−3/4} and e_2 = (5/8)e^{−3/4} of §4.3 are BHT's predictions for N = 0 and N = 1, digit for digit.
- *Deterministic link.* By Lemma 3, n ↦ p−1−n maps the even witnesses n ≠ p−1 bijectively onto the even nontrivial solutions of n! ≡ +1, because n and p−1−n have the same parity. The two counts therefore differ only through the odd pairs and the middle index. I checked this bijection for every prime 5 ≤ p ≤ 2·10^5: no failures.
- *The authors had the source.* `notes/literature.md` §4.1 quotes BHT's Conjecture 2 with its constant (3/4)e^{−3/4} ≈ 0.3542749.
  - That note also states that even solutions of n! ≡ −1 correspond to *odd* solutions of m! ≡ +1. This is wrong: they correspond to even ones.
  - This error may be why the link was missed.

**What remains new.** The literature notes and two web searches found nothing on g(p) itself. As far as I can tell, the new parts are:

- the law stated for g(p), i.e. for Hardy–Subbarao's Problems C and D;
- the explicit split by residue class mod 4, which is implicit in BHT;
- the check against exact g(p) for all primes up to 3.16·10^6.

Jain [Ja26] gives only the two means (1.002 and 1.497), as the authors say.

**Fix:**
- Cite [BHT13] in §0 and §4.3. Cite it also for B ~ Bernoulli(1/2): their Conjecture 1 and Table 2 (p < 10^10).
- Replace "new as far as we know" by "the model of [BHT13, Conj. 1–3], transferred to g(p) through Lemma 3".
- Rewrite §0 item 3 to match, presenting e_1 and e_2 as BHT's numbers.
- Add the even-pair bijection as a remark. It explains why the same law appears.
- Correct `RESEARCH.md` ("Nuevo (no está en Jain)") and the even/odd slip in `notes/literature.md` §4.1.

### 2. MINOR: Remark 2.3.2 contradicts Remark 2.3.1 and misquotes Jain

**Location:** l. 259–262; also "reaches the x/log x barrier" (l. 44).

**The sentence:** "Going below x/log x requires information on the simultaneous condition n! ≡ −1 modulo p and modulo q, as noted in [Ja26, Remark 3.2]."

**Why it is wrong:**
- **It contradicts Remark 2.3.1.** Three lines earlier, Remark 2.3.1 proves that single-prime information gives A(x) = o(x/log x): g(p) ≤ p^{o(1)} is enough, and so is an average bound (issue 3).
- **It misquotes Jain.** His Remark 3.2 says that "Part (i) cannot give better than x/log x", and that "A **power saving** would need information on the joint solvability…".

**What the method can do with single-prime information.** Take the best case, g(p) = O(1) for every p:

- then H_2(Y) ≪ Y²/log Y, so Y_2 cannot exceed √x/(log x)^{O(1)};
- class (c) still contains the semiprimes pq with √x/(log x)^{O(1)} ≤ p ≤ √x, and there are ≍ x·log log x/(log x)² of them;
- so single-prime information cannot push this method below about x·log log x/(log x)².

**Proposed text for Remark 2.3.2:**

> With θ = 2/3, the semiprimes pq with x^{3/8} ≤ p < q contribute log(5/3), and nothing in the argument excludes them. Better single-prime information moves the threshold to x^{1/(2+θ)} (Remark 2.3.1). Even g(p) = O(1), however, leaves the semiprimes with p ≥ √x/(log x)^{O(1)}, so the method cannot go below about x·log log x/(log x)². A power saving needs information on the simultaneous condition modulo p and q [Ja26, Remark 3.2].

**Change to l. 44:** "reaches the x/log x barrier of [Ja26, Remark 3.2]".

### 3. MINOR (improvement): Remark 2.3.1 needs only an average bound

**Locations:** l. 48–49 and 252–258.

**The proof uses g(p) only in Step 1**, through G(Y) := Σ_{p<Y} g(p):

  H_s(Y) ≤ ((Y+s)^{s−1}/(s−1)!) · G(Y).

So the hypothesis "g(p) ≤ C p^θ for all p" can be replaced by G(Y) ≪ Y^{1+θ}, with the same constant c(θ). In particular, **G(Y) ≤ Y^{1+o(1)} already implies A(x) = o(x/log x).**

**Why this matters for the text.** The sentence "(in particular g(p) = p^{o(1)} for almost all p), but no bound beyond θ = 2/3 is known for every p" suggests that an almost-all statement would help.

- It would not: a density-zero exceptional set can still dominate Σ g(p)·p^{s−1}.
- An average statement would help, and it is what both the model and the data address: the mean of g(p) is 2.248 over all p ≤ 3.16·10^6.

**Known bounds.** I know of no average bound better than G(Y) ≪ Y^{5/3}/log Y, which comes from Lemma 8. Collision counts ([GLS04, Thm 6]) give only p^{3/4} per prime.

**Fix:**
- State Remark 2.3.1, and §0 item 1, with the hypothesis G(Y) ≪ Y^{1+θ}.
- Replace the "almost all" sentence by "an almost-all bound would not suffice, but an average bound would".

### 4. MINOR: wrong attribution of [St76]; Stewart's explicit constant is better

**Locations:** l. 39, 122–123, 140 and 395.

**The attribution is wrong.** [St76] is said to be cited "as cited in [GLS04]". The arXiv version of GLS04 (math/0403422) does not cite Stewart's thesis: its only Stewart reference is Erdős–Stewart 1976. I did not see the published TAMS version.

**Where the result actually appears** (per `notes/literature.md` §4.1):
- C. L. Stewart, Publ. Math. Debrecen 65 (2004), 461–480, quotes the thesis (Th. 7.5) as g(p) < (m+1)(m+2)/2 with m = (3p)^{1/3}, i.e. about 1.04·p^{2/3}. This is explicit, and better than 3p^{2/3}.
- The same paper's Lemma 3 is the interval version for λ = −1.
- Luca–Shparlinski 2005 has the interval version for n! + f(n).

**Fix:**
- Cite Stewart 2004 (which quotes the thesis, Th. 7.5) instead of "as cited in [GLS04]".
- Say that Lemma 8 reproves Stewart's argument with a weaker constant, but for every λ and every interval.

(Numerically, Stewart's bound holds for every p ≤ 2·10^5.)

### 5. MINOR: report the goodness of fit of §4.3 as it is

**Locations:**
- l. 56–57: "It matches the exact values of g(p) for all … primes";
- l. 322–323: "So the model answers Problem D positively";
- l. 330–334.

**The fit.** I ran my own script on the authors' pair file: bins g = 1, …, 7 and ≥ 8, 7 degrees of freedom, no fitted parameter.

| Class | Range of p | χ² | p-value |
|---|---|---|---|
| p ≡ 3 (mod 4) | all p ≤ 3 162 277 | 4.63 | 0.71 |
| p ≡ 1 (mod 4) | all p ≤ 3 162 277 | 16.39 | 0.022 |
| p ≡ 1 (mod 4) | p ≤ 10^5 | 4.19 | 0.76 |
| p ≡ 1 (mod 4) | 10^5 < p ≤ 10^6 | 7.24 | 0.40 |
| p ≡ 1 (mod 4) | 10^6 < p ≤ 3 162 277 | 21.31 | 0.0033 |

- The values for the whole range are the same as in `RESEARCH.md`.
- In the top range of class 1, the largest deviations are z = −2.1, +2.7 and −1.8 in the bins g = 5, g = 6 and g ≥ 8.

**The data are not at fault:**
- My independent C computation reproduces the authors' histograms exactly for all 17 982 primes 5 ≤ p ≤ 2·10^5.
- A sample of 1 865 primes p ≡ 1 (mod 4) in (10^6, 3.16·10^6] (every 40th prime) gives no mismatch.

So the deviation is a property of the true g(p), or chance at the 2–3σ level. BHT's much larger Table 1 (p < 10^8, companion count) supports the model.

**Fix:**
- Replace "matches" by the χ² values and p-values per class and per range. Say that the class p ≡ 1 (mod 4) shows a 2–3σ deviation of unclear origin.
- Write "the model predicts" instead of "answers Problem D positively".
- Cite BHT's Table 1 as further evidence.
- Add to `pairstats.py` the check that an even pair never contains two witnesses. I checked it up to 2·10^5: no failures.

### 6. MINOR: §0 item 2, the counts above 10^12 are not all new

**Location:** l. 52–53, "The values for x > 10^12 are new".

**Problem:** §0 itself (l. 36–37) says that a pending OEIS edit gives counts up to 10^13. A(10^13) = 78 773 is in that edit. It is unverified but public, and the repository's value agrees with it.

**What is new:**
- the complete list in (10^12, 10^13], with u, witnesses and factorizations;
- an independent confirmation of 78 773;
- everything beyond 10^13.

**Fix:** say exactly that.

### 7. MINOR: Lemma 3, "odd witnesses come in pairs"

**Location:** l. 88–90.

**Problem:** for p ≡ 3 (mod 4), the middle index (p−1)/2 is odd and is its own partner. When it is a witness (about half the time), it is an odd witness that does not come in a pair.

**Fix:** write "odd witnesses n ≠ (p−1)/2 with n < p−1 come in pairs {n, p−1−n}". §4.3 (l. 313–316) already treats the middle index separately, so only the wording changes.

### 8. MINOR: §5, cost and loose ends in `code/` and `data/`

- **Cost (l. 343).** "Σ_q min(q, X/q) ≈ 0.6 X" mixes two quantities.
  - The sum itself is (log 2 + o(1))·X, about 0.70·X at X = 10^13. [Ja26, §4] states the same (log 2 + o(1))·X.
  - The measured cost, 0.594·X, comes from a shortcut that §5 does not describe. `data/raw/sweep_10000000000000.log` records 5.938·10^12 modular multiplications at X = 10^13.
  - The shortcut: `sweep.c` starts each prime q at n₀(q) = min{n : n!+1 ≥ q}. At X = 10^13 this stops the prime range at QMAX = (X−1)/15.
  - The shortcut is sound, since q | n!+1 forces n!+1 ≥ q. But it belongs to the completeness argument, so describe it in §5, or write "≈ 0.7 X".
- **Header of `code/sweep.c`:**
  - l. 22–23 still says that the Wilson check "certifies both the arithmetic and the primality". Review 1 (issue 10) asked to correct this.
  - l. 8 cites "proof.md, Lemma 1 and Lemma 6" for completeness, but Lemma 6 is now the sieve lemma.
  - Meanwhile `RESEARCH.md` l. 55 says that all nine minor points were corrected.
- **`data/SHA256SUMS`** is cited at l. 376 but does not exist.
- **Lemma C1 (l. 352).** Do not cite "the referee report" in the paper. State the counterexample itself, which I re-checked: p = 8467974491575991 ∈ (2^52, 2^53) and q = 14437 give ⌊t⌋ = 586546685016 ≠ ⌊p/q⌋ = 586546685015.
- **Remark 3 (l. 277)** sends the reader to "§4.3" for the N(y) data. Make sure the N(y) table appears there; `pairstats.py` prints it.

### 9. MINOR (nits)

- **Rounding.** The title says "0.5926", Theorem 1 says "0.5925…", and c = 0.592551…. Rounding up is legitimate for an upper bound, but use one convention.
- **Numbering.** The lemmas appear in the order 5, 8, 7, 6. Renumber them in order of appearance.
- **Remark 2.3.4.**
  - Chebyshev's elementary argument gives π(y) ≤ (log 4 + o(1))·y/log y. That is all the remark needs.
  - The clean inequality π(y) ≤ (log 4)·y/log y for every y needs a separate justification, such as Rosser–Schoenfeld.
  - The limiting constant (log 4)·c_e = 3.37331 is right.
- **Fact 7 has no bibliographic reference.** Give one for the decomposition of Φ(x, x^α) by Ω, for example via Buchstab's identity (Tenenbaum, *Introduction to Analytic and Probabilistic Number Theory*, Ch. III.6). The proof sketch itself is correct (issue 12).
- **"Large x" in Step 2 is very large.** With Q_s and Y_s as defined:

  | x | min_{s≤S} Y_s/s |
  |---|---|
  | 10^50 | 0.73 |
  | 10^100 | 0.99 (Y_127 = 126 < S = 127) |
  | 10^150 | 1.16 |

  So s ≤ Y_s for all s ≤ S first holds somewhere between 10^100 and 10^150. This is harmless in an asymptotic statement, but worth a footnote if explicit ranges are ever quoted.
- **Optional, for readers.** Two identities make the constants checkable by hand:
  - the closed form I_3(α) = Li_2(r) + (log r)²/2 − π²/12, with r = α/(1−α);
  - the substitution I_s(α) = ∫_{α/(1−α)}^{1/(s−1)} I_{s−1}(β) dβ/β.

  For α_s = 3/(3s+2), moreover, α_s/(1−α_s) = α_{s−1}.

---

## Follow-up of review 1

| # | Review 1 issue | Status in v2 | Comment |
|---|---|---|---|
| 1 | SERIOUS: prior work | Fixed | Prior-work paragraph with HS02, the erdosproblemaday report (as claims), Jain, OEIS and GLS04/St76. Improvement factor ≍ √(log x/loglog x) is right. Two new gaps: BHT13 (issue 1 here) and the attribution of [St76] (issue 4). |
| 2 | SERIOUS: constant 16 | Fixed | Now 16 + 2√2, credited to [Ja26, Conj. 5.2]; the families are re-derived (I re-checked W(p,q), issue 15). The comparison table is still a placeholder (`[[TABLE_MODEL]]`). |
| 3 | SERIOUS: computational claims | Partly fixed | (a) The range is now a placeholder. (b) No blanket "verified" claim remains; §5 lists the tools and a pending table. (c) "Byte-identical" is gone. (d) `code/README.md`, `code/check_table.c` and `notes/literature.md` now exist, but `data/SHA256SUMS` is still missing (issue 8). |
| 4 | MINOR: size of Y_k | Fixed | New Step 2; correct (issue 13). |
| 5 | MINOR: Fact 7 | Fixed, except the reference | Upper-bound form; s = 1 handled through π(x); I_s(1/s) = 0 restricted to s ≥ 2; full proof sketch; Buchstab check; exact semiprime count. Still no bibliographic reference (issue 9). |
| 6 | MINOR: "fully elementary" | Fixed | Now "only the PNT and Mertens", plus Remark 2.3.4 (nit in issue 9). |
| 7 | MINOR: numerical constants | Fixed | All digits are right (issue 14); only the rounding in the title remains (issue 9). |
| 8 | MINOR: `constants.py` vs `proof.md` | Fixed | Docstring and text agree (θ = 2/3, Lemma 8). The script still writes g(p) as M(p). |
| 9 | MINOR: Proposition 3 | Fixed | Now Remark 3, with x = y²; the 8√x remark is credited to Jain. |
| 10 | MINOR: Wilson check | Partly fixed | Fixed in `proof.md` §5 (exact argument, now called a consistency check). Not fixed in the `sweep.c` header (issue 8). |
| 11 | Nit: Lemma 5, (Y−1) | Moot | Lemma 5 has been replaced. |
| 12 | Nit: "− o(1)" | Fixed | l. 222. |

---

## Checked and found correct

### 10. OK: Lemma 5 (l. 105–117), including edge cases

- **The witness.** p = P⁻(u), and the witness n lies in [2, p−1] and is one of the g(p) solutions: n ≥ 2 because u ≥ 4, and n < p by Lemma 1.
- **The multiset.** The other s−1 prime factors, counted with multiplicity, form a multiset. For prime powers it contains p itself.
- **The count.** Its elements come from the ω(n!+1) ≤ Ω(n!+1) ≤ n−1 ≤ p−2 primes of n!+1 (Lemma 2, which needs n ≥ 2). Since C(m+s−2, s−1) increases with m, this gives C(p+s−4, s−1).
- **Injectivity.** The map is injective because u = p·∏M.
- **Harmless over-counts:**
  - multisets that use primes of n!+1 smaller than p;
  - the term for p = 3, which equals g(3)·C(s−1, s−1) = 1 although no such u exists.
- **p = 2.** C(s−2, s−1) = 0, which is right: no even composite has a witness.
- **No size bound.** None is needed, because n < Y.

### 11. OK: Lemma 8 (l. 122–141)

**The proof:**
- For each gap g_i = h, n_i is a root of the monic polynomial F_h, of degree h. The n_i are distinct residues, so at most h indices have gap h.
- The counting is right: H(H+1)/2 ≤ (N^{2/3} + N^{1/3})/2, and (N−1)/(H+1) < N^{2/3}.
- The last step (3t/2 + 1)(t − 1) ≥ 0 is equivalent to 3t² − t − 2 = (3t+2)(t−1) ≥ 0.
- The case λ = −1 with I = [1, p−1] gives N = p−1 ≥ 1, so it also covers p = 2.

**Numerical checks:**
- Over all p ≤ 2·10^5 and all λ, max_λ #{n ≤ p−1 : n! ≡ λ}/(p−1)^{2/3} ≤ 0.794 (the worst case is p = 5).
- Over every interval and every λ with p ≤ 1500, the ratio to N^{2/3} is at most 1.
- The maximum of g(p) for p ≤ 2·10^5 is 9, at p = 62 939. The first p with g(p) = 1, …, 9 are 3, 7, 23, 59, 227, 401, 71, 3643 and 62 939, which matches the OEIS A238532 comment quoted in `notes/literature.md`.
- The authors' data give a maximum of 14, at p = 2 374 649.

### 12. OK: Fact 7 (l. 154–175) and Lemma 6 (l. 177–189)

**Fact 7:**
- **Base case, s = 1:** N_1(x; α) ≤ π(x), uniformly.
- **Induction step:**
  - x^α ≤ p ≤ x^{1/s}, and β = t/(1−t) lies in [α/(1−α), 1/(s−1)], a compact subset of (0, 1/(s−1)].
  - y ≥ x^{1−1/s} → ∞, so the induction hypothesis applies uniformly in β.
  - The Mertens step is applied to f continuous on [α, 1/s].
  - The ε-term is ε·log((1−α)/((s−1)α)) = O(ε) on K.
- **Uniformity on K:** the grid argument starts at α_0 = min K > 0 and uses monotonicity and the uniform continuity of I_s.
- **Buchstab identity:** Σ_s I_s(α) = ω(1/α)/α agrees to 10^{−9} at α = 1/3, 1/4, 1/5, 1/6 and 0.15. Here ω comes from its own delay equation, independently of the recursion.

**Lemma 6:**
- p_{s−1}² < p_{s−1}p_s ≤ x, and y ≥ p_s ≥ z.
- The sum over increasing tuples is at most S(z)^{s−1}/(s−1)!.
- Non-squarefree u are divisible by r² for some r ≥ z, and Σ_{m≥z} 1/m² ≤ 1/(z−1).
- Both bounds are uniform in s ≥ 2.

### 13. OK: Theorem 1 (l. 193–249)

**Step 1:**
- C(p+s−4, s−1) ≤ (Y+s)^{s−1}/(s−1)!, and Σ_{p<Y} p^{2/3} ≤ Y^{5/3}.
- Y+s ≤ 2Y once s ≤ Y.
- H_s(Y_s) ≤ x/L² holds exactly.

**Step 2:**
- The formula for log Q_s is right, and its error is O(L/log L) uniformly for s ≤ S.
- ⌊y⌋ ≥ y/2 needs Q_s ≥ 1. This holds because (s−1)!/2^{s−1} ≥ 1/2, so Q_s ≥ x/(6L²).
- (2.1) holds uniformly, and L/(S + 2/3) ≥ (1/3 − o(1))·log L.
- In the range s > L/(log L)², (s−1)/(s+2/3) = 1 − O((log L)²/L).
- The two ranges give min_s Y_s ≥ L^{4/3−o(1)}. Hence S = O(L/log L) ≤ Y_s for large x (see issue 9 for how large).

**Coverage.** Every composite u < x with a witness lies in exactly one class.

**Class (a):** P⁻(u) < x^{1/S} ≤ L^{1/3}, so these u number x^{o(1)}.

**Class (b):** at most S·x/L² = O(x/(L log L)).

**Class (c):**
- *Non-squarefree u:* one bound covers all s, x/(min_s Y_s − 1). It needs neither z ≤ √x nor z ≥ z_0, and it is o(x/L).
- *2 ≤ s ≤ s₀:* Y_s ≥ x^{3/(3s+2)−ε}, and 3/(3s+2) − ε lies in (0, 1/s]. Fact 7 is used at a fixed α, then ε → 0 by continuity.
- *s₀ < s < S:* z = Y_s lies in [z_0, x^{3/8}] ⊂ [z_0, √x]. The error in Mertens' theorem is O(1/log Y_s), which is o(1) uniformly in s. The majorant series Σ_s 2(s+2/3)(log((3s+2)/6)+1)^{s−1}/(s−1)! converges (it sums to 47.15), so η(s₀) → 0.

**The constant c_e.** The same bound is used for every s. Then dominated convergence with the same majorant (reverse Fatou), and finally ε → 0.

**Remark 2.3.1:**
- The proof carries over verbatim for every 0 < θ ≤ 1.
- c(θ) → 0, by domination by I_s(1/(s+1)), which is summable since c(1) < ∞.
- Numerically c(θ) ≈ θ for small θ: c(0.1) = 0.0977 and c(0.01) = 0.00998, because I_2(1/(2+θ)) = log(1+θ).
- By contrast c_e(θ) does not tend to 0 (c_e(0.01) = 0.778), because Lemma 6 is lossy. The remark rightly uses c(θ).

**Remark 2.3.3:** correct (as in review 1, issue 16).

### 14. OK: numerical constants

**My method** (`consts_ref2.py`):
- the recursion in the form I_s(α) = ∫_{α/(1−α)}^{1/(s−1)} I_{s−1}(β) dβ/β;
- closed forms for I_2 and I_3 (dilogarithm);
- for s ≥ 4, Chebyshev interpolants on [1/(s+1), 1/s], built with 60-point Gauss–Legendre quadrature.

**Cross-checks:**
- an independent nested Gauss–Legendre quadrature in the t-form of the recursion (s ≤ 5): agreement to 12 digits;
- the Buchstab identity (issue 12).

| Quantity | `proof.md` | Mine | `code/constants.py` |
|---|---|---|---|
| I_2(3/8) = log(5/3) | 0.51082… | 0.5108256238 | 0.510826 |
| I_3(3/11) | 0.07620… | 0.0762014467 | 0.076201 |
| I_4(3/14) | 0.00530… | 0.0053060380 | 0.005306 |
| I_5(3/17) | 0.00021… | 0.0002124772 | 0.000212 |
| I_6(3/20) | — | 5.511·10⁻⁶ | 0.000006 |
| **c = c(2/3)** | 0.5925… (title: 0.5926) | **0.5925511979** | 0.592551 |
| **c_e = c_e(2/3)** | 2.4333… | **2.4333261316** | 2.433326 |
| c(1) | 0.8561… | 0.8561630710 | 0.856163 |
| c(1/2) | 0.4546… | 0.4546257190 | 0.454626 |
| (log 4)·c_e | (log 4)·c_e | 3.37331 | — |

### 15. OK: §§1, 3 and 4, apart from issues 1, 5 and 7

- **Lemmas 1–3, Corollary 4, the values D_1, …, D_8 and 437 | 18!+1:** unchanged since review 1, and still correct.
- **The middle index:** (n!)² ≡ (−1)^{(p+1)/2}. Mordell's criterion (h(−p) ≡ 1 mod 4 gives the sign −1) agrees with BHT's statement of it.
- **Remark 3:**
  - pq < y², distinct pairs give distinct u, so A(y²) ≥ N(y);
  - Σ_{q≤y} π(q−1)/(q−1) ~ y/(log y)²;
  - the 8√x remark is credited to Jain.
- **§4.1, the formula for W(p,q)**, re-derived:
  - Σ_{n<p} P_p(n) = a(p) = 2 − 3/p + [p≡3 (4)]/2. For p ≡ 1 (mod 4) the middle index has probability 0, so there are p−3 generic indices.
  - The correction at n = (q−1)/2 ≤ p−1 applies exactly when q ≤ 2p−1. For q ≤ 2p−3 it is (1/p)·([q≡3 (4)]/2 − 1/q).
  - For q = 2p−1 the factor is P_p(p−1) = 1. Moreover q = 2p−1 ≡ 1 (mod 4) for odd p, so the term is −1/q, as written.
  - The shares 8 : 8 : 2 : (2√2−2) and the total 16 + 2√2 agree with [Ja26] and with review 1.
  - The pairing of §4.3 leaves the marginal probabilities of §4.1 unchanged (1/p per index), so it does not change E(x).
- **§4.3, the derivation:**
  - The pairing facts are theorems (Lemma 3). I re-checked them for every prime 5 ≤ p ≤ 2·10^5, with no failures: Wilson's witness, odd pairs, at most one witness per even pair, and no middle witness when p ≡ 1 (mod 4).
  - There are ≈ p/4 pairs of each parity: odd n ∈ [3, (p−3)/2] and even n ∈ [2, (p−3)/2]. The indices n = 1 and n = p−2 are never witnesses.
  - Under the stated independence assumptions, the law follows.
  - The means are 2 and 5/2; the data give 1.99745 and 2.49781.
  - e_1 = (3/4)e^{−3/4} = 0.3542749 and e_2 = (5/8)e^{−3/4} = 0.2952291.
  - The section is honestly labelled [heuristic], apart from issues 1 and 5.

### 16. OK: §0 against the sources

The descriptions in §0 agree with the PDF of [Ja26] and with `notes/literature.md`:

- Jain's bounds;
- his statement that his method "cannot go below x/log x" (Introduction, item 2, and Remark 3.2);
- his means of g(p) (§5), which are the only statistics of g(p) he gives;
- the correspondences with his Lemma 2.4 and Lemma 4.1;
- the erdosproblemaday report, described as claims;
- the OEIS status.

**The list up to 10^12** (`data/list_1000000000000.txt`) is identical to Jain's `u_1e12.txt`: 29 985 values of u, the same witness for every u, and exactly one witness each.

**Novelty of Theorem 1:** consistent with the notes, which found no O(x/log x) bound anywhere, and with Jain's own statement that his method cannot go below x/log x.

---

## Not verified

- §6 (Lean) and every `[[…]]` number.
- Stewart's thesis, which is not accessible, and the published TAMS version of GLS04 (I read arXiv math/0403422).
- Hardy–Subbarao and OEIS A238532: I relied on the quotations in `notes/literature.md` and did not re-read the sources.
- The completeness of the authors' lists above 10^12, which is outside this review.

## Computations

All scripts are in the session scratchpad (temporary) and ran single-threaded.

| Script | What it does | Time | Result |
|---|---|---|---|
| `consts_ref2.py` | Own quadrature for I_s, c(θ), c_e(θ); t-form and Buchstab cross-checks | 24 s | Table in issue 14 |
| `gstats.c` | Exact g(p) and n! ≡ +1 counts for p ≤ 2·10^5; Lemma 3 facts; Lemma 8 for all λ; all intervals for p ≤ 1500; Stewart's bound | 14 s | No failures; max g = 9 (p = 62 939) |
| `gdist_check.py` | g(p) from the authors' pair file (read-only); χ² by class and range | 1 s | Issue 5 |
| `gsample.c` | Exact g(p) for 1 865 primes p ≡ 1 (mod 4) in (10^6, 3.16·10^6] | 17 s | No mismatch with the pair file |
| (inline) | List up to 10^12 vs Jain; Lemma C1 counterexample; Step 2 threshold | < 1 s | Issues 16, 8 and 9 |

## Summary

**Section 2 is sound.** Theorem 1 holds, A(x) ≤ (0.592551… + o(1))·x/log x. The proof survives every edge case I tried:

- p = 2 and p = 3 in Lemma 5, and the multiset counts;
- the definition of Y_s, and uniformity in 2 ≤ s ≤ S;
- s ≤ Y_s, and z ≤ √x in Lemma 6;
- the dominated-convergence step.

All constants are right to every digit published. No FATAL error.

**One SERIOUS problem, of novelty and not of mathematics.** The limiting law for g(p) in §4.3 is the Beeren–Harvey–Trudgian model of 2013, transferred to g(p) through the Wilson reflection. It must be cited, and the claim recast. That paper is already in the project's own literature notes.

**The MINOR points are quick to fix:**
- reword Remark 2.3.2 and strengthen Remark 2.3.1 (an average bound on g(p) suffices);
- correct the attribution of [St76];
- report the χ² values of §4.3 honestly;
- qualify the novelty of the counts above 10^12;
- tidy `sweep.c`, `data/SHA256SUMS` and the cost formula in §5.

**Review 1:** of its 12 issues, 9 are fixed (1, 2, 4, 5, 6, 7, 8, 9 and 12; issue 5 still lacks a bibliographic reference), 2 partly (3 and 10), and 1 is moot (11).

**Recommendation:** after the BHT citation and the fixes above, §2 is ready to present as a new result.

## References used in this report

- **[BHT13]** J. Beeren, D. Harvey and T. Trudgian, *An incomplete variant of Wilson's congruence*, arXiv:1310.2691v1 (10 Oct 2013).
- **Stewart 2004:** C. L. Stewart, *On the greatest and least prime factors of n!+1, II*, Publ. Math. Debrecen 65 (2004), 461–480, as recorded in `notes/literature.md`.
- Otherwise, the references of `proof.md`.
