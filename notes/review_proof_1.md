# Referee report on `proof.md` (Erdős #1073), review 1

- **Reviewed file:** `proof.md`, 269 lines, 14 882 bytes, SHA-256 `58795714…2246ecf`, mtime 2026-12-21 01:42 CET.
- **Method:** independent re-derivation by hand plus my own scripts, kept outside the repository in the session scratchpad (temporary): `elementary.py`, `lemma5_test.py`, `consts.py`, `mordell.c`, `heur.c`, `families.py`, `c1test.c`. I ran `code/constants.py` only afterwards, to compare values.
- **Limits:** I changed no repository file apart from this report. I ran no git command and published nothing.

## Verdict

**No FATAL error found.** Theorem 1, A(x) ≤ (c₀ + o(1)) x/log x, is correct, and so are Lemmas 1–3, 5 and 6, Corollary 4 and Lemma C1. I recomputed c₀ = 0.856163… and c₁ = 3.488945… independently.

Three **SERIOUS** problems block any submission:

1. Directly relevant prior work is saved in `notes/raw/` but not cited, so several "new" items are not new.
2. The heuristic constant 16 is wrong. The model ignores Mordell's deterministic solution n = (q−1)/2. The right constant is 16 + 2√2, and the repository's own data confirm it.
3. The computational claims are overstated: 10^14 has not been computed, independent verification only goes up to 10^9, and several cited files do not exist.

There are also nine MINOR points (issues 4–12), mostly presentation.

## Issues

### 1. SERIOUS: prior work not cited, novelty overstated

**Locations:** §0, l. 22–23 ("Previously known…"); summary items 1, 3 and 4 (l. 25–37); §4; §5.

**Jain's preprint.** B. Jain, *Composite divisors of n!+1: elementary bounds, a complete list up to 10^12, and a heuristic for Erdős problem #1073*, dated 12 Dec 2026. It is on Zenodo; the record number 25141004 comes from the folder name. The PDF is in `notes/raw/jain_zenodo_25141004/` and the list in `notes/raw/jain_github_erdos-1073/`. It already contains:

- Lemma 1 and Lemma 3 of this paper (his Lemma 2.1 and Lemma 2.4(a)).
- The lower bound A(x) ≥ π(log x/loglog x) − 2.
- The upper bound A(x) ≪ x/√(log x · loglog x) (his Thm 3.1). I checked his proof and it looks right. He also says his method cannot go below x/log x, because of pq with p ≍ √x; compare Remark 1 here.
- All 29 985 composite u ≤ 10^12.
- The heuristic A(x) ~ (16+2√2)√x/(log x)², with a finite-x model within 3.6 % of the data.
- The remark that equidistribution of (p−1)! mod q alone gives ≳ 8√x/(log x)²; compare Prop. 3(ii).

**Other sources.**

- The OEIS b-file of A256519 (Saif Ullah, revision of 8 Dec 2026, 4562 terms) already covers x < 10^10.
- The "site's report" (erdosproblemaday.com/report/1073, audit dated 2026-07-28) is an AI-generated working report that marks nothing as PROVED. Quote its bounds as claims. Its x/loglog x bound is weaker than a two-line sieve argument. Split at y = log x/(2 log 2): the u with P⁻(u) ≤ y are divisors of some n!+1 with n ≤ y, at most Σ_{n≤y} 2^{n−1} ≤ √x of them. The rest are at most Φ(x, y) ~ e^{−γ} x/loglog x. Together this gives (e^{−γ}+o(1)) x/loglog x.

**Consequences for the text.**

- Item 1, "improves x/loglog x by a factor of order log x/loglog x": the previous bound is x/√(log x loglog x) (Jain). The gain is therefore a factor ≍ √(log x/loglog x), and the x/log x barrier stated there is reached.
- Item 3 is not new, and its constant is wrong (issue 2).
- Item 4, "previous record x = 2·10^8", is false. The previous record is 10^12 (Jain). The repository's list ≤ 10^12 is identical to Jain's (`cmp`, 29 985 terms) and to the OEIS b-file below 10^10 (4562 terms).

**Novelty of Theorem 1.** Theorem 1 does look new relative to these sources. Lemma 5 (top-k prime factors plus a small cofactor, with no bound on u) is a different device from Jain's divisor count. It does not follow from any standard named result I know, and a web search found no x/log x bound. It is short and elementary, so present it modestly.

**Fix:** add a "Prior work" paragraph citing Jain, the OEIS entry, the site's report (with its status) and Hardy–Subbarao. Then rewrite the summary so that it claims only Theorem 1, the new range of the computation (issue 3) and, optionally, Proposition 3 as a remark.

### 2. SERIOUS: heuristic constant 16 is wrong

**Locations:** §4, l. 215–237; summary item 3.

**Where the model fails.** The model gives every n other than q−1 and the D_j exceptions probability 1/q. This fails at n = (q−1)/2 for q ≡ 3 (mod 4). By Lemma 3 with j = n, q | n!+1 ⟺ n! ≡ −1, and n!² ≡ 1 (mod q). So the event has probability ≈ 1/2. Mordell (1961): the sign is −1 iff h(−q) ≡ 1 (mod 4).

**Independent check (`mordell.c`).** Of the 9005 primes 5 ≤ p ≤ 2·10^5 with p ≡ 3 (mod 4), 4548 (50.5 %) have ((p−1)/2)! ≡ −1. The mean of #{n < p−1 : p | n!+1} is 0.979 for p ≡ 1 (mod 4) and 1.529 for p ≡ 3 (mod 4); the model gives 1 for both.

**Missing families** (I re-derived both):

- n = (p−1)/2 adds (1/4) Σ_{p<q, pq<x} 1/q → 2√x/L².
- n = (q−1)/2 < p (so q < 2p) adds (1/4) Σ_{p<q<2p, pq<x} 1/p → (2√2−2)√x/L².

The constant becomes 16 + 2√2 ≈ 18.83, with family shares 8 : 8 : 2 : (2√2−2).

**Against the data.**

- *Shares* (`families.py` on `data/list_10000000000000.txt`, 78 773 terms): generic 42.5 %, n = p−1 42.1 %, n = (p−1)/2 10.5 %, n = (q−1)/2 4.3 %, not of the form pq 0.5 %. The corrected model predicts 42.5 / 42.5 / 10.6 / 4.4 %. The 16-model predicts about 0 % for the third and fourth families.
- *Finite x* (`heur.c`, exact prime sums). S(x) = Σ_{p<q, pq<x} 1/q:

  | x | S(x) | 16-model 2S | A(x) | A/(2S) |
  |---|---|---|---|---|
  | 10^8 | 317.2 | 634 | 719 | 1.13 |
  | 10^9 | 765.5 | 1531 | 1837 | 1.20 |
  | 10^10 | 1902.8 | 3806 | 4562 | 1.20 |
  | 10^11 | 4848.9 | 9698 | 11 602 | 1.20 |

  The 16-model has a stable ≈ 20 % deficit that does not shrink. Scaled by (16+2√2)/16 it is within about 2 % at 10^10–10^11. The gap is the missing family, not "large secondary terms".

**What is right.** Inside the stated model, 2·(4+4) = 16 is computed correctly: Σ_{q≤√x} π(q)/q ~ 4√x/L² and Σ_{q>√x} π(x/q)/q ~ 4√x/L². I re-derived both. Numerically S/(√x/L²) goes 10.76 → 9.84 from 10^8 to 10^11, slowly decreasing towards 8. The ratio "≈ 1.3 at y = 10^4" is 1.354, which is fine.

**Fix:**

- Add both half-factorial families, or cite Jain's Conjecture 5.2, and state A(x) ~ (16+2√2)√x/(log x)². The conclusion x^{1/2+o(1)} is unchanged.
- Remove or supply the promised comparison "§5 compares A(x) with the finite-x prediction" (l. 236–237). §5 contains no such comparison.

### 3. SERIOUS: computational claims overstated

**Locations:** summary item 4 (l. 36–37); §5 (l. 241, 261–269); l. 212–213.

- **(a) 10^14 not computed.** The claim is "exact value of A(x) for all x ≤ 10^14". At 02:05 CET the X = 10^14 sweep was still running (PID 64439): `data/raw/sweep_100000000000000.out` was empty and no pairs file existed. Counts exist only up to 10^13 (`data/counts_10000000000000.txt`, A(10^13) = 78 773).
- **(b) "Verified by independent methods" overstated.**
  - `verify_sweep.c` agrees with `sweep.c` only for X ∈ {10^2, 10^4, 10^6, 10^8, 2·10^8, 10^9}.
  - `brute.c` was run only up to 2·10^8.
  - Above 10^9 there is a single implementation. It agrees with Jain's list up to 10^12 and with OEIS up to 10^10; the range (10^12, 10^13] has no independent check.
  - `RESEARCH.md` still says values beyond 2·10^8 are "aún sin verificación independiente".
- **(c) "Byte-identical" is inaccurate.** The pair files differ in their header comment. The data lines are identical (SHA-256 of the non-comment lines).
- **(d) Dangling references.** These do not exist: `code/README`, `code/check_table.py`, "§5 of RESEARCH.md", and `notes/literature.md` (cited in `RESEARCH.md`). `data/` holds no SHA-256 hashes. The table "pairs (p, q) with q | (p−1)!+1" announced at l. 212–213 is not in §5.

**Fix:** claim x ≤ 10^13, stating that it is a single implementation above 10^9, cross-checked against Jain up to 10^12, until the 10^14 run has finished and been checked. Create or remove each referenced file.

### 4. MINOR: Theorem 1, "Size of Y_k" (l. 145–147)

The chain "inside the root ≥ x^{1−o(1)}/(4e)^{S+1} ≥ (k+2)^{k+2}" is false for k near S. There (S+2)^{S+2} = x^{3−o(1)}, while x^{1−o(1)}/(4e)^{S+1} = x^{1−o(1)}.

The conclusion k+1 ≤ Y_k is still true. With Q_k the quantity inside the root, (k+1)! ≥ ((k+1)/e)^{k+1} and (1−1/(k+2))^{k+1} ≥ 1/e give Q_k/(k+2)^{k+2} ≥ x/(e(k+2)(2e)^{k+1}L²) = x^{1−o(1)}.

**Fix:** rewrite with this ratio.

**Note:** that o(1) is ≈ 3 log(2e)/log L, so "large x" here means roughly x > e^{160}. This is harmless for an asymptotic statement.

### 5. MINOR: Fact 7 (l. 114–130)

**Problem.** With I_1 ≡ 1, the statement is false for s = 1 on compact sets containing α = 1, since N_1(x; 1) ≤ 1. "I_s(1/s) = 0" also fails for s = 1. The induction step for s = 2 uses the s = 1 case on [α/(1−α), 1], that is, up to β = 1.

**Why it is harmless.** Theorem 1 needs only the upper bound N_s ≤ (I_s + o(1)) x/log x, and N_1(y; β) ≤ π(y) gives the s = 1 case uniformly.

**Fix:**

- Restrict "I_s(1/s) = 0" to s ≥ 2 and state only the upper bound, or treat β near 1 separately.
- "[proved]" overstates a sketch. Label it as classical and give a reference: it is the decomposition by Ω of Buchstab's Φ(x, x^α). Consistency check: Σ_s I_s(α) = ω(1/α)/α, which equals 1 + log 2 at α = 1/3.
- Nit (l. 130): the exact count is Σ (π(x/p) − π(p) + 1), not Σ π(x/p); the difference is O(x/L²).

### 6. MINOR: "fully elementary" (l. 27–28, 137–139)

The c₁ argument uses Lemma 6, and Lemma 6 uses the PNT.

**Fix:** say "without Fact 7, using only the PNT and Mertens". Alternatively use Chebyshev's θ(y) ≤ y log 4, which gives (log 4)·c₁ ≈ 4.837.

### 7. MINOR: numerical constants (l. 27–28, 134–139)

My values, from two independent quadratures (they also match `code/constants.py` for θ = 1):

| Quantity | Value |
|---|---|
| I_2(1/3) | 0.693147 |
| I_3(1/4) | 0.147221 |
| I_4(1/5) | 0.014886 |
| I_5(1/6) | 0.000874 |
| I_6(1/7) | 3.35·10⁻⁵ |
| I_7(1/8) | 9.0·10⁻⁷ |
| c₀ | 0.856163… |
| c₁ | 3.488945… |

**Problems:**

- The summary's "0.8562…" disagrees with Theorem 1's "0.8561…".
- "c₁ = 3.4890…" in the summary is wrong; the value is 3.4889….
- "0.0149…" and "0.0009…" put "…" after rounded values.

**Fix:** write 0.8561…, 3.4889…, 0.01488… and 0.00087….

### 8. MINOR: `code/constants.py` contradicts `proof.md`

The script's docstring says Theorem 1 uses θ = 2/3 via "Lemma 8 of proof.md (M(p) ≤ 3p^{2/3})", calls c₀ and c₁ "the first draft", and prints c(2/3) = 0.5926. `proof.md` has no Lemma 8 and uses θ = 1, yet cites this script for its values.

**Fix:** reconcile them. Either add and prove Lemma 8 and update Theorem 1, or correct the docstring.

### 9. MINOR: Proposition 3 (l. 196–210)

- **(i):** A(y²+1) ≥ N(y) ≥ y^δ gives (x−1)^{δ/2}, not x^{δ/2}. Take x = y² instead, since already pq < y².
- **(ii):** correct (Σ_{q≤y} π(q−1)/(q−1) ~ y/(log y)² = 4√x/L²), but weak. The same hypothesis over all pairs p < q with pq < x gives 8√x/(log x)²; Jain makes this remark.

**Fix:** present Proposition 3 as a remark; it is almost immediate.

### 10. MINOR: §5, "the Wilson check certifies the arithmetic" (l. 257–260; also the header of `sweep.c`)

**Problem.** The check is (q−1)! + 1 ≡ 0 (mod q). It tests the residue mod q only, whereas the valuations use residues mod q^a. An error that is a multiple of q, or an error factor ≡ 1 mod q, would pass. It is a strong consistency check, not a certificate.

**What actually certifies it.** I checked `mulmod_small`:

- The product is exact mod 2^64.
- The quotient is < 2^26 with relative error ≤ 3·2^{−53}, so its absolute error is < 2^{−25} and qe ∈ {k−1, k, k+1}.
- One correction step is therefore enough.

So the arithmetic is correct, but this argument, not the Wilson check, is what certifies it. "Within 1 of the truth" is asserted without proof in `proof.md`.

**Fix:** put this argument in the text.

### 11. MINOR (nit): Lemma 5 statement (l. 87)

The proof gives (Y−2)·C(Y+k−2, k+1), because m_k ∈ {2, …, Y−1}. Stating (Y−1) is valid, just weaker.

### 12. MINOR (nit): bound used for min Y_k (l. 152–154)

"log((k+1)!)/(k+2) ≥ log L − 2 log log L − 1" needs a "− o(1)". The conclusion min_k Y_k ≥ L^{4/3−o(1)} is right; the minimum is at k = S.

## Checked and found correct

### 13. OK: Lemmas 1–3, Corollary 4 and the examples

- **Lemma 1:** correct.
- **Lemma 2:** correct; even Ω(n!+1) ≤ n−1. I checked it by factorisation for 2 ≤ n ≤ 22.
- **Lemma 3:** exhaustive check for every p < 3000 and every n.
- **Corollary 4:** exhaustive check for primes p < q < 700: 25 pairs, 0 violations.
- **D_1…D_8:** values and factorisations correct; D_8 = 23·1753 with 1753 prime.
- **437 | 18!+1:** correct.
- **First terms:** 25, 121, 169, 437 are the first four terms. A brute force below 20 000 reproduces the first 36 OEIS terms, and no composite u < 3000 has a witness n ≥ P⁻(u).

### 14. OK: Lemma 5

- The injectivity of u ↦ (n, top-k multiset, m_k(u)) is right.
- The count of multisets of size k from at most n−1 primes is C(n+k−2, k). Repeated primes and u = q² are covered, because multisets allow repetition and the count only over-counts.
- The hockey stick Σ_{n=2}^{Y−1} C(n+k−2, k) = C(Y+k−2, k+1) is right.
- No bound on u is needed, because G_k(Y) is finite.
- Exact computation of G_k(Y) for k ≤ 4 and Y ≤ 25 (92 cases, with every n!+1 for n ≤ 24 factored) never exceeds the bound; for example |G_1(25)| = 24 against 6624.

### 15. OK: Lemma 6

Both bounds hold, uniformly in s ≥ 2 and x. The only thing needed is y ≥ p_s ≥ z.

### 16. OK: Theorem 1 as a whole

- **Coverage:** classes (a), (b) and (c) cover every composite u < x that has a witness.
- **Class (a):** P⁻(u) < L^{1/3}, so there are x^{o(1)} such u.
- **Class (b):** Y_k ≥ 2 and |G_k(Y_k)| ≤ x/L², for a total of O(x/(L log L)).
- **Size of Y_k:** (2.1) holds uniformly for k ≤ S, and min Y_k ≥ L^{4/3−o(1)}.
- **Non-squarefree u:** o(x/L).
- **Small s:** Fact 7, monotonicity and continuity suffice. Only the lower bound on log Y_{s−1} is needed.
- **Large s:** Lemma 6 and Mertens with a uniform o(1) work. The majorant series sums to 28.12 < ∞, and the dominated-convergence step for c₁ is sound.
- **Suggested remark:** in class (c), the conditions with k < s−1 follow from P⁻(u) ≥ Y_{s−1}, because (s−k)(k+2) − (s+1) = (k+1)(s−k−1) ≥ 0. So c₀ is exactly the limit of this method, consistent with Remark 1.

### 17. OK: Lemma C1, including the boundary

**The bound.** |t − p/q| ≤ (p/q)(2^{−52} + 2^{−106}) < 1/q holds iff p < 2^52/(1+2^{−54}), so p ≤ 2^52−1 suffices. Since q ∤ p, p/q is at distance ≥ 1/q from every integer, and the FMA result lies in [1, q−1] and is exact.

**Stress test (`c1test.c`).**

- 10^7 cases with p ≤ 2^52−1, including adversarial p = kq ± 1 next to 2^52 and primes q up to 2^51: 0 failures.
- For 2^52 < p < 2^53 failures appear at once, for example p = 8467974491575991, q = 14437. The hypothesis is therefore not vacuous.

**The code.** The large-q kernel of `sweep.c` matches the hypotheses: p = f·n is exact, rounding is by `floor`/`vrndmq`, and the subtraction is a fused `fms`. Moreover f ≤ q−1 and n ≤ (X−1)/q give p < X ≤ 2^52.

### 18. OK: Remark 1 and the §5 completeness argument

Both are correct. Remark 1's semiprime barrier is ≈ log 2 · x/log x. The completeness argument rests on n < q, n < u/q < X/q and q^e < X.

### 19. Not verified

- The quoted formal-conjectures definition: the repository is not available locally. Jain quotes the same definition from commit 7efc6d1b.
- erdosproblems.com/1073 returned HTTP 403 to my fetch.
