import Erdos1073.Defs

/-!
# Elementary lemmas (proof.md, section 1)

* `lt_of_prime_dvd_factorial_add_one` (Lemma 1): every prime factor of `n ! + 1` exceeds `n`.
* `witness_lt_minFac`, `witness_mul_self_lt`: a witness `n` of `u` satisfies
  `n < u.minFac` and, for composite `u`, `n * n < u`.
* `factorial_mul_factorial_reflect` (Lemma 3, Wilson reflection):
  if `n + j = p - 1` then `n ! * j ! ≡ (-1)^(j+1) (mod p)`.
* `prime_dvd_factorial_add_one_iff`: `p ∣ n ! + 1 ↔ j ! ≡ (-1)^j (mod p)`.
* `middle_factorial_sq`: `((p-1)/2)! ^ 2 ≡ (-1)^((p+1)/2) (mod p)` for odd `p`.
* `reflect_odd`: odd witnesses `n < p - 1` of `p` come in pairs `{n, p-1-n}`.
-/

open Nat

namespace Erdos1073

/-- Lemma 1 of proof.md. -/
theorem lt_of_prime_dvd_factorial_add_one {p n : ℕ} (hp : p.Prime) (h : p ∣ n ! + 1) :
    n < p := by
  by_contra hle
  push_neg at hle
  have h1 : p ∣ n ! := hp.dvd_factorial.2 hle
  have h2 : p ∣ 1 := (Nat.dvd_add_right h1).1 h
  exact hp.one_lt.ne' (Nat.dvd_one.1 h2)

theorem witness_lt_minFac {u n : ℕ} (hu : u ≠ 1) (h : n ! + 1 ≡ 0 [MOD u]) :
    n < u.minFac :=
  lt_of_prime_dvd_factorial_add_one (Nat.minFac_prime hu)
    ((Nat.minFac_dvd u).trans (Nat.modEq_zero_iff_dvd.1 h))

theorem witness_mul_self_lt {u n : ℕ} (hu : u.Composite) (h : n ! + 1 ≡ 0 [MOD u]) :
    n * n < u := by
  have h1 : n < u.minFac := witness_lt_minFac (by omega) h
  have h2 : u.minFac ^ 2 ≤ u := Nat.minFac_sq_le_self (by omega) hu.2
  calc n * n < u.minFac * u.minFac := Nat.mul_self_lt_mul_self h1
    _ = u.minFac ^ 2 := (sq _).symm
    _ ≤ u := h2

/-- Lemma 3 of proof.md (Wilson reflection). -/
theorem factorial_mul_factorial_reflect (p : ℕ) [hp : Fact p.Prime] :
    ∀ j n : ℕ, n + j = p - 1 → ((n ! : ℕ) : ZMod p) * ((j ! : ℕ) : ZMod p) = (-1) ^ (j + 1) := by
  intro j
  induction j with
  | zero =>
    intro n hn
    simp only [Nat.add_zero] at hn
    subst hn
    simp [ZMod.wilsons_lemma]
  | succ j ih =>
    intro n hn
    have h1 := ih (n + 1) (by omega)
    have hrel : ((n : ZMod p) + 1 + ((j : ZMod p) + 1)) = 0 := by
      have hsum : n + 1 + (j + 1) = p := by have := hp.out.two_le; omega
      have h0 : ((n + 1 + (j + 1) : ℕ) : ZMod p) = 0 := by rw [hsum]; exact ZMod.natCast_self p
      push_cast at h0
      linear_combination h0
    rw [Nat.factorial_succ] at h1
    rw [Nat.factorial_succ]
    push_cast at h1 ⊢
    linear_combination ((n ! : ℕ) : ZMod p) * ((j ! : ℕ) : ZMod p) * hrel - h1

theorem natCast_factorial_ne_zero (p : ℕ) [hp : Fact p.Prime] {j : ℕ} (hj : j < p) :
    ((j ! : ℕ) : ZMod p) ≠ 0 := by
  rw [Ne, ZMod.natCast_eq_zero_iff_dvd, hp.out.dvd_factorial]
  omega

/-- Corollary of Lemma 3: `p ∣ n ! + 1 ↔ j ! ≡ (-1)^j (mod p)` where `n + j = p - 1`. -/
theorem prime_dvd_factorial_add_one_iff (p : ℕ) [hp : Fact p.Prime] {n j : ℕ}
    (h : n + j = p - 1) : p ∣ n ! + 1 ↔ ((j ! : ℕ) : ZMod p) = (-1) ^ j := by
  have key := factorial_mul_factorial_reflect p j n h
  rw [← ZMod.natCast_eq_zero_iff_dvd]
  push_cast
  constructor
  · intro h0
    have hn : ((n ! : ℕ) : ZMod p) = -1 := by linear_combination h0
    rw [hn] at key
    linear_combination -key
  · intro hj
    rw [hj] at key
    have hsq : ((-1 : ZMod p) ^ j) * ((-1) ^ j) = 1 := by rw [← mul_pow]; simp
    linear_combination ((-1 : ZMod p) ^ j) * key - (((n ! : ℕ) : ZMod p) + 1) * hsq

/-- `((p-1)/2)! ^ 2 ≡ (-1)^((p+1)/2) (mod p)` for an odd prime `p`. -/
theorem middle_factorial_sq (p : ℕ) [hp : Fact p.Prime] (hodd : p % 2 = 1) :
    ((((p - 1) / 2) ! : ℕ) : ZMod p) ^ 2 = (-1) ^ ((p + 1) / 2) := by
  have h := factorial_mul_factorial_reflect p ((p - 1) / 2) ((p - 1) / 2) (by omega)
  rw [sq, h]
  congr 1
  omega

/-- For `p ≡ 1 (mod 4)` the middle index `(p-1)/2` is never a witness for `p`. -/
theorem not_dvd_middle_of_mod_four_eq_one (p : ℕ) [hp : Fact p.Prime] (h4 : p % 4 = 1) :
    ¬ p ∣ ((p - 1) / 2) ! + 1 := by
  intro hd
  have hsq := middle_factorial_sq p (by omega)
  rw [← ZMod.natCast_eq_zero_iff_dvd] at hd
  push_cast at hd
  have hm : ((((p - 1) / 2) ! : ℕ) : ZMod p) = -1 := by linear_combination hd
  rw [hm] at hsq
  have he : (p + 1) / 2 % 2 = 1 := by omega
  rw [← Nat.div_add_mod ((p + 1) / 2) 2, he, pow_add, pow_mul] at hsq
  norm_num at hsq
  -- hsq : 1 = -1 in ZMod p, impossible for p > 2
  have h2 : (2 : ZMod p) = 0 := by linear_combination -hsq
  have : ((2 : ℕ) : ZMod p) = 0 := by exact_mod_cast h2
  rw [ZMod.natCast_eq_zero_iff_dvd] at this
  have := Nat.le_of_dvd (by norm_num) this
  omega

/-- Odd witnesses `n < p - 1` of an odd prime `p` come in pairs `{n, p - 1 - n}`. -/
theorem reflect_odd (p : ℕ) [hp : Fact p.Prime] (hodd : p % 2 = 1) {n j : ℕ}
    (h : n + j = p - 1) (hn2 : n % 2 = 1) (hn : p ∣ n ! + 1) : p ∣ j ! + 1 := by
  have hj2 : j % 2 = 1 := by omega
  rw [prime_dvd_factorial_add_one_iff p (show j + n = p - 1 by omega)]
  rw [← ZMod.natCast_eq_zero_iff_dvd] at hn
  push_cast at hn
  rw [← Nat.div_add_mod n 2, hn2, pow_add, pow_mul]
  norm_num
  linear_combination hn

end Erdos1073
