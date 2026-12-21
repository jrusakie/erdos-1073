import Erdos1073.Decide

/-!
# `A (10^4) = 28`, checked by the Lean kernel

The certified values of erdosproblemaday.com and OEIS A256519 give `A(10^4) = 28`.
Here the count is evaluated by the kernel through the verified decision procedure `memB`
(`decide +kernel`, no `native_decide`, no `sorry`).
-/

open Nat

namespace Erdos1073

theorem card_10000 : ((Finset.range 10000).filter (fun u => memB u = true)).card = 28 := by
  decide +kernel

theorem A_10000 : A 10000 = 28 := by
  rw [A_eq_card, card_10000]
  norm_num

end Erdos1073
