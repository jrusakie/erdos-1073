import Erdos1073

/-! Run with `lake env lean CheckAxioms.lean`: every result must depend only on
`propext`, `Classical.choice` and `Quot.sound` (no `sorryAx`, no `Lean.ofReduceBool`). -/

#print axioms Erdos1073.lt_of_prime_dvd_factorial_add_one
#print axioms Erdos1073.witness_lt_minFac
#print axioms Erdos1073.witness_mul_self_lt
#print axioms Erdos1073.factorial_mul_factorial_reflect
#print axioms Erdos1073.prime_dvd_factorial_add_one_iff
#print axioms Erdos1073.middle_factorial_sq
#print axioms Erdos1073.not_dvd_middle_of_mod_four_eq_one
#print axioms Erdos1073.reflect_odd
#print axioms Erdos1073.cardFactors_factorial_add_one_le
#print axioms Erdos1073.mul_dvd_factorial_add_one_iff
#print axioms Erdos1073.card_shift_le
#print axioms Erdos1073.card_factorial_eq_cube_le
#print axioms Erdos1073.card_witnesses_cube_le
#print axioms Erdos1073.card_finset_sym
#print axioms Erdos1073.card_le_sum_g_choose
#print axioms Erdos1073.g_cube_le
#print axioms Erdos1073.H_finite_and_ncard_le
#print axioms Erdos1073.A_eq_card
#print axioms Erdos1073.card_le_A
#print axioms Erdos1073.A_10000
#print axioms Erdos1073.A_ge_cert2e8
