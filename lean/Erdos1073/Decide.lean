import Erdos1073.Basic

/-!
# A verified decision procedure for membership in the set counted by `A`

`memB u = true ↔ u.Composite ∧ ∃ n, n ! + 1 ≡ 0 [MOD u]` (`memB_iff`).
All functions are defined by structural recursion, so the kernel can evaluate them
(`decide +kernel`); no `native_decide` is used anywhere in this project.

* `lpf u` computes `u.minFac` by trial division (`lpf_eq_minFac`);
* by `witness_lt_minFac` it suffices to test `n < u.minFac`, and
  `witLoop u k n f` tests `n, n+1, …, n+k-1`, carrying `f = n ! % u`.
-/

open Nat

namespace Erdos1073

/-- Trial division: the least divisor `≥ d` of `u`, or `u` once `d * d > u`. -/
def lpfAux (u : ℕ) : ℕ → ℕ → ℕ
  | 0, _ => u
  | fuel + 1, d => if u < d * d then u else if u % d = 0 then d else lpfAux u fuel (d + 1)

/-- `lpf u = u.minFac` for `u ≥ 2` (`lpf_eq_minFac`). -/
def lpf (u : ℕ) : ℕ := lpfAux u u 2

theorem minFac_eq_self_of_lt_sq {u d : ℕ} (hu : 2 ≤ u)
    (hsmall : ∀ m, 2 ≤ m → m < d → ¬ m ∣ u) (hd : u < d * d) : u.minFac = u := by
  by_contra hne
  have hnp : ¬ u.Prime := fun hp => hne hp.minFac_eq
  have hsq : u.minFac ^ 2 ≤ u := Nat.minFac_sq_le_self (by omega) hnp
  have h2 : 2 ≤ u.minFac := (Nat.minFac_prime (by omega)).two_le
  have hlt : u.minFac < d := by
    by_contra hge
    have hge : d ≤ u.minFac := not_lt.mp hge
    have : d * d ≤ u.minFac * u.minFac := Nat.mul_le_mul hge hge
    nlinarith
  exact hsmall _ h2 hlt (Nat.minFac_dvd u)

theorem lpfAux_eq_minFac (u : ℕ) (hu : 2 ≤ u) :
    ∀ fuel d, 2 ≤ d → (∀ m, 2 ≤ m → m < d → ¬ m ∣ u) → u < (d + fuel) * (d + fuel) →
      lpfAux u fuel d = u.minFac := by
  intro fuel
  induction fuel with
  | zero =>
    intro d _ hsmall hlt
    simp only [lpfAux]
    exact (minFac_eq_self_of_lt_sq hu hsmall (by simpa using hlt)).symm
  | succ fuel ih =>
    intro d hd hsmall hlt
    simp only [lpfAux]
    split_ifs with h1 h2
    · exact (minFac_eq_self_of_lt_sq hu hsmall h1).symm
    · have hdvd : d ∣ u := Nat.dvd_of_mod_eq_zero h2
      apply le_antisymm
      · by_contra hlt'
        have hlt' : u.minFac < d := not_le.mp hlt'
        exact hsmall _ (Nat.minFac_prime (by omega)).two_le hlt' (Nat.minFac_dvd u)
      · exact Nat.minFac_le_of_dvd hd hdvd
    · apply ih (d + 1) (by omega)
      · intro m hm hmd
        rcases Nat.lt_succ_iff_lt_or_eq.1 hmd with hlt'' | heq
        · exact hsmall m hm hlt''
        · subst heq
          exact fun hdvd => h2 (Nat.mod_eq_zero_of_dvd hdvd)
      · have : d + 1 + fuel = d + (fuel + 1) := by omega
        rw [this]; exact hlt

theorem lpf_eq_minFac {u : ℕ} (hu : 2 ≤ u) : lpf u = u.minFac := by
  apply lpfAux_eq_minFac u hu u 2 le_rfl
  · intro m hm hm2; omega
  · nlinarith

/-- `witLoop u k n (n ! % u)` tests whether some `m ∈ [n, n + k)` has `u ∣ m ! + 1`. -/
def witLoop (u : ℕ) : ℕ → ℕ → ℕ → Bool
  | 0, _, _ => false
  | k + 1, n, f => if (f + 1) % u = 0 then true else witLoop u k (n + 1) (f * (n + 1) % u)

theorem witLoop_iff (u : ℕ) : ∀ k n : ℕ,
    witLoop u k n (n ! % u) = true ↔ ∃ m, n ≤ m ∧ m < n + k ∧ (m ! + 1) % u = 0 := by
  intro k
  induction k with
  | zero =>
    intro n
    simp only [witLoop, Bool.false_eq_true, false_iff, not_exists, not_and]
    intro m h1 h2; omega
  | succ k ih =>
    intro n
    have e1 : (n ! % u + 1) % u = (n ! + 1) % u := by rw [Nat.add_mod, Nat.mod_mod, ← Nat.add_mod]
    have e2 : n ! % u * (n + 1) % u = (n + 1) ! % u := by
      rw [Nat.mod_mul_mod, Nat.factorial_succ, Nat.mul_comm]
    simp only [witLoop, e1, e2]
    split_ifs with h
    · simp only [true_iff]
      exact ⟨n, le_rfl, by omega, h⟩
    · rw [ih (n + 1)]
      constructor
      · rintro ⟨m, h1, h2, h3⟩
        exact ⟨m, by omega, by omega, h3⟩
      · rintro ⟨m, h1, h2, h3⟩
        rcases Nat.eq_or_lt_of_le h1 with heq | hlt
        · subst heq; exact absurd h3 h
        · exact ⟨m, by omega, by omega, h3⟩

/-- Decision procedure for `u.Composite ∧ ∃ n, n ! + 1 ≡ 0 [MOD u]`. -/
def memB (u : ℕ) : Bool :=
  decide (2 ≤ u) && decide (lpf u < u) && witLoop u (lpf u) 0 (1 % u)

theorem memB_iff (u : ℕ) : memB u = true ↔ u.Composite ∧ ∃ n, n ! + 1 ≡ 0 [MOD u] := by
  have hw := witLoop_iff u (lpf u) 0
  simp only [Nat.factorial_zero, Nat.zero_add, Nat.zero_le, true_and] at hw
  unfold memB
  simp only [Bool.and_eq_true, decide_eq_true_eq]
  constructor
  · rintro ⟨⟨h2, hlt⟩, hwit⟩
    obtain ⟨m, -, hm⟩ := hw.1 hwit
    refine ⟨⟨by omega, fun hp => ?_⟩, ⟨m, ?_⟩⟩
    · rw [lpf_eq_minFac h2, hp.minFac_eq] at hlt
      exact lt_irrefl _ hlt
    · exact hm
  · rintro ⟨hc, n, hn⟩
    have h2 : 2 ≤ u := hc.1
    have hmf : u.minFac < u := by
      rcases Nat.lt_or_ge u.minFac u with h | h
      · exact h
      · exfalso
        have hle : u.minFac ≤ u := Nat.minFac_le (by omega)
        have heq : u.minFac = u := le_antisymm hle h
        exact hc.2 (Nat.prime_def_minFac.2 ⟨h2, heq⟩)
    refine ⟨⟨h2, by rw [lpf_eq_minFac h2]; exact hmf⟩, hw.2 ⟨n, ?_, hn⟩⟩
    rw [lpf_eq_minFac h2]
    exact witness_lt_minFac (by omega) hn

/-- The set counted by `A x`, as a `Finset`. -/
theorem setOf_eq_filter (x : ℕ) :
    {u | u.Composite ∧ ∃ n, n ! + 1 ≡ 0 [MOD u] ∧ u < x} =
      ↑((Finset.range x).filter (fun u => memB u = true)) := by
  ext u
  simp only [Set.mem_ofPred_eq, Finset.coe_filter, Finset.mem_range, memB_iff]
  constructor
  · rintro ⟨hc, n, hn, hx⟩
    exact ⟨hx, hc, n, hn⟩
  · rintro ⟨hx, hc, n, hn⟩
    exact ⟨hc, n, hn, hx⟩

theorem A_eq_card (x : ℕ) :
    A x = (((Finset.range x).filter (fun u => memB u = true)).card : ℝ) := by
  unfold A
  rw [setOf_eq_filter, Set.ncard_coe_finset]

end Erdos1073
