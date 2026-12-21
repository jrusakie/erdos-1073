#!/bin/sh
# run_brute.sh X LISTFILE [THREADS] -- definition-level check (brute) for bound X, compared with
# the (u, witnesses) columns of LISTFILE restricted to u < X. Appends to data/raw/verify_runs.log.
set -e
X=$1; LIST=$2; T=${3:-13}
cd "$(dirname "$0")/.."
start=$(date +%s)
./code/bin/brute "$X" "$T" "data/raw/brute_$X.txt" 2> "data/raw/brute_$X.err"
end=$(date +%s)
a=$(grep -v '^#' "$LIST" | awk -v X="$X" '$1 < X+0 {print $1, $2}' | shasum -a 256 | cut -c1-16)
b=$(grep -v '^#' "data/raw/brute_$X.txt" | shasum -a 256 | cut -c1-16)
n=$(grep -vc '^#' "data/raw/brute_$X.txt")
if [ "$a" = "$b" ]; then r=IDENTICAL; else r=DIFFERENT; fi
echo "X=$X brute u=$n sha256(u witnesses) list=$a brute=$b -> $r ($((end-start)) s, $T threads)" | tee -a data/raw/verify_runs.log
