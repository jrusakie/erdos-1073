#!/bin/sh
# run_main.sh X [THREADS] -- stage 1 (sweep) + stage 2 (combine) for one bound X.
# Outputs: data/raw/pairs_X.txt, data/list_X.txt, data/counts_X.txt, logs in data/raw/.
set -e
X=$1; T=${2:-14}
cd "$(dirname "$0")/.."
mkdir -p data/raw
./code/bin/sweep "$X" "$T" "data/raw/pairs_$X.txt" > "data/raw/sweep_$X.out" 2> "data/raw/sweep_$X.log"
python3 code/combine.py "data/raw/pairs_$X.txt" "$X" "data/list_$X.txt" "data/counts_$X.txt" > "data/raw/combine_$X.out"
cat "data/raw/combine_$X.out"
