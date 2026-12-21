import Mathlib

/-!
# Definitions (verbatim copy from google-deepmind/formal-conjectures)

* `FormalConjecturesForMathlib/Data/Nat/Prime/Composite.lean`:
  `abbrev Nat.Composite (n : ℕ) : Prop := 1 < n ∧ ¬n.Prime`
* `FormalConjectures/ErdosProblems/1073.lean` (namespace `Erdos1073`, with `open Nat Filter`):
  `noncomputable def A (x : ℕ) : ℝ := {u | u.Composite ∧ ∃ n, n ! + 1 ≡ 0 [MOD u] ∧ u < x}.ncard`

The upstream files use the Lean module system (`module`, `public section`); the text of both
definitions below is character-for-character the upstream text (checked by
`code/check_lean_defs.sh`). Upstream pins Lean v4.34.1 and Mathlib v4.34.1, as does this project.
-/

abbrev Nat.Composite (n : ℕ) : Prop := 1 < n ∧ ¬n.Prime

open Nat Filter

namespace Erdos1073

/--
Let $A(x)$ count the number of composite $u < x$ such that $n!+1 \equiv 0 (\mod u)$ for some $n$.
-/
noncomputable def A (x : ℕ) : ℝ := {u | u.Composite ∧ ∃ n, n ! + 1 ≡ 0 [MOD u] ∧ u < x}.ncard

end Erdos1073
