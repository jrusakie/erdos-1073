import Erdos1073.Elementary
import Erdos1073.Stewart
import Mathlib.Data.Sym.Card

/-!
# Lemma 5 of proof.md (counting through the least prime factor)

Let `g(p) = #{1 ≤ n ≤ p - 1 : p ∣ n ! + 1}`. Lemma 5 says that, for `s ≥ 2`, the number `H_s(Y)` of
composite `u` that have a witness, with `Ω(u) = s` and least prime factor `< Y`, satisfies

  `H_s(Y) ≤ ∑_{p < Y prime} g(p) * C(p + s - 4, s - 1)`.

`card_le_sum_g_choose` proves this bound for every finite set of such `u`; hence the set of all
such `u` is finite and has at most that many elements.

Proof (as in proof.md): send `u` to `(p, n, M)` where `p` is the least prime factor of `u`, `n`
a witness and `M` the multiset of the prime factors of `u / p`. The map is injective since
`u = p * ∏ M`. Here `2 ≤ n < p` and `p ∣ n ! + 1` (Lemma 1), so `n` is one of at most `g(p)`
values, and `M` is a multiset of `s - 1` primes dividing `n ! + 1`, of which there are at most
`n - 1 ≤ p - 2` (Lemma 2); there are at most `C(p + s - 4, s - 1)` such multisets.
-/

open Nat ArithmeticFunction

namespace Erdos1073

/-- `g(p) = #{1 ≤ n ≤ p - 1 : p ∣ n ! + 1}`, the number of witnesses of `p` (as in proof.md). -/
def g (p : ℕ) : ℕ := ((Finset.Ico 1 p).filter (fun n => p ∣ n ! + 1)).card

/-- Lemma 6 for `g`: `g(p) ^ 3 ≤ 27 * p ^ 2`, i.e. `g(p) ≤ 3 p^{2/3}`. -/
theorem g_cube_le (p : ℕ) [Fact p.Prime] : g p ^ 3 ≤ 27 * p ^ 2 := by
  refine le_trans (Nat.pow_le_pow_left (Finset.card_le_card ?_) 3) (card_witnesses_cube_le p)
  intro n hn
  rw [Finset.mem_filter, Finset.mem_Ico] at hn
  rw [Finset.mem_filter, Finset.mem_range]
  exact ⟨hn.1.2, hn.2⟩

/-- The number of multisets of size `k` with elements in a finite set `F` is
`multichoose #F k = C(#F + k - 1, k)`. -/
theorem card_finset_sym (F : Finset ℕ) (k : ℕ) : (F.sym k).card = F.card.multichoose k := by
  classical
  have h1 := Finset.sym_map (n := k) (Function.Embedding.subtype (· ∈ F))
    (Finset.univ : Finset F)
  have h2 : (Finset.univ : Finset F).map (Function.Embedding.subtype (· ∈ F)) = F := by
    rw [Finset.univ_eq_attach, Finset.attach_map_val]
  rw [h2] at h1
  rw [h1, Finset.card_map, Finset.sym_univ, Finset.card_univ, Sym.card_sym_eq_multichoose,
    Fintype.card_coe]

/-- A witness of a composite number is at least `2` (as `0 ! + 1 = 1 ! + 1 = 2`). -/
theorem two_le_witness {u n : ℕ} (hu : u.Composite) (h : n ! + 1 ≡ 0 [MOD u]) : 2 ≤ n := by
  by_contra hn
  have h1 : n ! = 1 := Nat.factorial_eq_one.mpr (by omega)
  have hd : u ∣ 2 := by
    have := Nat.modEq_zero_iff_dvd.1 h
    rwa [h1] at this
  have hle := Nat.le_of_dvd (by norm_num) hd
  have h2 : u = 2 := by have := hu.1; omega
  exact hu.2 (h2 ▸ Nat.prime_two)

/-- The witnesses `n ∈ [2, p)` of `p`. -/
def wits (p : ℕ) : Finset ℕ := (Finset.Ico 2 p).filter (fun n => p ∣ n ! + 1)

theorem mem_wits {p n : ℕ} : n ∈ wits p ↔ (2 ≤ n ∧ n < p) ∧ p ∣ n ! + 1 := by
  rw [wits, Finset.mem_filter, Finset.mem_Ico]

/-- The multisets of `s - 1` primes dividing `n ! + 1`. -/
def factorMultisets (s n : ℕ) : Finset (Multiset ℕ) :=
  ((n ! + 1).primeFactors.sym (s - 1)).image (fun x : Sym ℕ (s - 1) => (x : Multiset ℕ))

/-- The set of triples `(p, n, M)` of the proof. -/
def triples (s Y : ℕ) : Finset (ℕ × ℕ × Multiset ℕ) :=
  ((Finset.range Y).filter Nat.Prime).biUnion
    (fun p => (wits p).biUnion (fun n => (factorMultisets s n).image (fun m => (p, n, m))))

open Classical in
/-- A chosen witness of `u` (`0` if there is none). -/
noncomputable def wit (u : ℕ) : ℕ := if h : ∃ n, n ! + 1 ≡ 0 [MOD u] then h.choose else 0

theorem wit_spec {u : ℕ} (h : ∃ n, n ! + 1 ≡ 0 [MOD u]) : (wit u) ! + 1 ≡ 0 [MOD u] := by
  rw [wit, dite_eq_left h]
  exact h.choose_spec

/-- The code of `u`: least prime factor, a witness, the other prime factors. -/
noncomputable def code (u : ℕ) : ℕ × ℕ × Multiset ℕ :=
  (u.minFac, wit u, ((u / u.minFac).primeFactorsList : Multiset ℕ))

theorem card_triples_le (s Y : ℕ) (hs : 2 ≤ s) :
    (triples s Y).card ≤
      ∑ p ∈ (Finset.range Y).filter Nat.Prime, g p * (p + s - 4).choose (s - 1) := by
  calc (triples s Y).card ≤ ∑ p ∈ (Finset.range Y).filter Nat.Prime,
        ((wits p).biUnion (fun n => (factorMultisets s n).image (fun m => (p, n, m)))).card :=
        Finset.card_biUnion_le
    _ ≤ ∑ p ∈ (Finset.range Y).filter Nat.Prime, g p * (p + s - 4).choose (s - 1) := by
      apply Finset.sum_le_sum
      intro p _
      have hsub : wits p ⊆ (Finset.Ico 1 p).filter (fun n => p ∣ n ! + 1) := by
        intro n hn
        rw [mem_wits] at hn
        rw [Finset.mem_filter, Finset.mem_Ico]
        exact ⟨⟨by omega, hn.1.2⟩, hn.2⟩
      calc ((wits p).biUnion (fun n => (factorMultisets s n).image (fun m => (p, n, m)))).card
          ≤ ∑ n ∈ wits p, ((factorMultisets s n).image (fun m => (p, n, m))).card :=
            Finset.card_biUnion_le
        _ ≤ ∑ n ∈ wits p, (p + s - 4).choose (s - 1) := by
          apply Finset.sum_le_sum
          intro n hn
          rw [mem_wits] at hn
          obtain ⟨⟨hn2, hnp⟩, -⟩ := hn
          have hc1 : (n ! + 1).primeFactors.card ≤ (n ! + 1).primeFactorsList.length :=
            List.toFinset_card_le (l := (n ! + 1).primeFactorsList)
          have hc2 : (n ! + 1).primeFactorsList.length ≤ n - 1 := by
            rw [← cardFactors_apply]
            exact cardFactors_factorial_add_one_le hn2
          calc ((factorMultisets s n).image (fun m => (p, n, m))).card
              ≤ (factorMultisets s n).card := Finset.card_image_le
            _ ≤ ((n ! + 1).primeFactors.sym (s - 1)).card := Finset.card_image_le
            _ = (n ! + 1).primeFactors.card.multichoose (s - 1) := card_finset_sym _ _
            _ = ((n ! + 1).primeFactors.card + (s - 1) - 1).choose (s - 1) :=
                Nat.multichoose_eq _ _
            _ ≤ (p + s - 4).choose (s - 1) := Nat.choose_le_choose _ (by omega)
        _ = (wits p).card * (p + s - 4).choose (s - 1) := by
          rw [Finset.sum_const, smul_eq_mul]
        _ ≤ g p * (p + s - 4).choose (s - 1) :=
          Nat.mul_le_mul_right _ (Finset.card_le_card hsub)

/-- **Lemma 5 of proof.md.** Let `s ≥ 2` and `Y` be natural numbers. Every finite set `S` of
composite `u` that have a witness, with `Ω(u) = s` and least prime factor `< Y`, has at most
`∑_{p < Y prime} g(p) * C(p + s - 4, s - 1)` elements. -/
theorem card_le_sum_g_choose (s Y : ℕ) (hs : 2 ≤ s) (S : Finset ℕ)
    (hS : ∀ u ∈ S, u.Composite ∧ (∃ n, n ! + 1 ≡ 0 [MOD u]) ∧ cardFactors u = s ∧
      u.minFac < Y) :
    S.card ≤ ∑ p ∈ (Finset.range Y).filter Nat.Prime, g p * (p + s - 4).choose (s - 1) := by
  classical
  have hfacts : ∀ u ∈ S, u ≠ 1 ∧ u.minFac * (u / u.minFac) = u ∧ u / u.minFac ≠ 0 := by
    intro u hu
    have h1 := (hS u hu).1.1
    refine ⟨by omega, Nat.mul_div_cancel' (Nat.minFac_dvd u), ?_⟩
    exact (Nat.div_pos (Nat.minFac_le (by omega)) (Nat.minFac_pos u)).ne'
  have hmaps : Set.MapsTo code (S : Set ℕ) (triples s Y : Set (ℕ × ℕ × Multiset ℕ)) := by
    intro u hu
    rw [Finset.mem_coe] at hu
    obtain ⟨hcomp, hex, hΩ, hY⟩ := hS u hu
    obtain ⟨hu1, hmul, hq0⟩ := hfacts u hu
    have hpp : u.minFac.Prime := Nat.minFac_prime hu1
    have hn := wit_spec hex
    have hnp : wit u < u.minFac := witness_lt_minFac hu1 hn
    have hdvd : u ∣ (wit u) ! + 1 := Nat.modEq_zero_iff_dvd.1 hn
    have hn2 : 2 ≤ wit u := two_le_witness hcomp hn
    have hcard : Multiset.card ((u / u.minFac).primeFactorsList : Multiset ℕ) = s - 1 := by
      rw [Multiset.coe_card, ← cardFactors_apply]
      have := cardFactors_mul hpp.ne_zero hq0
      rw [hmul, cardFactors_apply_prime hpp] at this
      omega
    have hmem : Sym.mk _ hcard ∈ ((wit u) ! + 1).primeFactors.sym (s - 1) := by
      rw [Finset.mem_sym_iff]
      intro a ha
      have ha' : a ∈ (u / u.minFac).primeFactorsList :=
        Multiset.mem_coe.mp ((Sym.mem_mk _ _ _).mp ha)
      rw [Nat.mem_primeFactors]
      refine ⟨Nat.prime_of_mem_primeFactorsList ha', ?_, by omega⟩
      exact ((Nat.dvd_of_mem_primeFactorsList ha').trans
        (Nat.div_dvd_of_dvd (Nat.minFac_dvd u))).trans hdvd
    rw [Finset.mem_coe, triples, Finset.mem_biUnion]
    refine ⟨u.minFac, Finset.mem_filter.mpr ⟨Finset.mem_range.mpr hY, hpp⟩, ?_⟩
    rw [Finset.mem_biUnion]
    refine ⟨wit u, mem_wits.mpr ⟨⟨hn2, hnp⟩, (Nat.minFac_dvd u).trans hdvd⟩, ?_⟩
    rw [Finset.mem_image]
    exact ⟨_, Finset.mem_image.mpr ⟨_, hmem, rfl⟩, rfl⟩
  have hinj : Set.InjOn code (S : Set ℕ) := by
    intro u hu u' hu' heq
    rw [Finset.mem_coe] at hu hu'
    obtain ⟨-, hmul, hq0⟩ := hfacts u hu
    obtain ⟨-, hmul', hq0'⟩ := hfacts u' hu'
    have h1 : u.minFac = u'.minFac := congrArg Prod.fst heq
    have h3 : ((u / u.minFac).primeFactorsList : Multiset ℕ) =
        ((u' / u'.minFac).primeFactorsList : Multiset ℕ) := congrArg (fun t => t.2.2) heq
    have h4 := congrArg Multiset.prod h3
    rw [Multiset.prod_coe, Multiset.prod_coe, Nat.prod_primeFactorsList hq0,
      Nat.prod_primeFactorsList hq0'] at h4
    calc u = u.minFac * (u / u.minFac) := hmul.symm
      _ = u'.minFac * (u' / u'.minFac) := by rw [h4, h1]
      _ = u' := hmul'
  exact (Finset.card_le_card_of_injOn code hmaps hinj).trans (card_triples_le s Y hs)

/-- **Lemma 5 of proof.md**, set form: for `s ≥ 2` the set `H` of composite `u` that have a
witness, with `Ω(u) = s` and least prime factor `< Y`, is finite, and its number of elements
`H_s(Y)` is at most `∑_{p < Y prime} g(p) * C(p + s - 4, s - 1)`. -/
theorem H_finite_and_ncard_le (s Y : ℕ) (hs : 2 ≤ s) :
    {u : ℕ | u.Composite ∧ (∃ n, n ! + 1 ≡ 0 [MOD u]) ∧ cardFactors u = s ∧ u.minFac < Y}.Finite ∧
    {u : ℕ | u.Composite ∧ (∃ n, n ! + 1 ≡ 0 [MOD u]) ∧ cardFactors u = s ∧
      u.minFac < Y}.ncard ≤
      ∑ p ∈ (Finset.range Y).filter Nat.Prime, g p * (p + s - 4).choose (s - 1) := by
  set H := {u : ℕ | u.Composite ∧ (∃ n, n ! + 1 ≡ 0 [MOD u]) ∧ cardFactors u = s ∧
    u.minFac < Y} with hH
  have hsub : H ⊆ Set.Iic (Y ! + 1) := by
    intro u hu
    obtain ⟨hcomp, ⟨n, hn⟩, -, hY⟩ := hu
    have hnp : n < u.minFac := witness_lt_minFac (by have := hcomp.1; omega) hn
    have hdvd : u ∣ n ! + 1 := Nat.modEq_zero_iff_dvd.1 hn
    have h1 : u ≤ n ! + 1 := Nat.le_of_dvd (by omega) hdvd
    have h2 : n ! ≤ Y ! := Nat.factorial_le (by omega)
    show u ≤ Y ! + 1
    omega
  have hfin : H.Finite := (Set.finite_Iic _).subset hsub
  refine ⟨hfin, ?_⟩
  rw [Set.ncard_eq_toFinset_card H hfin]
  exact card_le_sum_g_choose s Y hs hfin.toFinset (fun u hu => (hfin.mem_toFinset).mp hu)

end Erdos1073
