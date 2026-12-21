#!/bin/sh
# check_lean.sh -- build the Lean project and check that every theorem listed in
# lean/CheckAxioms.lean depends only on the three standard axioms of Lean/Mathlib
# (propext, Classical.choice, Quot.sound): no sorry (sorryAx), no native_decide
# (Lean.ofReduceBool / Lean.trustCompiler). Prints "LEAN OK ..." on success.
# Needs elan (https://lean-lang.org); the first run downloads the Mathlib cache (~8 GB).
set -e
cd "$(dirname "$0")/../lean"
LAKE=${LAKE:-$HOME/.elan/bin/lake}
[ -x "$LAKE" ] || LAKE=lake
"$LAKE" exe cache get > /dev/null 2>&1 || true
LEAN_NUM_THREADS=${LEAN_NUM_THREADS:-1} "$LAKE" build
out=$("$LAKE" env lean CheckAxioms.lean 2>&1)
echo "$out"
total=$(grep -c '^#print axioms' CheckAxioms.lean)
cnt=$(echo "$out" | grep -c -e 'depends on axioms' -e 'does not depend on any axioms' || true)
bad=$(echo "$out" | grep 'depends on axioms' | sed 's/.*depends on axioms: \[\(.*\)\]/\1/' \
      | tr ',' '\n' | tr -d ' ' | grep -v -x -e propext -e Classical.choice -e Quot.sound || true)
if [ -n "$bad" ]; then echo "LEAN FAIL: non-standard axioms: $bad"; exit 1; fi
if [ "$cnt" -ne "$total" ]; then echo "LEAN FAIL: $cnt of $total theorems reported"; exit 1; fi
echo "LEAN OK: $total theorems, axioms propext, Classical.choice, Quot.sound only"
