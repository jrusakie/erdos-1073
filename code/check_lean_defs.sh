#!/bin/sh
# check_lean_defs.sh -- check that lean/Erdos1073/Defs.lean contains, character for character,
# the definitions of `Nat.Composite` and `Erdos1073.A` of google-deepmind/formal-conjectures.
# Needs network access (raw.githubusercontent.com). Optional argument: a git ref (default main).
set -e
REF=${1:-main}
BASE="https://raw.githubusercontent.com/google-deepmind/formal-conjectures/$REF"
cd "$(dirname "$0")/.."
tmp=$(mktemp -d)
curl -sSfL "$BASE/FormalConjecturesForMathlib/Data/Nat/Prime/Composite.lean" -o "$tmp/Composite.lean"
curl -sSfL "$BASE/FormalConjectures/ErdosProblems/1073.lean" -o "$tmp/1073.lean"
ok=1
for pat in 'abbrev Nat.Composite' 'noncomputable def A'; do
  up=$(grep -h "^$pat" "$tmp/Composite.lean" "$tmp/1073.lean" | head -1)
  ours=$(grep -h "^$pat" lean/Erdos1073/Defs.lean | head -1)
  if [ -n "$up" ] && [ "$up" = "$ours" ]; then
    echo "IDENTICAL: $ours"
  else
    echo "DIFFERENT:"; echo "  upstream: $up"; echo "  ours:     $ours"; ok=0
  fi
done
grep -q '^namespace Erdos1073' "$tmp/1073.lean" && grep -q '^namespace Erdos1073' lean/Erdos1073/Defs.lean \
  && echo "IDENTICAL: namespace Erdos1073" || { echo "namespace differs"; ok=0; }
grep -q '^open Nat Filter' "$tmp/1073.lean" && grep -q '^open Nat Filter' lean/Erdos1073/Defs.lean \
  && echo "IDENTICAL: open Nat Filter" || { echo "open differs"; ok=0; }
rm -rf "$tmp"
[ $ok = 1 ] && echo "OK: definitions match formal-conjectures@$REF" || { echo "MISMATCH"; exit 1; }
