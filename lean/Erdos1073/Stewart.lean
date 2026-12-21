import Erdos1073.Basic

/-!
# Lemma 6 of proof.md (Stewart's bound), exact integer form

For a prime `p`, a residue `c : ZMod p` and an interval `[a, a + N)` with `a + N ≤ p`, the number
`J` of `n` in the interval with `n ! ≡ c (mod p)` satisfies `J ^ 3 ≤ 27 * N ^ 2`, that is
`J ≤ 3 N^{2/3}` (`card_factorial_eq_cube_le`). With `c = -1`, `a = 0`, `N = p` it bounds the
number of `n ∈ [0, p)` with `p ∣ n ! + 1` (`card_witnesses_cube_le`); for odd `p` this is the
number `g(p)` of witnesses of `p` used in Theorem 1, and `g_cube_le` (`Lemma5.lean`) states
`g(p) ^ 3 ≤ 27 p ^ 2` for `g` itself. The bound is due to Stewart [St04] and Garaev–Luca–Shparlinski
[GLS04]; this file only machine-checks the classical argument:

* if `s` and `s + h` (`h ≥ 1`) are both solutions, then `s ! * (s + 1) ⋯ (s + h) = (s + h) !`,
  so `s + 1` is a root of the degree-`h` polynomial `X (X + 1) ⋯ (X + h - 1) - 1` over `ZMod p`;
  hence at most `h` such `s` (`card_shift_le`);
* a solution followed by another one within distance `H` is counted for some `h = 1, …, H`,
  at most `1 + 2 + ⋯ + H` of them; the other solutions are more than `H` apart, so the
  intervals `[s, s + H]` are disjoint and there are at most `(N + H) / (H + 1)` of them;
* take `H = ⌊N^{1/3}⌋` (`exists_cube_bracket`).
-/

open Nat Polynomial

namespace Erdos1073

/-- If every element of `S` is a solution `s < p` of `s ! ≡ c (mod p)`, then for each `h ≥ 1`
at most `h` elements `s ∈ S` also have `s + h ∈ S`. -/
theorem card_shift_le (p : ℕ) [hp : Fact p.Prime] (c : ZMod p) (S : Finset ℕ)
    (hS : ∀ s ∈ S, s < p ∧ ((s ! : ℕ) : ZMod p) = c) {h : ℕ} (hh : 0 < h) :
    (S.filter (fun s => s + h ∈ S)).card ≤ h := by
  classical
  obtain ⟨P, hP⟩ : ∃ P : (ZMod p)[X], P = ascPochhammer (ZMod p) h - C 1 := ⟨_, rfl⟩
  have hdeg : P.natDegree = h := by
    rw [hP, natDegree_sub_C, ascPochhammer_natDegree]
  have hP0 : P ≠ 0 := by
    intro h0
    rw [h0, natDegree_zero] at hdeg
    omega
  have hmaps : Set.MapsTo (fun s : ℕ => ((s + 1 : ℕ) : ZMod p))
      (S.filter (fun s => s + h ∈ S) : Set ℕ) (P.roots.toFinset : Set (ZMod p)) := by
    intro s hs
    rw [Finset.mem_coe, Finset.mem_filter] at hs
    obtain ⟨hsS, hshS⟩ := hs
    obtain ⟨hsp, hsc⟩ := hS s hsS
    obtain ⟨-, hshc⟩ := hS (s + h) hshS
    show ((s + 1 : ℕ) : ZMod p) ∈ (P.roots.toFinset : Set (ZMod p))
    rw [Finset.mem_coe, Multiset.mem_toFinset, mem_roots hP0, IsRoot.def, hP, eval_sub, eval_C,
      ascPochhammer_nat_eq_natCast_ascFactorial, sub_eq_zero]
    have hcast : ((s ! : ℕ) : ZMod p) * (((s + 1).ascFactorial h : ℕ) : ZMod p) =
        (((s + h) ! : ℕ) : ZMod p) := by
      rw [← Nat.cast_mul, Nat.factorial_mul_ascFactorial]
    rw [hshc, ← hsc] at hcast
    exact mul_left_cancel₀ (natCast_factorial_ne_zero p hsp) (hcast.trans (mul_one _).symm)
  have hinj : Set.InjOn (fun s : ℕ => ((s + 1 : ℕ) : ZMod p))
      (S.filter (fun s => s + h ∈ S) : Set ℕ) := by
    intro s₁ hs₁ s₂ hs₂ heq
    rw [Finset.mem_coe, Finset.mem_filter] at hs₁ hs₂
    have h₁ := (hS _ hs₁.2).1
    have h₂ := (hS _ hs₂.2).1
    have heq' : ((s₁ + 1 : ℕ) : ZMod p) = ((s₂ + 1 : ℕ) : ZMod p) := heq
    have hmod := (ZMod.natCast_eq_natCast_iff' _ _ _).mp heq'
    rw [Nat.mod_eq_of_lt (show s₁ + 1 < p by omega),
      Nat.mod_eq_of_lt (show s₂ + 1 < p by omega)] at hmod
    omega
  calc (S.filter (fun s => s + h ∈ S)).card ≤ P.roots.toFinset.card :=
        Finset.card_le_card_of_injOn _ hmaps hinj
    _ ≤ Multiset.card P.roots := Multiset.toFinset_card_le _
    _ ≤ P.natDegree := card_roots' P
    _ = h := hdeg

/-- For every `N` there is `H` with `H ^ 3 ≤ N < (H + 1) ^ 3`. -/
theorem exists_cube_bracket (N : ℕ) : ∃ H : ℕ, H ^ 3 ≤ N ∧ N < (H + 1) ^ 3 := by
  induction N with
  | zero => exact ⟨0, by norm_num, by norm_num⟩
  | succ n ih =>
    obtain ⟨H, h1, h2⟩ := ih
    by_cases hc : n + 1 < (H + 1) ^ 3
    · exact ⟨H, by omega, hc⟩
    · have h3 : (H + 1) ^ 3 < (H + 1 + 1) ^ 3 := Nat.pow_lt_pow_left (by omega) (by norm_num)
      exact ⟨H + 1, by omega, by omega⟩

theorem two_mul_sum_range_succ (H : ℕ) : 2 * ∑ h ∈ Finset.range H, (h + 1) = H * (H + 1) := by
  induction H with
  | zero => simp
  | succ n ih => rw [Finset.sum_range_succ, mul_add, ih]; ring

/-- **Lemma 6 of proof.md** (Stewart's bound) in exact form: if `a + N ≤ p`, the number `J` of
`n ∈ [a, a + N)` with `n ! ≡ c (mod p)` satisfies `J ^ 3 ≤ 27 * N ^ 2`. -/
theorem card_factorial_eq_cube_le (p : ℕ) [hp : Fact p.Prime] (c : ZMod p) (a N : ℕ)
    (hN : a + N ≤ p) :
    ((Finset.Ico a (a + N)).filter (fun n => ((n ! : ℕ) : ZMod p) = c)).card ^ 3 ≤
      27 * N ^ 2 := by
  classical
  obtain ⟨S, hSdef⟩ : ∃ S : Finset ℕ,
      S = (Finset.Ico a (a + N)).filter (fun n => ((n ! : ℕ) : ZMod p) = c) := ⟨_, rfl⟩
  rw [← hSdef]
  have hSmem : ∀ s ∈ S, a ≤ s ∧ s < a + N ∧ ((s ! : ℕ) : ZMod p) = c := by
    intro s hs
    rw [hSdef, Finset.mem_filter, Finset.mem_Ico] at hs
    exact ⟨hs.1.1, hs.1.2, hs.2⟩
  have hSp : ∀ s ∈ S, s < p ∧ ((s ! : ℕ) : ZMod p) = c := fun s hs =>
    ⟨by have := hSmem s hs; omega, (hSmem s hs).2.2⟩
  have hJN : S.card ≤ N := by
    rw [hSdef]
    calc _ ≤ (Finset.Ico a (a + N)).card := Finset.card_filter_le _ _
      _ = N := by rw [Nat.card_Ico]; omega
  rcases le_or_gt N 27 with hsmall | hbig
  · calc S.card ^ 3 ≤ N ^ 3 := Nat.pow_le_pow_left hJN 3
      _ = N * N ^ 2 := by ring
      _ ≤ 27 * N ^ 2 := Nat.mul_le_mul_right _ hsmall
  obtain ⟨H, hH1, hH2⟩ := exists_cube_bracket N
  have hH : 3 ≤ H := by
    by_contra hcon
    have h4 : (H + 1) ^ 3 ≤ 27 :=
      calc (H + 1) ^ 3 ≤ 3 ^ 3 := Nat.pow_le_pow_left (by omega) 3
        _ = 27 := by norm_num
    omega
  -- `U`: the solutions with no other solution in `(s, s + H]`.
  obtain ⟨U, hUdef⟩ : ∃ U : Finset ℕ, U = S.filter (fun s => ∀ t ∈ S, s < t → s + H < t) :=
    ⟨_, rfl⟩
  have hUmem : ∀ s, s ∈ U ↔ s ∈ S ∧ ∀ t ∈ S, s < t → s + H < t := by
    intro s
    rw [hUdef, Finset.mem_filter]
  have hdecomp :
      S ⊆ ((Finset.range H).biUnion (fun h => S.filter (fun s => s + (h + 1) ∈ S))) ∪ U := by
    intro s hs
    by_cases hex : ∃ t ∈ S, s < t ∧ t ≤ s + H
    · obtain ⟨t, ht, hst, hts⟩ := hex
      apply Finset.mem_union_left
      rw [Finset.mem_biUnion]
      refine ⟨t - s - 1, Finset.mem_range.mpr (by omega), Finset.mem_filter.mpr ⟨hs, ?_⟩⟩
      show s + (t - s - 1 + 1) ∈ S
      have e : s + (t - s - 1 + 1) = t := by omega
      rw [e]
      exact ht
    · apply Finset.mem_union_right
      rw [hUmem]
      refine ⟨hs, fun t ht hst => ?_⟩
      by_contra hcon
      exact hex ⟨t, ht, hst, by omega⟩
  have hL : ((Finset.range H).biUnion (fun h => S.filter (fun s => s + (h + 1) ∈ S))).card ≤
      ∑ h ∈ Finset.range H, (h + 1) :=
    Finset.card_biUnion_le.trans
      (Finset.sum_le_sum fun h _ => card_shift_le p c S hSp (Nat.succ_pos h))
  have hU : (H + 1) * U.card ≤ N + H := by
    have hdisj : (U : Set ℕ).PairwiseDisjoint (fun s => Finset.Ico s (s + H + 1)) := by
      intro s₁ hs₁ s₂ hs₂ hne
      rw [Finset.mem_coe, hUmem] at hs₁ hs₂
      show Disjoint (Finset.Ico s₁ (s₁ + H + 1)) (Finset.Ico s₂ (s₂ + H + 1))
      rw [Finset.disjoint_left]
      intro x hx1 hx2
      rw [Finset.mem_Ico] at hx1 hx2
      rcases lt_or_gt_of_ne hne with hlt | hlt
      · have := hs₁.2 s₂ hs₂.1 hlt
        omega
      · have := hs₂.2 s₁ hs₁.1 hlt
        omega
    have hsub : U.biUnion (fun s => Finset.Ico s (s + H + 1)) ⊆ Finset.Ico a (a + N + H) := by
      intro x hx
      rw [Finset.mem_biUnion] at hx
      obtain ⟨s, hs, hx⟩ := hx
      have hsS := hSmem s ((hUmem s).mp hs).1
      rw [Finset.mem_Ico] at hx ⊢
      omega
    have hsumU : ∑ s ∈ U, (Finset.Ico s (s + H + 1)).card = U.card * (H + 1) := by
      apply Finset.sum_const_nat
      intro s _
      rw [Nat.card_Ico]
      omega
    calc (H + 1) * U.card = ∑ s ∈ U, (Finset.Ico s (s + H + 1)).card := by
          rw [hsumU, Nat.mul_comm]
      _ = (U.biUnion (fun s => Finset.Ico s (s + H + 1))).card :=
          (Finset.card_biUnion hdisj).symm
      _ ≤ (Finset.Ico a (a + N + H)).card := Finset.card_le_card hsub
      _ = N + H := by rw [Nat.card_Ico]; omega
  have hJ : S.card ≤ (∑ h ∈ Finset.range H, (h + 1)) + U.card :=
    (Finset.card_le_card hdecomp).trans
      ((Finset.card_union_le _ _).trans (Nat.add_le_add_right hL _))
  have hsum := two_mul_sum_range_succ H
  have hU' : U.card ≤ (H + 1) ^ 2 := by
    by_contra hcon
    have hlt : (H + 1) ^ 2 + 1 ≤ U.card := by omega
    have := Nat.mul_le_mul_left (H + 1) hlt
    nlinarith
  have hHH : 3 * H ≤ H * H := Nat.mul_le_mul_right _ hH
  have h3H : S.card ≤ 3 * H ^ 2 := by nlinarith
  calc S.card ^ 3 ≤ (3 * H ^ 2) ^ 3 := Nat.pow_le_pow_left h3H 3
    _ = 27 * (H ^ 3) ^ 2 := by ring
    _ ≤ 27 * N ^ 2 := Nat.mul_le_mul_left 27 (Nat.pow_le_pow_left hH1 2)

/-- Lemma 6 for `λ = -1`: the number `J` of `n ∈ [0, p)` with `p ∣ n ! + 1` satisfies
`J ^ 3 ≤ 27 * p ^ 2`, i.e. `J ≤ 3 p^{2/3}`. For odd `p` (where `n = 0` is not a witness) `J` is the
number `g(p)` of witnesses of `p`; `g_cube_le` (`Lemma5.lean`) states the bound for `g` itself. -/
theorem card_witnesses_cube_le (p : ℕ) [hp : Fact p.Prime] :
    ((Finset.range p).filter (fun n => p ∣ n ! + 1)).card ^ 3 ≤ 27 * p ^ 2 := by
  have key := card_factorial_eq_cube_le p (-1) 0 p (by omega)
  have e : (Finset.range p).filter (fun n => p ∣ n ! + 1) =
      (Finset.Ico 0 (0 + p)).filter (fun n => ((n ! : ℕ) : ZMod p) = -1) := by
    ext n
    rw [Finset.mem_filter, Finset.mem_filter, Finset.mem_range, Finset.mem_Ico, zero_add,
      ← ZMod.natCast_eq_zero_iff, Nat.cast_add, Nat.cast_one, add_eq_zero_iff_eq_neg]
    constructor
    · rintro ⟨hn, h⟩
      exact ⟨⟨Nat.zero_le _, hn⟩, h⟩
    · rintro ⟨⟨-, hn⟩, h⟩
      exact ⟨hn, h⟩
  rw [e]
  exact key

end Erdos1073
