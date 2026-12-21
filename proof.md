# Erdős Problem #1073 — statements and proofs

Every step is labelled **[proved]** (complete proof here), **[cited]** (standard result,
reference given) or **[heuristic]** (not a proof). Computational claims are in §5 and
are reproducible with the code in `code/`.

## 0. Notation and the question

For x ≥ 1 let

  A(x) = #{ u < x : u composite, u | n!+1 for some integer n ≥ 0 }.

This is `Erdos1073.A` in google-deepmind/formal-conjectures
(`{u | u.Composite ∧ ∃ n, n ! + 1 ≡ 0 [MOD u] ∧ u < x}.ncard`).
Erdős asked whether A(x) ≤ x^{o(1)} (erdosproblems.com/1073, reference [HaSu02]).

A *witness* for u is an n with u | n!+1. For an integer u ≥ 2, P⁻(u) and P⁺(u) are
its least and largest prime factors, Ω(u) the number of prime factors counted with
multiplicity, ω(u) the number of distinct prime factors, τ(u) the number of divisors.
L = log x. All logarithms are natural.

Previously known (the site's report, erdosproblemaday.com/report/1073):
A(x) ≤ (1+o(1)) x/loglog x and A(x) ≥ (1−o(1)) log x/(loglog x)².

**Summary of what is new here.**

1. **Theorem 1 [proved]:** A(x) ≤ (c₀ + o(1)) x/log x with c₀ = 0.8562…; with a
   fully elementary proof, A(x) ≤ (c₁ + o(1)) x/log x with c₁ = 3.4890….
   This improves x/loglog x by a factor of order log x/loglog x.
2. **Proposition 3 [proved]:** a clean conditional statement. If the primes q dividing
   numbers (p−1)!+1 with p < q prime are not extremely rare (at least y^δ pairs with
   q ≤ y), then A(x) ≤ x^{o(1)} is false; under an average equidistribution hypothesis
   for (p−1)! mod q, A(x) ≥ (4 − o(1)) √x/(log x)².
3. **Heuristic [heuristic]:** A(x) ~ 16 √x/(log x)², i.e. A(x) = x^{1/2+o(1)}, so
   the expected answer to Erdős's question is **no**.
4. **Computation [verified by independent methods]:** the exact value of A(x) for all
   x ≤ 10^14 (see §5), extending the previous record x = 2·10^8.

## 1. Elementary lemmas

**Lemma 1 (witnesses are small) [proved].** If u | n!+1 and p | u is prime, then p > n.
Hence every witness n of a composite u satisfies n < P⁻(u) ≤ √u.

*Proof.* If p ≤ n then p | n!, so p | (n!+1) − n! = 1. ∎

**Lemma 2 (few prime factors) [proved].** For n ≥ 2, ω(n!+1) ≤ n − 1.

*Proof.* By Lemma 1 every prime factor is ≥ n+1, so (n+1)^{ω(n!+1)} ≤ n!+1. And
n!+1 ≤ (n+1)^{n−1} for n ≥ 2: equality 3 = 3 at n = 2, and
(n+1)!+1 ≤ (n+1)(n!+1) ≤ (n+1)^n ≤ (n+2)^n. ∎

(For n ∈ {0, 1}, n!+1 = 2 has no composite divisor, so only n ≥ 2 matters.)

**Lemma 3 (Wilson reflection) [proved].** Let p be prime, 0 ≤ n ≤ p−1 and j = p−1−n.
Then n!·j! ≡ (−1)^{j+1} (mod p). Consequently

  p | n!+1  ⟺  j! ≡ (−1)^j (mod p)  ⟺  j = 0 or p | D_j,  where D_j = j! − (−1)^j.

*Proof.* (p−1)! = n! · ∏_{i=n+1}^{p−1} i ≡ n! · ∏_{k=1}^{j} (−k) = (−1)^j n! j! (mod p),
and (p−1)! ≡ −1 by Wilson's theorem. Since j! is invertible mod p,
n! ≡ −1 ⟺ (−1)^j·(−1)·j! ≡ −1 ⟺ j! ≡ (−1)^j. For j ≥ 1 this says p | D_j; for
j = 0 it always holds. ∎

**Corollary 4 [proved].** For primes p < q: pq | (p−1)!+1 ⟺ q | D_{q−p}.
In particular every pair of primes p < q with q | D_{q−p} gives a composite member
u = pq of the set counted by A, with witness p − 1.

*Proof.* p | (p−1)!+1 by Wilson. Apply Lemma 3 to q and n = p−1, so j = q−p. ∎

D_1 = 2, D_2 = 1, D_3 = 7, D_4 = 23, D_5 = 11², D_6 = 719, D_7 = 71², D_8 = 23·1753.
Example: D_4 = 23 and 23 − 4 = 19 is prime, so 19·23 = 437 divides 18!+1 (437 is the
fourth term of OEIS A256519, after 25 = 5², 121 = 11², 169 = 13²).

## 2. Upper bound

For a composite u with prime factors q₁ ≥ q₂ ≥ … ≥ q_s (with multiplicity, s = Ω(u)) and
1 ≤ k < s put

  m_k(u) = q_{k+1} q_{k+2} ⋯ q_s     (u divided by its k largest prime factors).

Note m_k(u) ≥ q_s = P⁻(u), and m_{s−1}(u) = P⁻(u).

**Lemma 5 (top-k counting lemma) [proved].** Let k ≥ 1 and Y ≥ 2 be integers and let
G_k(Y) be the set of composite u that have a witness, with Ω(u) > k and m_k(u) < Y.
Then

  |G_k(Y)| ≤ (Y − 1) · C(Y + k − 2, k + 1)  ≤ Y (Y+k−1)^{k+1} / (k+1)!.

Note that no bound on the size of u is needed.

*Proof.* Take u ∈ G_k(Y) and a witness n. By Lemma 1, n < P⁻(u) ≤ m_k(u) < Y, and
n ≥ 2. The k largest prime factors of u form a multiset of size k of prime factors of
n!+1; by Lemma 2 there are at most C(ω(n!+1)+k−1, k) ≤ C(n+k−2, k) such multisets. The
cofactor m_k(u) divides u, hence n!+1, and 2 ≤ m_k(u) < Y gives at most Y − 2 choices.
Since u = (product of the multiset)·m_k(u), the map u ↦ (n, multiset, m_k(u)) is
injective once a witness is chosen for each u. Summing over 2 ≤ n ≤ Y − 1 and using
Σ_{n=2}^{Y−1} C(n+k−2, k) = C(Y+k−2, k+1) (hockey stick) gives the bound. ∎

**Lemma 6 (balanced almost-primes, crude uniform bound) [proved, using the PNT].**
For every ε > 0 there is z₀(ε) such that for s ≥ 2, z₀ ≤ z ≤ √x:

  #{u ≤ x : u squarefree, Ω(u) = s, P⁻(u) ≥ z} ≤ (1+ε) x/log z · S(z)^{s−1}/(s−1)!,
  #{u ≤ x : u not squarefree, P⁻(u) ≥ z} ≤ x/(z−1),

where S(z) = Σ_{z ≤ p ≤ √x} 1/p.

*Proof.* Write u = p₁ ⋯ p_s with p₁ < ⋯ < p_s. Then p_{s−1}² < p_{s−1}p_s ≤ x, so
z ≤ p₁ < ⋯ < p_{s−1} < √x, and p_s ≤ y := x/(p₁⋯p_{s−1}) with y ≥ p_s ≥ z. By the
prime number theorem π(y) ≤ (1+ε) y/log y ≤ (1+ε) y/log z for y ≥ z ≥ z₀(ε). Summing
over increasing (s−1)-tuples, Σ ∏ 1/p_i ≤ S(z)^{s−1}/(s−1)!. For the second bound,
a non-squarefree u with P⁻(u) ≥ z is divisible by p² for some prime p ≥ z, and
Σ_{m ≥ z} x/m² ≤ x/(z−1). ∎

**Fact 7 [proved; classical].** For fixed s ≥ 1, uniformly for α in compact subsets
of (0, 1/s],

  N_s(x; α) := #{u ≤ x : Ω(u) = s, P⁻(u) ≥ x^α} = (I_s(α) + o(1)) x/log x,

where I_1(γ) = 1 and I_s(α) = ∫_α^{1/s} I_{s−1}(t/(1−t)) dt/(t(1−t)) for s ≥ 2. Each I_s
is continuous and non-increasing on (0, 1/s], with I_s(1/s) = 0.

*Proof (induction on s).* For s = 1 this is the prime number theorem. For s ≥ 2 write
u = p·v with p = P⁻(u); then x^α ≤ p ≤ x^{1/s}, Ω(v) = s−1, P⁻(v) ≥ p and v ≤ y := x/p.
With t = log p/log x we have p = y^{β}, β = t/(1−t) ∈ [α/(1−α), 1/(s−1)], a compact subset
of (0, 1/(s−1)]. By induction the number of such v is (I_{s−1}(β) + o(1)) y/log y,
uniformly in p. Hence N_s(x; α) = Σ_{x^α ≤ p ≤ x^{1/s}} (I_{s−1}(t/(1−t)) + o(1)) x/(p(1−t) log x),
and partial summation with the prime number theorem
(Σ_{x^a ≤ p ≤ x^b} g(log p/log x)/p → ∫_a^b g(t) dt/t for continuous g) gives the claim.
Continuity and monotonicity follow from the integral formula. For s = 2 this is
Σ_{x^α ≤ p ≤ √x} π(x/p) ~ log((1−α)/α) · x/log x. ∎

**Theorem 1 [proved].** As x → ∞,

  A(x) ≤ (c₀ + o(1)) · x/log x,  c₀ = Σ_{s≥2} I_s(1/(s+1)) = 0.8561…

(I_2(1/3) = log 2 = 0.6931…, I_3(1/4) = 0.1472…, I_4(1/5) = 0.0149…, I_5(1/6) = 0.0009…;
`code/constants.py`). Using only Lemmas 5–6 and Mertens' theorem one gets the fully
elementary bound A(x) ≤ (c₁ + o(1)) x/log x with
c₁ = Σ_{s≥2} (s+1) (log((s+1)/2))^{s−1}/(s−1)! = 3.4889…

*Proof.* Let L = log x, S = ⌈3L/log L⌉ and, for 1 ≤ k ≤ S,

  Y_k = ⌊ ( (k+1)! · x / (2^{k+1} L²) )^{1/(k+2)} ⌋.

*Size of Y_k.* Since (k+1)! ≥ ((k+1)/e)^{k+1} and k ≤ S = O(L/log L), the quantity
inside the root is ≥ x^{1−o(1)} / (4e)^{S+1} ≥ (k+2)^{k+2} for large x, so
k + 1 ≤ Y_k. Moreover, uniformly for 1 ≤ k ≤ S,

  log Y_k ≥ (L − 2 log L − (k+1) log 2 + log (k+1)!)/(k+2) − log 2 = (1 − o(1)) L/(k+2),   (2.1)

because (k+1) log 2 = O(L/log L) and L/(k+2) ≥ L/(S+2) → ∞. Also
min_{k ≤ S} Y_k ≥ L^{4/3 − o(1)}: for k ≤ L/(log L)² the main term L/(k+2) is
≥ (log L)², and for larger k ≤ S one has log((k+1)!)/(k+2) ≥ log L − 2 log log L − 1
while L/(k+2) ≥ (1/3 − o(1)) log L.

Every composite u < x that has a witness falls in (at least) one of three classes.

*(a) Ω(u) ≥ S.* Then P⁻(u) ≤ x^{1/S} ≤ e^{(log L)/3} = L^{1/3}, so u has a witness
n < L^{1/3} (Lemma 1) and u | n!+1. Hence the number of such u is at most
Σ_{n ≤ L^{1/3}} τ(n!+1) ≤ Σ_{n ≤ L^{1/3}} (n!+1) ≤ exp(O(L^{1/3} log L)) = x^{o(1)}.

*(b) s = Ω(u) < S and m_k(u) < Y_k for some 1 ≤ k ≤ s − 1.* Then u ∈ G_k(Y_k). As
k − 1 < Y_k, Lemma 5 gives |G_k(Y_k)| ≤ Y_k (2Y_k)^{k+1}/(k+1)! = 2^{k+1} Y_k^{k+2}/(k+1)!
≤ x/L². Summing over k ≤ S: at most S x/L² = O(x/(L log L)) = o(x/L).

*(c) s = Ω(u) < S and m_k(u) ≥ Y_k for all 1 ≤ k ≤ s − 1.* In particular
P⁻(u) = m_{s−1}(u) ≥ Y_{s−1}. Non-squarefree u of this kind number at most
x/(min_k Y_k − 1) ≤ x/L^{4/3−o(1)} = o(x/L) (Lemma 6). For squarefree u with Ω(u) = s,
fix s₀ and split:

* s ≤ s₀ (finitely many s): by (2.1), log Y_{s−1}/log x → 1/(s+1); by Fact 7, the
  monotonicity of I_s and its continuity, the count is ≤ (I_s(1/(s+1)) + o(1)) x/L.
* s₀ < s < S: by Lemma 6 with z = Y_{s−1} (which tends to infinity uniformly), by (2.1)
  and by Mertens' theorem S(Y_{s−1}) = log(log √x / log Y_{s−1}) + o(1)
  ≤ log((s+1)/2) + o(1), uniformly in s < S, the count is at most
  (1+o(1)) (x/L) (s+1) (log((s+1)/2) + 1)^{s−1}/(s−1)!. This is the general term of a
  convergent series, so the total over s > s₀ is ≤ η(s₀) x/L with η(s₀) → 0.

Adding (a), (b), (c) and letting s₀ → ∞ gives limsup A(x) L/x ≤ Σ_{s≥2} I_s(1/(s+1)) = c₀.
For the elementary constant c₁, use Lemma 6 for every s (no Fact 7): the general term
(s+1)(log((s+1)/2) + o(1))^{s−1}/(s−1)! is dominated by a summable sequence, so by
dominated convergence the sum tends to c₁. ∎

**Remarks.**
1. With no further input this method cannot give o(x/log x): the "balanced" semiprimes
   pq with x^{1/3} < p < q < x^{2/3} (about (log 2) x/log x of them) escape Lemma 5,
   because nothing is known that prevents (p, q) from sharing a witness n < p. Beating
   x/log x needs information on how many prime factors n!+1 has in an interval, or
   average information on #{n < p : p | n!+1}.
2. The mechanism of Lemma 5: if u | n!+1 then u is a product of prime factors of n!+1,
   and n!+1 has at most n − 1 of them (Lemma 2), while n < P⁻(u). Small n therefore
   generate few u; large n force all prime factors of u to be large, i.e. u balanced.

## 3. Conditional results

**Proposition 3 [proved].**
(i) Suppose there are δ > 0 and arbitrarily large y with
N(y) := #{(p, q) primes : p < q ≤ y, q | (p−1)!+1} ≥ y^δ. Then A(x) ≥ x^{δ/2} for
arbitrarily large x; in particular "A(x) ≤ x^{o(1)}" is false.
(ii) Suppose the average equidistribution hypothesis

  (E)  N(y) ≥ (1 − o(1)) Σ_{q ≤ y} π(q−1)/(q−1)   (y → ∞)

(the right side is the count predicted if (p−1)! mod q were uniformly distributed over
the q−1 invertible classes). Then A(x) ≥ (4 − o(1)) √x/(log x)².

*Proof.* Each pair (p, q) with q | (p−1)!+1 gives u = pq, composite, with u | (p−1)!+1
(Corollary 4), and u < q² ≤ y². Distinct pairs give distinct u. So A(y²+1) ≥ N(y),
which gives (i). For (ii) take y = √x and use Σ_{q ≤ y} π(q−1)/(q−1) ~ Σ_{q≤y} 1/log q
~ y/(log y)² = 4√x/(log x)². ∎

By Corollary 4, N(y) = #{(d, q) : q ≤ y prime, q | D_d, q − d prime}. Data on N(y) is in
§5 (table "pairs (p, q) with q | (p−1)!+1").

## 4. Heuristic model [heuristic]

Model: for a prime q and n < q, the event q | n!+1 is certain for n = q−1 (Wilson),
impossible when 0 < n!+1 < q or when n = q−1−j with 1 ≤ j and 0 < |D_j| < q (Lemma 3),
and otherwise has probability 1/q, independently over pairs (n, q).

For primes p < q with pq < x the expected number of witnesses n < p of u = pq is

  1/q  (from n = p−1, where p | n!+1 surely)  +  (p − O(log x))/(pq)  (generic n).

Summing over p < q, pq < x:

  E₂(x) = Σ_{p<q, pq<x} (2/q)(1 + o(1)) = 2 · (8 + o(1)) √x/(log x)² = (16 + o(1)) √x/(log x)²,

since Σ_{q ≤ √x} π(q)/q ~ 4√x/(log x)² and Σ_{q > √x} π(x/q)/q ~ 4√x/(log x)².
Squares p² contribute O(log log x), and u with Ω(u) ≥ 3 have P⁻(u) ≤ x^{1/3}, giving
x^{1/3+o(1)}. Hence the model predicts

  A(x) ~ 16 √x/(log x)²,

with large secondary terms (the asymptotic Σ_{q≤y} 1/log q ~ y/(log y)² converges
slowly, e.g. the ratio is ≈ 1.3 at y = 10^4). §5 compares A(x) with the finite-x
prediction computed from exact prime sums.

## 5. Computation

See `RESEARCH.md` and `code/README` for details; summary:

* Algorithm (`code/sweep.c`, `code/combine.py`): by Lemma 1, if u < X is composite with
  witness n, then every prime q | u satisfies n < q and n < u/q < X/q (because
  u/q ≥ P⁻(u) > n), and q^e ‖ u implies q^e < X. So it suffices to find all pairs
  (n, q) with q prime, q | n!+1, n < min(q, X/q), together with the q-adic valuation of
  n!+1 when q² < X, and then rebuild all u from pairs sharing the same n. Cost:
  Σ_q min(q, X/q) ≈ 0.6 X modular multiplications.
* **Lemma C1 (exact floating point reduction) [proved].** Let q be prime, 1 ≤ f, n < q
  and p = f·n < 2^52 (an exact double). Let inv = fl(1/q) and t = fl(p·inv). Then
  ⌊t⌋ = ⌊p/q⌋, and fma(−⌊t⌋, q, p) = p mod q exactly.
  *Proof.* inv = (1+δ₁)/q, t = p·inv·(1+δ₂) with |δ_i| ≤ 2^{−53}, so
  |t − p/q| ≤ (p/q)(2^{−52} + 2^{−106}) < 1/q since p ≤ 2^52 − 1. As q ∤ p, p/q lies in
  [k + 1/q, k + 1 − 1/q] for k = ⌊p/q⌋, so k < t < k+1. The remainder p − kq ∈ [1, q−1]
  is exactly representable, so the fused multiply-add returns it exactly. ∎
  In `sweep.c` this applies to every q with q² ≥ X, because n ≤ (X−1)/q gives p < X ≤ 2^52.
  For q² < X the code works modulo q^a < X with an integer remainder and a
  double-precision quotient estimate that is within 1 of the truth, then corrects once;
  every such q passes a runtime Wilson check ((q−1)! ≡ −1 mod q), which certifies both
  the arithmetic and the primality of q.
* Verification: (1) `code/verify_sweep.c` is an independent implementation (own sieve,
  every n from 1, Montgomery integer arithmetic, no floating point); its pair lists are
  byte-identical to those of `sweep.c` for every X tested (§5 of RESEARCH.md);
  (2) `code/brute.c` decides membership directly from the definition for every
  composite u < X (using only Lemma 1); its output (u and all witnesses) is identical;
  (3) every u in the final table is re-verified with exact integer arithmetic
  (`code/check_table.py`); (4) the values certified by erdosproblemaday.com are reproduced.

Results are in `data/` (table of all u, counts on a grid, SHA-256 hashes).
