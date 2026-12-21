#!/bin/sh
# run_verify.sh X [THREADS] -- independent stage 1 (verify_sweep) for bound X and comparison of
# its pair list with the main sweep's (data/raw/pairs_X.txt), ignoring the header comment lines.
# Appends one line to data/raw/verify_runs.log.
set -e
X=$1; T=${2:-13}
cd "$(dirname "$0")/.."
mkdir -p data/raw
start=$(date +%s)
./code/bin/verify_sweep "$X" "$T" "data/raw/ver_pairs_$X.txt" > "data/raw/verify_$X.out" 2> "data/raw/verify_$X.err"
end=$(date +%s)
a=$(grep -v '^#' "data/raw/pairs_$X.txt" | shasum -a 256 | cut -c1-16)
b=$(grep -v '^#' "data/raw/ver_pairs_$X.txt" | shasum -a 256 | cut -c1-16)
n=$(grep -vc '^#' "data/raw/ver_pairs_$X.txt")
np=$(sed -n 's/.*processed: \([0-9]*\).*/\1/p' "data/raw/verify_$X.err")
if [ "$a" = "$b" ]; then r=IDENTICAL; else r=DIFFERENT; fi
echo "X=$X verify_sweep primes=$np pairs=$n sha256(data lines) main=$a verify=$b -> $r ($((end-start)) s, $T threads)" | tee -a data/raw/verify_runs.log
