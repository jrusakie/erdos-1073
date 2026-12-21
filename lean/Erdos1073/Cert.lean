import Erdos1073.Decide

/-!
# Verified checker for membership certificates

A certificate `(u, n, d)` asserts that `1 < d < u`, `d ∣ u` (so `u` is composite) and
`u ∣ n ! + 1`. `certOK` checks it by computing `n ! % u` iteratively (`factMod_eq`), and
`card_le_A` turns a list of valid certificates into a lower bound for `A`.
-/

open Nat

namespace Erdos1073

/-- `factModAux u k (i+1) (i ! % u) = (i + k)! % u` (`factModAux_spec`). -/
def factModAux (u : ℕ) : ℕ → ℕ → ℕ → ℕ
  | 0, _, acc => acc
  | k + 1, i, acc => factModAux u k (i + 1) (acc * i % u)

theorem factModAux_spec (u : ℕ) : ∀ k i, factModAux u k (i + 1) (i ! % u) = (i + k) ! % u
  | 0, i => by simp [factModAux]
  | k + 1, i => by
    simp only [factModAux]
    have h : i ! % u * (i + 1) % u = (i + 1) ! % u := by
      rw [Nat.mod_mul_mod, Nat.factorial_succ, Nat.mul_comm]
    rw [h, factModAux_spec u k (i + 1)]
    rw [show i + 1 + k = i + (k + 1) by omega]

/-- `factMod u n = n ! % u`. -/
def factMod (u n : ℕ) : ℕ := factModAux u n 1 (1 % u)

theorem factMod_eq (u n : ℕ) : factMod u n = n ! % u := by
  have h := factModAux_spec u n 0
  simpa [factMod] using h

/-- Checker for a certificate `(u, n, d)`. -/
def certOK : ℕ × ℕ × ℕ → Bool
  | (u, n, d) => decide (1 < d) && decide (d < u) && decide (u % d = 0) &&
      decide ((factMod u n + 1) % u = 0)

theorem certOK_sound {u n d : ℕ} (h : certOK (u, n, d) = true) :
    u.Composite ∧ n ! + 1 ≡ 0 [MOD u] := by
  simp only [certOK, Bool.and_eq_true, decide_eq_true_eq] at h
  obtain ⟨⟨⟨h1, h2⟩, h3⟩, h4⟩ := h
  refine ⟨⟨by omega, fun hp => ?_⟩, ?_⟩
  · have hd : d ∣ u := Nat.dvd_of_mod_eq_zero h3
    rcases hp.eq_one_or_self_of_dvd d hd with h5 | h5 <;> omega
  · rw [factMod_eq] at h4
    have e : (n ! % u + 1) % u = (n ! + 1) % u := by
      rw [Nat.add_mod, Nat.mod_mod, ← Nat.add_mod]
    show (n ! + 1) % u = 0 % u
    rw [Nat.zero_mod, ← e, h4]

/-- Strictly increasing lists. -/
def sortedB : List ℕ → Bool
  | [] => true
  | [_] => true
  | a :: b :: l => decide (a < b) && sortedB (b :: l)

theorem sortedB_cons_lt : ∀ (a : ℕ) (l : List ℕ), sortedB (a :: l) = true → ∀ b ∈ l, a < b
  | _, [], _, _, hb => absurd hb List.not_mem_nil
  | a, c :: l, h, b, hb => by
    simp only [sortedB, Bool.and_eq_true, decide_eq_true_eq] at h
    rcases List.mem_cons.1 hb with rfl | hb'
    · exact h.1
    · exact lt_trans h.1 (sortedB_cons_lt c l h.2 b hb')

theorem sortedB_nodup : ∀ l : List ℕ, sortedB l = true → l.Nodup
  | [], _ => List.nodup_nil
  | a :: l, h => by
    rw [List.nodup_cons]
    refine ⟨fun ha => lt_irrefl a (sortedB_cons_lt a l h a ha), sortedB_nodup l ?_⟩
    cases l with
    | nil => rfl
    | cons c l =>
      simp only [sortedB, Bool.and_eq_true] at h
      exact h.2

/-- A strictly increasing list of valid certificates below `x` gives `length ≤ A x`. -/
theorem card_le_A (L : List (ℕ × ℕ × ℕ)) (x : ℕ) (hok : L.all certOK = true)
    (hs : sortedB (L.map (·.1)) = true) (hlt : L.all (fun t => decide (t.1 < x)) = true) :
    (L.length : ℝ) ≤ A x := by
  rw [A_eq_card]
  have hnd : (L.map (·.1)).Nodup := sortedB_nodup _ hs
  have hcard : (L.map (·.1)).toFinset.card = L.length := by
    rw [List.toFinset_card_of_nodup hnd, List.length_map]
  have hsub : (L.map (·.1)).toFinset ⊆ (Finset.range x).filter (fun u => memB u = true) := by
    intro u hu
    rw [List.mem_toFinset, List.mem_map] at hu
    obtain ⟨⟨u', n, d⟩, ht, rfl⟩ := hu
    rw [List.all_eq_true] at hok hlt
    have h1 := certOK_sound (hok _ ht)
    have h2 := hlt _ ht
    simp only [decide_eq_true_eq] at h2
    rw [Finset.mem_filter, Finset.mem_range, memB_iff]
    exact ⟨h2, h1.1, n, h1.2⟩
  have h := Finset.card_le_card hsub
  rw [hcard] at h
  exact_mod_cast h

end Erdos1073
