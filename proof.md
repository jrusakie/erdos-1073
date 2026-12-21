# Erdős Problem #1073: an upper bound A(x) ≤ (c + o(1)) x/log x with c = 0.59255…, exact values of A(x) up to 10^14, and the distribution of n! ≡ −1 (mod p)

Every statement is labelled **[proved]** (complete proof here), **[cited]** (published result,
reference given), **[heuristic]** (not a proof), **[computed]** (reproducible with `code/`,
see §5) or **[formal]** (checked by the Lean kernel, §6). The referee reports on the five
previous drafts are `notes/review_proof_1.md` to `notes/review_proof_5.md`; the working diary
is `RESEARCH.md`.

## 0. The question, prior work, and what is new

For x ≥ 1 let

  A(x) = #{ u < x : u composite, u | n!+1 for some integer n ≥ 0 }.

This is `Erdos1073.A` in google-deepmind/formal-conjectures
(`{u | u.Composite ∧ ∃ n, n ! + 1 ≡ 0 [MOD u] ∧ u < x}.ncard`). Erdős asked whether
A(x) ≤ x^{o(1)} (Problem F* of [HS02]; erdosproblems.com/1073; OEIS A256519).

A *witness* for u is an n with u | n!+1. For an integer u ≥ 2, P⁻(u) is its least prime
factor, Ω(u) (resp. ω(u)) the number of prime factors with (resp. without) multiplicity, τ(u)
the number of divisors. For a prime p let

  g(p) = #{1 ≤ n ≤ p−1 : p | n!+1}

(the function g of [HS02, Problems C and D]) and G(Y) = Σ_{p<Y} g(p). L = log x; all
logarithms are natural.

**Prior work** (literature survey: `notes/literature.md`).
* [HS02] (Hardy–Subbarao 2002) states the question; no bounds.
* The working report of erdosproblemaday.com (28 Jul 2026, AI-generated, status PARTIAL)
  claims A(x) ≤ (1+o(1)) x/loglog x and A(x) ≥ (1−o(1)) log x/(loglog x)², and certifies
  the values of A(x) up to 2·10^8.
* B. Jain's preprint [Ja26] (Zenodo, 12 Dec 2026, not peer reviewed, written with an AI
  system) proves A(x) ≪ x/√(log x · loglog x) and A(x) ≥ π(log x/loglog x) − 2, lists all
  29 985 composite u < 10^12 with their witnesses, and conjectures
  A(x) ~ (16+2√2) √x/(log x)² from a model with three deterministic families of witnesses
  (his Conjecture 5.2). He notes that his method cannot go below x/log x.
* OEIS A256519: b-files with all terms below 10^10 and with the first 10 000 terms (up to
  7.0·10^10); a pending edit (16 Dec 2026, not verified) gives counts up to 10^13.
* Factorials modulo p: for λ ≢ 0, the number of n in an interval of length N with
  n! ≡ λ (mod p) is O(N^{2/3}): Stewart's thesis [St76, Th. 7.5] for the whole range (as
  quoted in [St04]), [St04, Lemma 3] for intervals and λ = −1, [GLS04, Theorem 12] for
  intervals and all λ.
* Beeren, Harvey and Trudgian [BHT13] studied the companion congruence n! ≡ +1 (mod p), in
  the form (p−1)(p−2)⋯(p−r) ≡ −1. They proposed a probabilistic model built on the pairing
  structure of Lemma 3 below, conjectured the limiting distribution of the number of
  solutions (their Conjectures 1–3), and compared it with all primes below 10^8.

**What is new here.**
1. **Theorem 1 [proved]:** A(x) ≤ (c + o(1)) x/log x with
   c = Σ_{s≥2} I_s(3/(3s+2)) = 0.592551…. This improves [Ja26] by a factor ≍ √(log x/loglog x)
   and reaches the x/log x barrier of [Ja26, Remark 3.2]. With only the prime number theorem
   and Mertens' theorem (without the classical density result Fact 7), the same proof gives
   the constant 2.433326…. The new ingredient is Lemma 5, which counts the u through their
   least prime factor and a witness; it is combined with the O(p^{2/3}) bound for g(p)
   (Lemma 6). More generally G(Y) ≪ Y^{1+θ} gives a constant c(θ) with c(θ) → 0 as θ → 0,
   so G(Y) ≤ Y^{1+o(1)} would give A(x) = o(x/log x) (Remark 2.3.1).
2. **Computation [computed]:** the exact value of A(x) for all x ≤ 10^14, with the complete
   list of the 211 588 composite u < 10^14 that divide some n!+1, their witnesses and
   factorizations. Below 10^12 the list is identical to [Ja26] (same u, same witnesses), and
   up to 7.0·10^10 to the OEIS b-files; A(10^13) = 78 773 agrees with the pending OEIS edit.
   New: the complete list in (10^12, 10^13], an independent confirmation of A(10^13), and
   everything in (10^13, 10^14], for example A(10^14) = 211 588. §5 says which ranges are
   confirmed by which independent check.
3. **Heuristic [heuristic] and data [computed]:** by Lemma 3 the even witnesses of
   n! ≡ −1 (mod p) correspond bijectively to the even solutions of n! ≡ +1 (Remark 4.3), so
   the model of [BHT13] transfers to g(p): g(p) = 1 + B + 2·Pois(1/4) + Pois(1/2) in
   distribution, with B ~ Bernoulli(1/2) if p ≡ 3 (mod 4) and B = 0 if p ≡ 1 (mod 4). This is
   a conjectural answer to Hardy–Subbarao's Problems C and D. We test it against the exact
   values of g(p) for all 664 579 primes p < 10^7 (§4.3), and we test [Ja26, Conj. 5.2]: our
   finite-x version of his model, evaluated by exact enumeration, is within 1.72 % of A(x) on
   the grid {1, 2, 5}·10^k for 10^9 ≤ x ≤ 10^14, and within 0.45 % from 10^12 on (§4.2).
4. **Lean 4 / Mathlib [formal]:** Lemmas 1–3 and Corollary 4, the counting Lemma 5 and
   Lemma 6 (the two inputs of Step 1 of Theorem 1; Lemma 6 in the exact form J³ ≤ 27N²), a
   verified decision
   procedure, A(10^4) = 28 evaluated by the kernel, and 960 ≤ A(2·10^8) from 960
   kernel-checked certificates, all stated for `Erdos1073.A` of formal-conjectures (§6).

## 1. Elementary lemmas

**Lemma 1 (witnesses are small) [proved; formal].** If u | n!+1 and p | u is prime, then
p > n. Hence every witness n of a composite u satisfies n < P⁻(u) ≤ √u.

*Proof.* If p ≤ n then p | n!, so p | (n!+1) − n! = 1. ∎

**Lemma 2 (few prime factors) [proved; formal].** For n ≥ 2, Ω(n!+1) ≤ n − 1.

*Proof.* By Lemma 1 every prime factor is ≥ n+1, so (n+1)^{Ω(n!+1)} ≤ n!+1, and
n!+1 ≤ (n+1)^{n−1} for n ≥ 2: equality 3 = 3 at n = 2, and inductively
(n+1)!+1 ≤ (n+1)(n!+1) ≤ (n+1)^n ≤ (n+2)^n. ∎

If u ≥ 4 divides n!+1 then n ≥ 2, since 0!+1 = 1!+1 = 2.

**Lemma 3 (Wilson reflection) [proved; formal].** Let p be prime, 0 ≤ n ≤ p−1 and
j = p−1−n. Then n!·j! ≡ (−1)^{j+1} (mod p). Consequently

  p | n!+1  ⟺  j! ≡ (−1)^j (mod p)  ⟺  j = 0 or p | D_j,  where D_j = j! − (−1)^j.

*Proof.* (p−1)! = n!·∏_{i=n+1}^{p−1} i ≡ n!·∏_{k=1}^{j}(−k) = (−1)^j n! j! (mod p), and
(p−1)! ≡ −1 (Wilson). Since j! is invertible mod p, n! ≡ −1 ⟺ j! ≡ (−1)^j. ∎

Three consequences, used in §4 (also in [Ja26, Lemma 2.4] and, for n! ≡ +1, in
[BHT13, Lemma 1]):
* (n = p−1) p | (p−1)!+1 for every prime p (Wilson).
* (middle) For odd p and n = j = (p−1)/2: (n!)² ≡ (−1)^{(p+1)/2}. If p ≡ 1 (mod 4) then
  (n!)² ≡ −1, so p ∤ n!+1. If p ≡ 3 (mod 4) then n! ≡ ±1; by Mordell [Mo61] the sign is −1
  exactly when h(−p) ≡ 1 (mod 4) (p > 3).
* (pairs) For odd p: if n is odd and n! ≡ −1 then j! ≡ (−1)^j = −1; if n is even and
  n! ≡ −1 then j! ≡ +1. So the odd witnesses n ≠ (p−1)/2 come in pairs {n, p−1−n}, and of two
  distinct even indices n, p−1−n at most one is a witness. (For p ≡ 3 (mod 4) the middle index
  (p−1)/2 is odd and is its own partner.)

**Corollary 4 [proved; formal].** For primes p < q: pq | (p−1)!+1 ⟺ q | D_{q−p}. Every such pair
gives a member u = pq of the set counted by A, with witness p−1.

*Proof.* p | (p−1)!+1 by Wilson; apply Lemma 3 to q with n = p−1, j = q−p. ∎

D_1 = 2, D_2 = 1, D_3 = 7, D_4 = 23, D_5 = 11², D_6 = 719, D_7 = 71², D_8 = 23·1753.
Example: D_4 = 23 and 23 − 4 = 19 is prime, so 19·23 = 437 divides 18!+1 (437 is the
fourth term of A256519, after 25 = 5², 121 = 11², 169 = 13²).

## 2. Upper bound

### 2.1 Counting through the least prime factor

**Lemma 5 [proved; formal].** Let s ≥ 2 and Y ≥ 2. Let H_s(Y) be the number of composite u that
have a witness, with Ω(u) = s and P⁻(u) < Y. Then

  H_s(Y) ≤ Σ_{p < Y, p prime} g(p) · C(p+s−4, s−1).

No bound on the size of u is needed.

*Proof.* Fix such a u, let p = P⁻(u) and fix a witness n of u. By Lemma 1, n < p, and n ≥ 2
because u ≥ 4. Since p | n!+1, n is one of the g(p) integers counted by g(p). The other s−1
prime factors of u, with multiplicity, form a multiset of size s−1 of primes dividing n!+1.
By Lemma 2 at most n−1 ≤ p−2 primes divide n!+1, so there are at most
C((p−2)+(s−1)−1, s−1) = C(p+s−4, s−1) such multisets. Since u is p times the product of the
multiset, the map u ↦ (p, n, multiset) is injective. ∎

(For p = 2 the binomial coefficient is 0, correctly: no even composite has a witness. For
p = 3 the term is 1 although no such u exists; over-counting is harmless.)

With the trivial bound g(p) ≤ p−1, Lemma 5 gives H_s(Y) ≪_s Y^{s+1}, which leads to the
constant c(1) = 0.856163… (Remark 2.3.1). The improvement comes from:

**Lemma 6 (Stewart; Garaev–Luca–Shparlinski) [cited; proved here with the constant 3; formal].**
Let p be prime, λ ≢ 0 (mod p), and let I ⊆ [1, p−1] be a set of N ≥ 1 consecutive integers.
Then

  #{n ∈ I : n! ≡ λ (mod p)} ≤ 3 N^{2/3}.

In particular g(p) ≤ 3p^{2/3} and G(Y) ≤ 3Y^{5/3} for every prime p and every Y ≥ 2.

*Proof.* Let n₁ < … < n_J be the solutions in I and assume J ≥ 2. For 1 ≤ i < J let
g_i = n_{i+1} − n_i ≥ 1, so Σ g_i ≤ N − 1. If g_i = h then
n_{i+1}! = n_i!·(n_i+1)(n_i+2)⋯(n_i+h), and both factorials are ≡ λ ≢ 0, hence
(n_i+1)⋯(n_i+h) ≡ 1 (mod p). So n_i mod p is a root of the monic polynomial
F_h(X) = (X+1)⋯(X+h) − 1 ∈ F_p[X] of degree h. The n_i are distinct mod p, so at most h
indices i have g_i = h. Let H = ⌊N^{1/3}⌋ ≥ 1. At most Σ_{h≤H} h = H(H+1)/2 ≤
(N^{2/3} + N^{1/3})/2 indices have g_i ≤ H, and at most (N−1)/(H+1) < N^{2/3} have g_i > H.
Hence J ≤ 1 + (3N^{2/3} + N^{1/3})/2 ≤ 3N^{2/3}; the last step is
(3t/2 + 1)(t − 1) ≥ 0 for t = N^{1/3} ≥ 1. ∎

The argument is Stewart's: [St04] quotes [St76, Th. 7.5] as g(p) < (m+1)(m+2)/2 with
m = (3p)^{1/3}, about 1.04 p^{2/3}, and [St04, Lemma 3] and [GLS04, Theorem 12] give the
interval versions. The constant is irrelevant below; only the exponent 2/3 matters.
Computationally max_{p < 10^7} g(p) = 14 (§4.3).

*Formal version* [formal]. `lean/Erdos1073/Stewart.lean` proves, for every prime p, every
c ∈ Z/pZ and every interval [a, a+N) with a + N ≤ p, that the number J of its elements n with
n! ≡ c satisfies J³ ≤ 27N² (`card_factorial_eq_cube_le`), which is the inequality of Lemma 6;
the case c = −1, a = 0, N = p (`card_witnesses_cube_le`, which counts n ∈ [0, p)) gives
g(p)³ ≤ 27p² for odd p, and `g_cube_le` (`Lemma5.lean`) states it for g itself. The Lean proof uses
a slight variant of the counting above: for h ≥ 1 at most h solutions s have s + h also a
solution (`card_shift_le`, the same root count); a solution with another solution in
(s, s+H] is one of these for some h ≤ H; the remaining solutions are more than H apart, so
the intervals [s, s+H] are disjoint and there are at most (N+H)/(H+1) of them. With
H³ ≤ N < (H+1)³ this gives J ≤ H(H+1)/2 + (H+1)² ≤ 3H² for H ≥ 2, and J ≤ N handles N ≤ 27.

### 2.2 Density of integers without small prime factors

For s ≥ 1 and 0 < α ≤ 1 let N_s(x; α) = #{u ≤ x : Ω(u) = s, P⁻(u) ≥ x^α}. Define
I_1 ≡ 1 on (0, 1] and, for s ≥ 2 and 0 < α ≤ 1/s,

  I_s(α) = ∫_α^{1/s} I_{s−1}(t/(1−t)) dt/(t(1−t)) = ∫_{α/(1−α)}^{1/(s−1)} I_{s−1}(β) dβ/β.

For s ≥ 2, I_s is continuous and non-increasing on (0, 1/s] with I_s(1/s) = 0,
I_2(α) = log((1−α)/α) and I_3(α) = Li_2(r) + (log r)²/2 − π²/12 with r = α/(1−α).
(Σ_s I_s(α) = ω(1/α)/α with Buchstab's function ω; e.g. at α = 1/3 this is 1 + log 2.) For
α_s = 3/(3s+2), which is the value used in Theorem 1, α_s/(1−α_s) = α_{s−1}.

**Fact 7 (classical; upper-bound form) [proved, sketch with all steps].** For s ≥ 1 and every
compact K ⊂ (0, 1/s], uniformly for α ∈ K,

  N_s(x; α) ≤ (I_s(α) + o(1)) x/log x.

*Proof.* Induction on s. For s = 1, N_1(x; α) ≤ π(x) = (1+o(1)) x/log x. Let s ≥ 2 and first
fix α ∈ (0, 1/s]. Write u = p·v with p = P⁻(u); then x^α ≤ p ≤ x^{1/s}, Ω(v) = s−1,
P⁻(v) ≥ p and v ≤ y := x/p. With t = log p/log x we have p = y^β, β = t/(1−t) ∈
[α/(1−α), 1/(s−1)], a compact subset of (0, 1/(s−1)], and y ≥ x^{1−1/s} → ∞. By the induction
hypothesis (uniformity in β), for every ε > 0 and large x,

  N_s(x; α) ≤ Σ_{x^α ≤ p ≤ x^{1/s}} (I_{s−1}(t_p/(1−t_p)) + ε) · x/(p (1−t_p) log x).

The function t ↦ (I_{s−1}(t/(1−t)) + ε)/(1−t) is continuous and bounded on [α, 1/s].
By Mertens' theorem, Σ_{x^a ≤ p ≤ x^b} f(log p/log x)/p → ∫_a^b f(t) dt/t for continuous f.
So the sum is ≤ (I_s(α) + O(ε) + o(1)) x/log x. Uniformity on K follows from monotonicity in
α and continuity of I_s. Choose a finite grid α_0 < … < α_m covering K with
I_s(α_i) − I_s(α_{i+1}) < ε; for α ∈ [α_i, α_{i+1}], N_s(x; α) ≤ N_s(x; α_i). ∎

(Asymptotic equality also holds: it is the decomposition by Ω of the count Φ(x, x^α) of
integers free of prime factors below x^α, which leads to Buchstab's identity; see [Te15,
Ch. III.6]. Only the upper bound is used. The exact semiprime count is
Σ_p (π(x/p) − π(p) + 1); the difference with Σ_p π(x/p) is O(x/L²).)

**Lemma 8 (uniform crude bound) [proved, using the prime number theorem].** For every ε > 0
there is z₀(ε) such that for s ≥ 2 and z₀ ≤ z ≤ √x:

  #{u ≤ x : u squarefree, Ω(u) = s, P⁻(u) ≥ z} ≤ (1+ε) (x/log z) · S(z)^{s−1}/(s−1)!,
  #{u ≤ x : u not squarefree, P⁻(u) ≥ z} ≤ x/(z−1),

where S(z) = Σ_{z ≤ p ≤ √x} 1/p.

*Proof.* Write u = p₁⋯p_s with p₁ < … < p_s. Then p_{s−1}² < p_{s−1}p_s ≤ x, so
z ≤ p₁ < … < p_{s−1} < √x, and p_s ≤ y := x/(p₁⋯p_{s−1}) with y ≥ p_s ≥ z. By the prime
number theorem π(y) ≤ (1+ε) y/log y ≤ (1+ε) y/log z for y ≥ z ≥ z₀(ε). Summing over
increasing (s−1)-tuples, Σ ∏ 1/p_i ≤ S(z)^{s−1}/(s−1)!. A non-squarefree u with P⁻(u) ≥ z
is divisible by r² for some prime r ≥ z, and Σ_{m ≥ z} x/m² ≤ x/(z−1). ∎

### 2.3 The theorem

**Theorem 1 [proved].** As x → ∞,

  A(x) ≤ (c + o(1)) · x/log x,  c = Σ_{s≥2} I_s(3/(3s+2)) = 0.592551…

with I_2(3/8) = log(5/3) = 0.510826…, I_3(3/11) = 0.076201…, I_4(3/14) = 0.005306…,
I_5(3/17) = 0.000212…, I_6(3/20) = 0.0000055… (`code/constants.py`). Using Lemma 8 for every
s instead of Fact 7 (i.e. only the prime number theorem and Mertens' theorem), the same proof
gives the constant c_e = Σ_{s≥2} (s+2/3)·(log((3s+2)/6))^{s−1}/(s−1)! = 2.433326….

*Proof.* Let L = log x, S = ⌈3L/log L⌉ and, for 2 ≤ s ≤ S,

  Q_s = (s−1)!·x / (3·2^{s−1}·L²),   Y_s = ⌊Q_s^{1/(s+2/3)}⌋.

*Step 1 (counting bound).* If s ≤ Y then, by Lemmas 5 and 6,
C(p+s−4, s−1) ≤ (Y+s)^{s−1}/(s−1)! for p < Y and G(Y) ≤ 3Y^{5/3}, so

  H_s(Y) ≤ (Y+s)^{s−1} G(Y)/(s−1)! ≤ 3·2^{s−1} Y^{s+2/3}/(s−1)!.

With Y = Y_s (once s ≤ Y_s, Step 2) this gives H_s(Y_s) ≤ 3·2^{s−1}Q_s/(s−1)! = x/L².

*Step 2 (size of Y_s).* We have log Q_s = L − 2 log L − (s−1) log 2 − log 3 + log((s−1)!),
and (s−1) log 2 + log 3 + 2 log L = O(L/log L) for s ≤ S. Since ⌊y⌋ ≥ y/2 for y ≥ 1 (and
Q_s ≥ x/(6L²) ≥ 1),

  log Y_s ≥ ((1−o(1)) L + log((s−1)!))/(s + 2/3) − log 2,   uniformly for 2 ≤ s ≤ S.   (2.1)

As L/(s+2/3) ≥ L/(S+1) ≥ (1/3 − o(1)) log L → ∞, this gives
log Y_s ≥ (1−o(1)) L/(s+2/3) uniformly. Moreover min_{2≤s≤S} Y_s ≥ L^{4/3−o(1)}:
* for s ≤ L/(log L)², (2.1) gives log Y_s ≥ (1−o(1))(log L)²;
* for L/(log L)² < s ≤ S, log((s−1)!) ≥ (s−1)(log(s−1) − 1) gives
  log((s−1)!)/(s+2/3) ≥ log L − 2 log log L − 1 − o(1), while (1−o(1))L/(s+2/3) ≥
  (1/3 − o(1)) log L.

In particular s ≤ S ≤ Y_s for large x, as Step 1 requires. (Numerically "large" is very
large: min_{s≤S} Y_s/s is 0.73 at x = 10^50, 0.99 at x = 10^100 and 1.16 at x = 10^150.
This does not affect the asymptotic statement.)

*Step 3 (classes).* Every composite u < x with a witness falls into one of three classes.

(a) *Ω(u) ≥ S.* Then P⁻(u) < x^{1/S} ≤ e^{(log L)/3} = L^{1/3}, so u | n!+1 with a witness
n < L^{1/3} (Lemma 1). The number of such u is at most
Σ_{n < L^{1/3}} τ(n!+1) ≤ L^{1/3}(⌈L^{1/3}⌉!+1) = exp(O(L^{1/3} log L)) = x^{o(1)}.

(b) *s = Ω(u) < S and P⁻(u) < Y_s.* At most Σ_{s<S} H_s(Y_s) ≤ S x/L² = O(x/(L log L)).

(c) *s = Ω(u) < S and P⁻(u) ≥ Y_s.* Non-squarefree u: at most
x/(min_s Y_s − 1) = x/L^{4/3−o(1)} = o(x/L) (Lemma 8). Squarefree u: fix s₀ and split.
* *2 ≤ s ≤ s₀.* For each ε > 0, Step 2 gives Y_s ≥ x^{3/(3s+2) − ε} for large x. By Fact 7,
  the count is ≤ (I_s(3/(3s+2) − ε) + o(1)) x/L. Here 3/(3s+2) < 1/s, so letting ε → 0 and
  using continuity of I_s gives ≤ (I_s(3/(3s+2)) + o(1)) x/L.
* *s₀ < s < S.* Apply Lemma 8 with z = Y_s, which tends to infinity uniformly and is ≤ √x.
  By Step 2, x/log Y_s ≤ (1+o(1))(s+2/3) x/L. By Mertens' theorem,
  S(Y_s) = log(log √x/log Y_s) + o(1) ≤ log((3s+2)/6) + o(1), uniformly in s. So the count is
  ≤ 2 (x/L)(s+2/3)(log((3s+2)/6) + 1)^{s−1}/(s−1)! for large x. This is the general term of
  a convergent series, so the total over s > s₀ is ≤ η(s₀) x/L with η(s₀) → 0.

Adding (a), (b), (c): limsup_{x→∞} A(x) L/x ≤ Σ_{s=2}^{s₀} I_s(3/(3s+2)) + η(s₀) for every s₀.
Letting s₀ → ∞ gives c. For c_e, use the Lemma 8 bound for every s ≥ 2. The terms
(s+2/3)(log((3s+2)/6) + o(1))^{s−1}/(s−1)! are dominated by a summable sequence, and
dominated convergence gives c_e. ∎

**Remarks 2.3.**
1. *(An average hypothesis suffices.)* The proof uses g only in Step 1, through G(Y). If
   G(Y) ≤ C·Y^{1+θ} for some 0 < θ ≤ 1 and all large Y, the same proof with
   Q_s = (s−1)!·x/(C·2^{s−1}L²) and Y_s = ⌊Q_s^{1/(s+θ)}⌋ gives
   A(x) ≤ (c(θ) + o(1)) x/log x with c(θ) = Σ_{s≥2} I_s(1/(s+θ)): c(1) = 0.856163… (from the
   trivial bound g(p) ≤ p−1), c(2/3) = c (Lemma 6), c(1/2) = 0.454626…. Since
   I_s(1/(s+θ)) → I_s(1/s) = 0 as θ → 0, dominated by I_s(1/(s+1)) (summable because
   c(1) < ∞), c(θ) → 0; numerically c(θ) ≈ θ for small θ, because I_2(1/(2+θ)) = log(1+θ).
   **Hence G(Y) ≤ Y^{1+o(1)} would imply A(x) = o(x/log x).** A bound for almost all p would
   not suffice (a set of primes of density zero can dominate Σ g(p) p^{s−1}), but an average
   bound would. The model of §4.3 predicts G(Y) ~ (9/4) π(Y); the best average bound we know
   is G(Y) ≪ Y^{5/3}/log Y, from Lemma 6.
2. *(Barrier.)* With θ = 2/3 the semiprimes pq with x^{3/8} ≤ p < q contribute
   I_2(3/8) = log(5/3) of the constant, and nothing in the argument excludes them. Better
   single-prime information moves the threshold to x^{1/(2+θ)} (Remark 2.3.1). Even g(p) = O(1),
   however, gives only H_2(Y) ≪ Y²/log Y, hence Y_2 ≤ √x/(log x)^{O(1)}, and leaves the
   ≍ x·loglog x/(log x)² semiprimes pq with √x/(log x)^{O(1)} ≤ p < q; so this method cannot
   go below about x·loglog x/(log x)². A power saving needs information on the simultaneous
   condition n! ≡ −1 modulo p and modulo q [Ja26, Remark 3.2].
3. *(Only P⁻(u) matters.)* Lemma 5 counts u through P⁻(u). Splitting by the k largest prime
   factors, as in the first draft, gives nothing more: the extra conditions are implied by
   P⁻(u) ≥ Y_s.
4. *(Chebyshev instead of the PNT.)* Chebyshev's elementary argument gives
   π(y) ≤ (log 4 + o(1)) y/log y. Using it in Lemma 8 gives the constant
   (log 4)·c_e = 3.37331….

## 3. A remark on lower bounds

**Remark 3 [proved; data computed].** Let N(y) = #{(p, q) primes : p < q ≤ y,
q | (p−1)!+1}. By Corollary 4, each such pair gives a member pq < y² of the set counted by A,
and distinct pairs give distinct members, so A(y²) ≥ N(y). Hence if N(y) ≥ y^δ for some δ > 0
and arbitrarily large y, then A(x) ≥ x^{δ/2} for arbitrarily large x, and the answer to
Erdős's question is *no*. If (p−1)! mod q behaved like a random residue, the expected value
of N(y) would be Σ_{q≤y} π(q−1)/q ~ y/(log y)² (the same hypothesis over all pairs with
pq < x gives A(x) ≳ 8√x/(log x)², as noted in [Ja26]). The exact values (from the pair list
of §5 at X = 10^14) follow this prediction:

| y | 10^3 | 10^4 | 10^5 | 10^6 | 2·10^6 | 5·10^6 |
|---|---|---|---|---|---|---|
| N(y) | 33 | 169 | 1 085 | 6 772 | 12 125 | 26 299 |
| Σ_{q≤y} π(q−1)/q | 35.1 | 179.5 | 1 048.7 | 6 824.5 | 12 194.5 | 26 501.7 |
| ratio | 0.941 | 0.942 | 1.035 | 0.992 | 0.994 | 0.992 |

## 4. Heuristics

### 4.1 The model [heuristic; our version of the model of [Ja26, §5]]

For a prime p and 1 ≤ n ≤ p−1 the model sets P_p(n) = P(p | n!+1) as follows: 1 for
n = p−1; 1/2·[p ≡ 3 (mod 4)] for n = (p−1)/2; 1/p otherwise. It treats different primes as
independent, and gives p^e | n!+1 conditional probability p^{−(e−1)} given p | n!+1. A witness
of u satisfies n < P⁻(u) (Lemma 1) and n!+1 ≥ u, so the expected number of witnesses of u is

  W(u) = Σ_{n < P⁻(u), n!+1 ≥ u} Π_{p^e ‖ u} P_p(n)·p^{−(e−1)}.

For u = pq with p < q, and without the condition n!+1 ≥ u,

  W(p,q) = Σ_{n<p} P_p(n) P_q(n) = a(p)/q + [q ≤ 2p−3]·(1/p)·([q≡3 (4)]/2 − 1/q) − [q = 2p−1]/q,

with a(p) = 2 − 3/p + [p≡3 (4)]/2. The four families (generic n; n = p−1; n = (p−1)/2;
n = (q−1)/2 < p) contribute in the ratio 8 : 8 : 2 : (2√2−2) asymptotically, giving
[Ja26, Conj. 5.2]

  A(x) ~ (16 + 2√2) √x/(log x)²   (16 + 2√2 = 18.828…).

We re-derived the families and the constant independently; the first draft's constant 16
missed the two half-factorial families. The condition n!+1 ≥ u only affects the indices
with n! < x, of which there are O(log x/loglog x); index n changes the total by
O(log x/log(n+1)), so the condition changes it by O((log x/loglog x)²). Integers with
Ω(u) ≥ 3 contribute x^{1/3+o(1)}. Both effects are negligible asymptotically but noticeable
at finite x (§4.2).

**Relation to [Ja26].** The leading-order model (the four families and the constant) is
Jain's. His finite-x sum F(x) ([Ja26, §5], the formula before his Table 1) is garbled in the
text layer of the PDF; our reading is written out in the header of `code/jain_F.c`, and it
reproduces his Table 1 to the printed digit at x = 10^4, …, 10^9. It differs from our
E(x) = Σ_{u<x} W(u) in five conventions:
1. he uses 1/((p−1)(q−1)) for a generic n, 1/(q−1) for the Wilson family, and 1/(2(q−1)) and
   1/(2(p−1)) for the two half-factorial families, where we use 1/(pq), 1/q, 1/(2q) and 1/(2p);
2. his generic count R(p,q) counts every n < p with n!+1 ≥ pq, including n = p−1,
   n = (p−1)/2 and n = (q−1)/2, on top of the family terms; we count every index once;
3. he makes no correction for q ≡ 1 (mod 4), where n = (q−1)/2 is never a witness
   (((q−1)/2)!² ≡ −1 (mod q)); we set P_q((q−1)/2) = 0 there;
4. he omits Ω(u) ≥ 3, which we include with the rule p^{−(e−1)};
5. both sums impose n!+1 ≥ u (he does it through R(p,q) and indicator functions), except his
   term for n = (q−1)/2, which has no such condition. Since his sum runs over all primes, that
   term adds 1/2 for u = 6 and 1/8 for u = 35, neither of which can have a witness.

### 4.2 Finite-x comparison with the data [computed]

`code/model.c` computes the model's prediction E(x) = Σ_{u<x} W(u), over all composite
u < x coprime to 6, by exact enumeration: it enumerates every prime factor of u except the
largest and sums over the largest prime q with the prime sums Σ_{q≤t} 1/q. These come from a
sieve for t ≤ 10^8 and, beyond, from tables of Σ_{q≤⌊N/k⌋} 1/q (N = x−1 or N = n!+1) built
by the Lucy_Hedgehog recursion, the method of `code/prime_counts.c` with weight 1/q. So E(x)
is exact up to floating-point rounding. `code/model_check.py` compares every term with a
direct summation of W(u) over all u < x at x = 10^5 and 10^6. With the option `--deep` it
also compares them with `code/model_naive.c`, the same direct summation in C, at every grid
point up to 2·10^9, with the sieve limit 10^8 and with the limit lowered to 10^5, so that the
Lucy tables are used. All agree to the printed six decimals. Observed values are from §5;
`code/model_table.py` prints the tables of this section from `data/model_1e14.txt` and the
list of §5.

| x | E(x) | A(x) | A/E | E₂(x) (pq) | observed pq | ratio | E_{≥3}(x) | observed Ω ≥ 3 | ratio |
|---|---|---|---|---|---|---|---|---|---|
| 10^4 | 16.7 | 28 | 1.680 | 14.7 | 23 | 1.561 | 0.4 | 0 | 0 |
| 10^6 | 124.0 | 131 | 1.056 | 116.7 | 106 | 0.908 | 4.9 | 18 | 3.69 |
| 10^8 | 736.6 | 719 | 0.976 | 711.9 | 682 | 0.958 | 21.6 | 30 | 1.39 |
| 10^9 | 1 805.9 | 1 837 | 1.017 | 1 762.5 | 1 786 | 1.013 | 40.1 | 44 | 1.10 |
| 10^10 | 4 509.1 | 4 562 | 1.012 | 4 434.0 | 4 483 | 1.011 | 71.6 | 72 | 1.01 |
| 10^11 | 11 489.8 | 11 602 | 1.010 | 11 361.2 | 11 469 | 1.009 | 124.8 | 126 | 1.01 |
| 10^12 | 29 851.2 | 29 985 | 1.004 | 29 632.6 | 29 758 | 1.004 | 214.6 | 220 | 1.03 |
| 10^13 | 78 911.6 | 78 773 | 0.998 | 78 540.6 | 78 370 | 0.998 | 366.9 | 396 | 1.08 |
| 10^14 | 211 758.9 | 211 588 | 0.999 | 211 127.1 | 210 892 | 0.999 | 627.5 | 689 | 1.10 |

On the full grid {1, 2, 5}·10^k with 10^9 ≤ x ≤ 10^14 (16 points), |A/E − 1| is at most
1.72 % (at x = 10^9), at most 0.98 % from 10^11 on and at most 0.45 % from 10^12 on; at the
powers of ten from 10^9 it is 1.72, 1.17, 0.98, 0.45, 0.18 and 0.08 %. The observed products
pq are 0.994–1.013 times E₂ on this grid. The members with Ω(u) ≥ 3 are 0.93–1.10 times
E_{≥3} = E₃ + E₄ + E₅ + E_{≥6}; from 2·10^12 on the ratio is 1.05–1.10. At 10^14 the excess
is 2.5 Poisson standard deviations (689 against 627.5; by Ω, 648 against 599.9 for Ω = 3 and
41 against 27.6 for Ω ≥ 4), and on the disjoint range [10^12, 10^14) it is 2.8 (469 against
412.9). We leave its origin open: a fluctuation, the rule p^{−(e−1)} for prime powers, or
dependence between the conditions for three or more primes.

*The condition n!+1 ≥ u.* Without it the sum (E⁰ below; the version of our previous draft)
is larger by T(x) = E⁰(x) − E(x):

| x | 10^9 | 10^10 | 10^11 | 10^12 | 10^13 | 10^14 |
|---|---|---|---|---|---|---|
| T(x) | 40.3 | 49.2 | 58.6 | 68.4 | 78.7 | 89.8 |
| T/E⁰ | 2.18 % | 1.08 % | 0.51 % | 0.23 % | 0.10 % | 0.04 % |
| part of T with Ω(u) ≥ 3 | 18.8 | 24.4 | 30.4 | 36.9 | 43.9 | 51.6 |

E⁰ is within 1.48 % of A on the same grid, and closer to A than E at 10 of the 16 points
(0.50 % against 1.72 % at 10^9, 0.08 % against 1.17 % at 10^10): there, its impossible Ω = 2
part happens to fill the excess of observed products pq. The data do not separate the two
models. The totals cannot, since T(x) is below √E(x), one Poisson standard deviation, at
every grid point. The counts with Ω(u) ≥ 3 point both ways: at 10^9 and 10^10 the observed
44 and 72 are 1.9 and 2.4 standard deviations below E⁰'s part (58.9 and 95.9) and close to
E's (40.1 and 71.6), but at 10^14 the observed 689 is 0.4 standard deviations above E⁰'s part
(679.1) and 2.5 above E's. We use E because the terms it drops cannot occur: by Lemma 1 the
only member divisible by 5 is 25 (a witness of u = 5m is at most 4, so u ≤ 4!+1 = 25), yet
E⁰ gives every u = 5m a positive weight.

*Comparison with [Ja26].* With n!+1 ≥ u on both sides, our Ω = 2 part E₂ + E_sq is
1 765.8, 4 437.6, 11 365.0 and 29 636.6 at x = 10^9, …, 10^12. Jain's F(x) is 1 771.4,
4 443.8, 11 371.8 and 29 643.9 [Ja26, Table 1], higher by 0.32, 0.14, 0.06 and 0.02 %. Of the
offset (5.6 units at 10^9, 6.2 at 10^10), the untruncated term of convention 5 contributes
0.625 (`code/jain_F.c`) and conventions 1–3 the rest, 5.0 and 5.6 units; each of them changes
the weight of a pair by O(1/(pq)). At 10^11 and 10^12 his values also include his Mertens
approximation for q > 5·10^9. [Ja26] also reports an earlier evaluation without the
truncation conditions; it is not specified enough to compare.

The asymptotic formula itself is still far off at this height: (16+2√2)√x/(log x)² is about
181 200 at x = 10^14, 14 % below A(10^14); the finite sums capture the secondary terms.
At x = 10^14 the 211 588 members are 210 892 products pq of two distinct primes, 7 squares
(5², 11², 13², 47², 71², 563², 613², all below 10^6), 648 with Ω = 3 and 41 with Ω ≥ 4. No
u < 10^14 has two witnesses.

### 4.3 The distribution of g(p) [heuristic + computed; the model of [BHT13] transferred to g(p)]

Hardy and Subbarao [HS02] asked (Problem C) whether limsup g(p) = ∞, suggesting
"perhaps g(p) → ∞ for almost all p", and (Problem D) whether the densities
e_k = dens{p : g(p) = k} exist with Σ e_k = 1.

Beeren, Harvey and Trudgian [BHT13] count the nontrivial solutions 2 ≤ r ≤ p−3 of
(p−1)(p−2)⋯(p−r) ≡ −1 (mod p). Since (p−1)⋯(p−r) ≡ −1/(p−1−r)!, these are the
n = p−1−r ∈ [2, p−3] with n! ≡ +1 (mod p); let N⁺(p) be their number.

**Remark 4.3 (the two counts) [proved].** Let p ≥ 5 be prime and m = (p−1)/2. Outside
[2, p−3] the only witness is n = p−1 (Wilson): 0! = 1! = 1 and (p−2)! ≡ 1, so the indices 0,
1 and p−2 are trivial solutions of n! ≡ +1, which N⁺ excludes, and hold no witness. All counts
below are over [2, p−3]. The map n ↦ p−1−n preserves [2, p−3] and parity (p−1 is even), and
its only fixed point is m. By Lemma 3 it maps the even witnesses n ≠ m bijectively onto the
even n ≠ m with n! ≡ +1 (j! ≡ (−1)^j = +1 for even j). The odd indices n ≠ m form pairs
{n, p−1−n} for both congruences (both solutions or neither). If p ≡ 3 (mod 4), m satisfies
m! ≡ ±1, so it is a solution of exactly one of the two congruences; if p ≡ 1 (mod 4), of
neither. Hence, deterministically,

  g(p) = 1 + E(p) + 2·O⁻(p) + B⁻(p),   N⁺(p) = E(p) + 2·O⁺(p) + B⁺(p),

where E(p) is the common number of even solutions n ≠ m, O^∓(p) are the numbers of odd pairs
of solutions of n! ≡ ∓1, B^∓(p) = [m! ≡ ∓1 (mod p)], and B⁻(p) + B⁺(p) = [p ≡ 3 (mod 4)].
(Checked numerically, every case
of this proof and both identities, for all 41 536 primes 5 ≤ p ≤ 5·10^5 by
`code/check_remark43.c`, which computes n! mod p directly; its values of g(p) agree with the
pair list of §5.)

**The model.** Following [BHT13], treat each odd pair as containing two solutions with
probability 1/p, each even pair {n, p−1−n} as containing one witness with probability 2/p
(the two events n! ≡ −1 and (p−1−n)! ≡ −1 exclude each other), and the middle index as a
witness with probability 1/2 when p ≡ 3 (mod 4) ([BHT13, Conjecture 1]). There are ≈ p/4
pairs of each parity, so

  g(p) = 1 + B + 2·Pois(1/4) + Pois(1/2),  B ~ Bernoulli(1/2) if p ≡ 3 (mod 4), B = 0 if p ≡ 1 (mod 4),

with independent summands. By Remark 4.3, g(p) − 1 and N⁺(p) have the same law under the
model; mixed over the two classes it is [BHT13, Conjecture 3]. In particular
e_1 = (3/4)e^{−3/4} = 0.354275… and e_2 = (5/8)e^{−3/4} = 0.295229… are BHT's predicted
proportions of primes with N⁺(p) = 0 and 1 ([BHT13, Conjectures 2 and 3]; their Table 1 has
0.3542711 and 0.2952796 observed for p < 10^8). The means are 2 and 5/2
in the two classes, i.e. G(Y) ~ (9/4) π(Y). So the model predicts a positive answer to
Problem D with explicit e_k; on Problem C it predicts limsup g(p) = ∞ (Poisson tails) but
**not** g(p) → ∞ for almost all p: g(p) stays bounded in distribution, and about 35 % of
primes have g(p) = 1, i.e. only Wilson's witness.

**The data [computed].** For every prime q ≤ √X the sweep of §5 lists all n < q with
q | n!+1, so the run at X = 10^14 gives g(p) exactly for all 664 579 primes p < 10^7.

| g(p) | p ≡ 1 (4): observed | model | p ≡ 3 (4): observed | model |
|---|---|---|---|---|
| 1 | 0.47175 | 0.47237 | 0.23641 | 0.23618 |
| 2 | 0.23572 | 0.23618 | 0.35542 | 0.35427 |
| 3 | 0.17827 | 0.17714 | 0.20693 | 0.20666 |
| 4 | 0.06915 | 0.06889 | 0.12209 | 0.12301 |
| 5 | 0.03013 | 0.03075 | 0.04930 | 0.04982 |
| 6 | 0.01021 | 0.00996 | 0.02020 | 0.02036 |
| 7 | 0.00347 | 0.00339 | 0.00666 | 0.00668 |
| ≥ 8 | 0.00131 | 0.00132 | 0.00299 | 0.00301 |
| primes 5 ≤ p < 10^7 | 332 180 | | 332 397 | |
| mean g(p) | 2.0018 | 2 | 2.4957 | 2.5 |
| max g(p) | 14 (p = 2 374 649) | | 12 (four primes, the first p = 1 089 427) | |

For p ≡ 3 (mod 4) the middle index is a witness for 166 128 of the 332 397 primes
(0.49979; model 1/2; [BHT13, Table 2] report 0.5000345 for the complementary event over
p < 10^10). The data reproduce [BHT13, Table 2] exactly up to 10^7: the primes p ≡ 3 (mod 4)
below 10^4, 10^5, 10^6 and 10^7 (p = 3 included), and those among them with
((p−1)/2)! ≡ +1, number 619/310, 4 808/2 418, 39 322/19 704 and 332 398/166 270. Also,
429 of the 1 229 primes below 10^4 have N⁺(p) = 0, as stated in [BHT13].

Goodness of fit: χ² over the bins g = 1, …, 7 and g ≥ 8 (7 degrees of freedom, no fitted
parameter).

| range of p | p ≡ 1 (4): χ² (p-value) | p ≡ 3 (4): χ² (p-value) |
|---|---|---|
| 5 ≤ p ≤ 10^5 | 4.19 (0.76) | 0.95 (0.996) |
| 10^5 < p ≤ 10^6 | 7.24 (0.40) | 5.63 (0.58) |
| 10^6 < p ≤ 3.16·10^6 | 21.31 (0.003) | 5.22 (0.63) |
| 3.16·10^6 < p < 10^7 | 7.64 (0.37) | 9.07 (0.25) |
| all 5 ≤ p < 10^7 | 10.08 (0.18) | 6.01 (0.54) |

The class p ≡ 1 (mod 4) shows a deviation of 2–3σ in the range (10^6, 3.16·10^6] (largest
bins: z = −2.1 at g = 5, +2.7 at g = 6), reproduced by an independent implementation.
Its p-value 0.003 is the smallest of eight from disjoint subsamples (four ranges, two
classes); Bonferroni's correction makes it 0.027, still below 0.05. We read it as a
fluctuation because it does not persist in (3.16·10^6, 10^7), where the sample is three times
larger, and the pooled p-value is 0.18; but its origin is not established. [BHT13, Table 1] report a close fit of
the companion count N⁺(p) for all primes below 10^8.

(`code/pairstats.py` also checks on the data the structural facts of Lemma 3: Wilson's
witness is present for every odd p, odd witnesses come in pairs, no even pair contains two
witnesses, and p ≡ 1 (mod 4) never has the middle witness. There are 0 violations among the
664 578 odd primes below 10^7.)

## 5. Computation

* **Algorithm** (`code/sweep.c`, `code/combine.py`). By Lemma 1, if u < X is composite with
  witness n, then every prime q | u satisfies n < q and n < u/q < X/q (because
  u/q ≥ P⁻(u) > n), and q^e ‖ u implies q^e < X. So it suffices to find all pairs (n, q)
  with q prime, q | n!+1, n < min(q, X/q), together with the q-adic valuation of n!+1 when
  q² < X, and then rebuild all u from pairs sharing the same n (stage 2). The same reduction
  is [Ja26, Lemma 4.1]. The number of pairs (n, q) to test is
  Σ_q min(q−1, (X−1)/q) = (log 2 + o(1)) X, about 0.71 X at X = 10^13 (exactly
  7 129 867 533 280, by `code/prime_counts.c`), as in [Ja26, §4].
  `sweep.c` saves part of this with a sound shortcut: q | n!+1 forces n!+1 ≥ q, so for each q
  the loop starts at n₀(q) = min{n ≥ 1 : n!+1 ≥ q}, and primes q with n₀(q) > (X−1)/q are
  never needed (at X = 10^13 the primes stop at (X−1)/15). It performed 5.938·10^12 modular
  multiplications at X = 10^13 and 5.995·10^13 at X = 10^14.
* **Lemma C1 (exact floating-point reduction) [proved].** Let q be prime, 1 ≤ f, n < q and
  p = f·n ≤ 2^52 − 1 (an exact double). Let inv = fl(1/q) and t = fl(p·inv). Then
  ⌊t⌋ = ⌊p/q⌋, and fma(−⌊t⌋, q, p) = p mod q exactly.
  *Proof.* inv = (1+δ₁)/q and t = p·inv·(1+δ₂) with |δ_i| ≤ 2^{−53}, so
  |t − p/q| ≤ (p/q)(2^{−52} + 2^{−106}) < 1/q since p ≤ 2^52 − 1. As q ∤ p, p/q lies in
  [k + 1/q, k + 1 − 1/q] for k = ⌊p/q⌋, so k < t < k+1. The remainder p − kq ∈ [1, q−1] is
  exactly representable, so the fused multiply-add returns it exactly. ∎
  In `sweep.c` this applies to every q with q² ≥ X: n ≤ (X−1)/q gives p < X ≤ 2^52.
  The hypothesis is sharp: for p = 8 467 974 491 575 991 ∈ (2^52, 2^53) and q = 14 437,
  ⌊t⌋ = 586 546 685 016 but ⌊p/q⌋ = 586 546 685 015.
* **Small primes (q² < X).** The code works modulo M = q^a < X ≤ 2^52 with
  f, n < M and n < q ≤ 2^26. The product f·n is computed exactly mod 2^64. The quotient
  estimate fl(fl(f·n)·fl(1/M)) has relative error ≤ 3·2^{−53}(1+o(1)), and the true quotient
  k = ⌊fn/M⌋ is < n ≤ 2^26, so the absolute error is < 2^{−25}. Hence the truncated estimate
  lies in {k−1, k, k+1}, the signed remainder lies in [−M, 2M), and one correction step in each
  direction gives the exact residue. Divisibility of f+1 by q is tested exactly with the
  inverse of q mod 2^64. Every small q also passes the check (q−1)! ≡ −1 (mod q). This is a
  consistency check of the residues mod q (and of the primality of q), not a proof.
* **Verification.**
  1. `code/verify_sweep.c` is a separate implementation of stage 1 whose output is compared
     line by line with that of `sweep.c`. It tests every prime q ≤ (X−1)/2 and every n from 1
     (no shortcut n₀(q)), with integer Montgomery arithmetic only (no floating point), and its
     own segmented sieve, which checks that its blocks cover every odd number exactly once and
     reports the number of primes processed. That number must be π((X−1)/2) − 1, which
     `code/prime_counts.c` computes independently by Lucy_Hedgehog's method: 26 355 866,
     234 954 222, 2 119 654 577, 19 308 136 141, 177 291 661 648 and 1 638 923 764 566 for
     X = 10^9, …, 10^14; the counts it reported are exactly these. (Its version 1, a slow
     reference version, was rewritten for speed; an intermediate version had an off-by-one
     error at block boundaries that processed some primes twice, and was caught because its
     pair list differed from `sweep.c` at 10^12. Version 1 and the final version both give
     pair lists identical to `sweep.c` at 10^12; version 1 did not report prime counts.)
  2. `code/brute.c` decides membership from the definition, for every composite u < X, using
     only Lemma 1 (and n!+1 ≥ u).
  3. `code/check_table.c` re-verifies every u of the final table with exact 128-bit integer
     arithmetic: u is composite (its factorization multiplies to u and every factor is prime,
     by a deterministic Miller–Rabin test) and n!+1 ≡ 0 (mod u) for the listed witness n, with
     n < P⁻(u). This certifies membership but not completeness.
  4. External: the values certified by erdosproblemaday.com (x ≤ 2·10^8, and the structure its
     report gives for the 960 members: 922 squarefree semiprimes, exactly eight that are not
     squarefree, one witness each, 241 of them in [10^8, 2·10^8)), the two OEIS
     b-files (4 562 terms below 10^10; 10 000 terms up to 7.0·10^10) and [Ja26] (all
     u < 10^12 and their witnesses) are reproduced exactly; A(10^13) agrees with the pending
     OEIS edit. In [Ja26] the second program covered (10^10, 10^12] only for prime factors
     below 3.55·10^8, so 39 terms of that range, and its completeness, rest on one program
     [Ja26, §4]. Here two independent implementations of stage 1 agree exactly at 10^12 (and
     beyond), which closes that gap.

  | X | pairs (n, q) | A(X) | independent stage 1 | brute force | every u certified |
  |---|---|---|---|---|---|
  | 10^9 | 10 738 | 1 837 | identical | identical | — |
  | 10^10 | 30 529 | 4 562 | identical | identical | — |
  | 10^11 | 87 506 | 11 602 | identical | — | — |
  | 10^12 | 251 637 | 29 985 | identical | — | — |
  | 10^13 | 732 657 | 78 773 | identical | — | all 78 773 |
  | 10^14 | 2 144 567 | 211 588 | identical | — | all 211 588 |

  ("Identical": the two pair lists, data lines only, have the same SHA-256, and the verifier's
  prime count is π((X−1)/2) − 1; every run, including the superseded ones, is in
  `data/verification.log`.
  The brute force also agrees at X = 10^6, 10^8 and 2·10^8. [Ja26] reports 251 638
  incidences at 10^12; his procedure also records q = 2 with n = 1, which `sweep.c` skips
  because every member is odd: 2 | u would force a witness n < 2, hence u | 2.)
* **Results.** `data/list_X.txt` contains, for X = 10^12, 10^13 and 10^14, the complete list
  of u < X (u, its witnesses, its factorization); `data/counts_X.txt` gives A(x) on the grid
  x ∈ {1, 1.5, 2, 3, 5, 7}·10^k. SHA-256 hashes are in `data/SHA256SUMS`.

  | x | 10 | 10^2 | 10^3 | 10^4 | 10^5 | 10^6 | 10^7 |
  |---|---|---|---|---|---|---|---|
  | A(x) | 0 | 1 | 7 | 28 | 60 | 131 | 290 |

  | x | 10^8 | 2·10^8 | 10^9 | 10^10 | 10^11 | 10^12 | 10^13 | 10^14 |
  |---|---|---|---|---|---|---|---|---|
  | A(x) | 719 | 960 | 1 837 | 4 562 | 11 602 | 29 985 | 78 773 | 211 588 |

## 6. Lean 4 formalization [formal]

`lean/` is a Lake project with Lean v4.34.1 and Mathlib v4.34.1 (the versions used by
formal-conjectures). `Erdos1073/Defs.lean` contains the definitions of `Nat.Composite` and
`Erdos1073.A` exactly as in formal-conjectures (`FormalConjectures/ErdosProblems/1073.lean`);
`code/check_lean_defs.sh` compares them line by line with the upstream main branch.

| File | Content |
|---|---|
| `Basic.lean` | Lemma 1 (`lt_of_prime_dvd_factorial_add_one`, `witness_lt_minFac`, `witness_mul_self_lt`); Lemma 3 (`factorial_mul_factorial_reflect`, `prime_dvd_factorial_add_one_iff`); the middle index (`middle_factorial_sq`, `not_dvd_middle_of_mod_four_eq_one`); odd pairs (`reflect_odd`). |
| `Elementary.lean` | Lemma 2 (`cardFactors_factorial_add_one_le`, with `factorial_add_one_le_pow`) and Corollary 4 (`mul_dvd_factorial_add_one_iff`, stated with D_{q−p} = (q−p)! − (−1)^{q−p} in ℤ). |
| `Lemma5.lean` | Lemma 5 (`H_finite_and_ncard_le`: the set of composite u with a witness, Ω(u) = s ≥ 2 and P⁻(u) < Y is finite and has at most Σ_{p<Y} g(p)·C(p+s−4, s−1) elements, with g exactly as in §0; `card_le_sum_g_choose`, the same for finite subsets); the count of multisets (`card_finset_sym`); g(p)³ ≤ 27p² (`g_cube_le`). |
| `Stewart.lean` | Lemma 6 in the exact form J³ ≤ 27N² for every residue and every interval [a, a+N) with a + N ≤ p (`card_factorial_eq_cube_le`), its root-counting step (`card_shift_le`), and g(p)³ ≤ 27p² (`card_witnesses_cube_le`). |
| `Decide.lean` | A decision procedure `memB` (trial division for P⁻(u), then a loop testing u ∣ n!+1 for n < P⁻(u)), proved correct (`memB_iff`), and `A_eq_card`: A x is the cardinality of a decidable finite set. |
| `Count.lean` | `A_10000 : A 10000 = 28`, by kernel evaluation of `memB` on all u < 10^4. |
| `Cert.lean` | A certificate checker `certOK` for triples (u, n, d): 1 < d < u, d ∣ u, and n! + 1 ≡ 0 (mod u) computed modulo u; it is proved sound, and `card_le_A` shows that a strictly increasing list of valid certificates below x has length ≤ A x. |
| `Table.lean` | 960 certificates (u, witness, P⁻(u)) generated from our list (`code/gen_lean_table.py`), checked by the kernel; `A_ge_cert2e8 : 960 ≤ A 200000000`. |

All computations are done by the kernel (`decide +kernel`); `native_decide` and `sorry` are
not used. `lean/CheckAxioms.lean` prints the axioms of the main theorems above (21; the
auxiliary ones enter through them): only `propext`,
`Classical.choice` and `Quot.sound`. A full build takes about 10 minutes on one core
(`Table.lean` 381 s, `Count.lean` 46 s, the other files under a minute each). With the computation of §5, which gives
A(2·10^8) = 960 (the value certified by erdosproblemaday.com), the lower bound is formal and
the upper bound rests on §5.

Not formalized: Fact 7, Lemma 8 and Theorem 1 itself. Mathlib v4.34.1 contains Chebyshev's
bounds for θ and π (`Mathlib/NumberTheory/Chebyshev.lean`) but neither the prime number
theorem nor Mertens' theorems, which Fact 7, Lemma 8 and Steps 2–3 of the proof use. The
inputs of Theorem 1 that are specific to factorials, Lemmas 1, 2, 5 and 6, are all formal;
what remains is the classical density estimate and the asymptotic bookkeeping.

## References

* [BHT13] J. Beeren, D. Harvey, T. Trudgian, *An incomplete variant of Wilson's congruence*,
  arXiv:1310.2691 (2013).
* [GLS04] M. Z. Garaev, F. Luca, I. E. Shparlinski, *Character sums and congruences with n!*,
  Trans. Amer. Math. Soc. 356 (2004), 5089–5102 (arXiv:math/0403422), Theorem 12.
* [HS02] G. E. Hardy, M. V. Subbarao, *A modified problem of Pillai and some related
  questions*, Amer. Math. Monthly 109 (2002), 554–559.
* [Ja26] B. Jain, *Composite divisors of n!+1: elementary bounds, a complete list up to 10^12,
  and a heuristic for Erdős Problem #1073*, preprint, Zenodo, doi:10.5281/zenodo.25141004
  (12 Dec 2026); data: github.com/BhavJain07/open-problems-results.
* [Mo61] L. J. Mordell, *The congruence ((p−1)/2)! ≡ ±1 (mod p)*, Amer. Math. Monthly 68
  (1961), 145–146.
* [St76] C. L. Stewart, PhD thesis, University of Cambridge (1976), Theorem 7.5, as quoted in
  [St04].
* [St04] C. L. Stewart, *On the greatest and least prime factors of n!+1, II*, Publ. Math.
  Debrecen 65 (2004), 461–480.
* [Te15] G. Tenenbaum, *Introduction to Analytic and Probabilistic Number Theory*, 3rd ed.,
  Graduate Studies in Mathematics 163, Amer. Math. Soc., 2015.
* erdosproblemaday.com/report/1073 (working report, 28 Jul 2026); OEIS A256519;
  google-deepmind/formal-conjectures, `FormalConjectures/ErdosProblems/1073.lean`.
