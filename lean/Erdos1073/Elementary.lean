import Erdos1073.Basic
import Mathlib.NumberTheory.Wilson
import Mathlib.NumberTheory.ArithmeticFunction.Misc

/-!
# Lemma 2 and Corollary 4 of proof.md

* `cardFactors_factorial_add_one_le` (Lemma 2): for `n ≥ 2`, `n ! + 1` has at most `n - 1`
  prime factors counted with multiplicity, `Ω(n ! + 1) ≤ n - 1`.
* `mul_dvd_factorial_add_one_iff` (Corollary 4): for primes `p < q`,
  `p * q ∣ (p - 1)! + 1 ↔ q ∣ D_{q-p}`, where `D_j = j! - (-1)^j`.
-/

open Nat

namespace Erdos1073

/-- `n ! + 1 ≤ (n + 1) ^ (n - 1)` for `n ≥ 2`. -/
theorem factorial_add_one_le_pow {n : ℕ} (hn : 2 ≤ n) : n ! + 1 ≤ (n + 1) ^ (n - 1) := by
  induction n, hn using Nat.le_induction with
  | base => decide
  | succ n hn ih =>
    have h1 : (n + 1)! + 1 ≤ (n + 1) * (n ! + 1) := by
      rw [Nat.factorial_succ, Nat.mul_add, Nat.mul_one]
      omega
    have h3 : (n + 1) * (n + 1) ^ (n - 1) = (n + 1) ^ n := by
      rw [← pow_succ']
      congr 1
      omega
    calc (n + 1)! + 1 ≤ (n + 1) * (n ! + 1) := h1
      _ ≤ (n + 1) * (n + 1) ^ (n - 1) := Nat.mul_le_mul_left _ ih
      _ = (n + 1) ^ n := h3
      _ ≤ (n + 1 + 1) ^ n := Nat.pow_le_pow_left (by omega) n
      _ = (n + 1 + 1) ^ (n + 1 - 1) := by rw [Nat.add_sub_cancel]

open ArithmeticFunction in
/-- **Lemma 2 of proof.md.** For `n ≥ 2`, `Ω(n ! + 1) ≤ n - 1`: every prime factor of
`n ! + 1` is at least `n + 1` (Lemma 1) and `n ! + 1 ≤ (n + 1) ^ (n - 1)`. -/
theorem cardFactors_factorial_add_one_le {n : ℕ} (hn : 2 ≤ n) :
    cardFactors (n ! + 1) ≤ n - 1 := by
  rw [cardFactors_apply]
  have hprod := Nat.prod_primeFactorsList (n := n ! + 1) (by omega)
  have hge : ∀ q ∈ (n ! + 1).primeFactorsList, n + 1 ≤ q := fun q hq =>
    lt_of_prime_dvd_factorial_add_one (Nat.prime_of_mem_primeFactorsList hq)
      (Nat.dvd_of_mem_primeFactorsList hq)
  have hpow := List.pow_length_le_prod _ _ hge
  rw [hprod] at hpow
  exact (Nat.pow_le_pow_iff_right (by omega)).mp (hpow.trans (factorial_add_one_le_pow hn))

/-- **Corollary 4 of proof.md.** For primes `p < q`:
`p * q ∣ (p - 1)! + 1 ↔ q ∣ (q - p)! - (-1) ^ (q - p)`. -/
theorem mul_dvd_factorial_add_one_iff {p q : ℕ} (hp : p.Prime) (hq : q.Prime) (hpq : p < q) :
    p * q ∣ (p - 1)! + 1 ↔ (q : ℤ) ∣ ((q - p)! : ℤ) - (-1) ^ (q - p) := by
  have := Fact.mk hp
  have := Fact.mk hq
  have h2 := hp.two_le
  have hwil : p ∣ (p - 1)! + 1 := by
    rw [← ZMod.natCast_eq_zero_iff]
    push_cast
    rw [ZMod.wilsons_lemma]
    ring
  have hcop : Nat.Coprime p q := (Nat.coprime_primes hp hq).mpr hpq.ne
  have hq' : q ∣ (p - 1)! + 1 ↔ (((q - p)! : ℕ) : ZMod q) = (-1) ^ (q - p) :=
    prime_dvd_factorial_add_one_iff q (by omega)
  have hint : (((q - p)! : ℕ) : ZMod q) = (-1) ^ (q - p) ↔
      (q : ℤ) ∣ ((q - p)! : ℤ) - (-1) ^ (q - p) := by
    rw [← ZMod.intCast_zmod_eq_zero_iff_dvd]
    push_cast
    rw [sub_eq_zero]
  rw [← hint, ← hq']
  constructor
  · intro h
    exact dvd_trans (dvd_mul_left q p) h
  · intro h
    exact hcop.mul_dvd_of_dvd_of_dvd hwil h

end Erdos1073
