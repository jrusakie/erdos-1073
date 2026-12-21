# code/

Programs used for `proof.md`. Everything is plain C (clang, Apple Silicon / any 64-bit Unix)
and Python 3 standard library; no external packages. Binaries go to `code/bin/` (ignored by git).

## Build

```sh
mkdir -p code/bin
clang -O3 -mcpu=native -ffp-contract=off -Wall -Wextra -pthread -o code/bin/sweep code/sweep.c
clang -O3 -mcpu=native -Wall -Wextra -pthread -o code/bin/verify_sweep code/verify_sweep.c
clang -O3 -Wall -Wextra -pthread -o code/bin/brute code/brute.c
clang -O3 -Wall -Wextra -pthread -o code/bin/check_table code/check_table.c
clang -O3 -Wall -Wextra -o code/bin/model code/model.c -lm
clang -O3 -Wall -Wextra -o code/bin/model_naive code/model_naive.c -lm
clang -O2 -Wall -Wextra -o code/bin/jain_F code/jain_F.c -lm
clang -O2 -Wall -Wextra -o code/bin/check_remark43 code/check_remark43.c
clang -O2 -Wall -Wextra -o code/bin/prime_counts code/prime_counts.c -lm
```

`sweep.c` uses NEON intrinsics (`arm_neon.h`); `-ffp-contract=off` keeps the compiler from
fusing the floating-point operations whose exactness is proved in Lemma C1 of `proof.md`
(the one intended fused operation is written explicitly).

## Exact computation of A(X)

| Program | Role |
|---|---|
| `sweep.c` | Stage 1: all pairs (n, q), q prime, q \| n!+1, n < min(q, X/q), with the q-adic valuation when q² < X. `sweep X THREADS OUT`. |
| `combine.py` | Stage 2: rebuilds every composite u < X from the pairs sharing the same n. `combine.py PAIRS X LIST [COUNTS]`. |
| `run_main.sh` | Stage 1 + 2 for one X: `run_main.sh X [THREADS]` → `data/list_X.txt`, `data/counts_X.txt`. |
| `verify_sweep.c` | Independent stage 1, written separately: every prime q ≤ (X−1)/2 and every n from 1 (no shortcut n₀(q)), Montgomery integer arithmetic, no floating point, its own sieve with a block-cover self-check; prints the number of primes processed, π((X−1)/2) − 1. Same output format. `verify_sweep X THREADS OUT`. |
| `run_verify.sh` | `run_verify.sh X [THREADS]`: runs `verify_sweep` and compares its pair list with the main one (data lines only); appends the result and the prime count to `data/raw/verify_runs.log` (not published; the curated copy is `data/verification.log`). |
| `brute.c` | Definition-level check: for every odd composite u < X, tests every n < P⁻(u) (Lemma 1). `brute X THREADS OUT` (X ≤ 2^40). |
| `run_brute.sh` | `run_brute.sh X LIST [THREADS]`: runs `brute` and compares (u, witnesses) with a list. |
| `check_table.c` | Re-verifies every row of a final list with exact 128-bit arithmetic: factorization, primality of the factors (deterministic Miller–Rabin), n!+1 ≡ 0 (mod u) for each witness, n < P⁻(u). `check_table LIST X THREADS [EXPECTED]`. |

The memory use is small (a few hundred MB at X = 10^15). Timings of our runs on an Apple
M5 Pro: `sweep` with 14 threads X = 10^12 in 24 s, 10^13 in 4.4 min, 10^14 in 44 min
(logs `data/raw/sweep_X.log`, not published); `verify_sweep` with 13 threads X = 10^12 in
2 min, 10^13 in 21 min, 10^14 in about 4 h (`data/verification.log`).

## Theory and heuristics

| Program | Role |
|---|---|
| `constants.py` | The constants of Theorem 1: c(θ) = Σ_s I_s(1/(s+θ)) and the elementary c_e(θ), for θ = 1, 2/3, 1/2. |
| `model.c` | Finite-x prediction E(x) of the heuristic model (§4.1–4.2): exact enumeration of all composite u < x coprime to 6, by Ω(u), with the condition n!+1 ≥ u (columns E…) and without it (columns U…); prime sums from a sieve up to T0 = 10^8 and from Lucy_Hedgehog tables beyond. `model XMAX [T0]`; the 10^14 output is `data/model_1e14.txt` (about 2 min). |
| `model_naive.c` | Naive reference for `model.c` up to 4·10^9: factors every u < X with a segmented sieve and evaluates W(u) from its definition. `model_naive X` (2·10^9: about 25 s). |
| `model_check.py` | Regression test of `model.c`: every column against a direct summation of W(u) over all u < x at x = 10^5 and 10^6; with `--deep`, also against `model_naive` at every grid point up to 2·10^9, with T0 = 10^8 and T0 = 10^5 (Lucy tables). Prints `MODEL CHECK OK`. |
| `model_table.py` | The tables of §4.2 from the model output and a list: `model_table.py data/model_1e14.txt data/list_100000000000000.txt`. |
| `jain_F.c` | Jain's finite sum F(x) ([Ja26, §5]) as we read it (formula in the header), for x = 10^4, …, 10^9; it reproduces his Table 1 (§4.1). `jain_F [XMAX]` (a few seconds). |
| `pairstats.py` | From a pair file: exact g(p) for all p ≤ √X, its distribution vs the model (§4.3) with χ² by class and range, the middle-index fraction, structural checks of Lemma 3 (Wilson, odd pairs, even pairs, middle index), and N(y); also [BHT13, Table 2] up to √X. `pairstats.py PAIRS X`. |
| `check_remark43.c` | Remark 4.3 checked directly (n! mod p for every n): all cases of the proof and both identities for every prime 5 ≤ p ≤ P, BHT's count of primes below 10^4 with N⁺(p) = 0 and their Table 2 up to 10^5; with a pair file, also g(p) against the pairs. `check_remark43 [P] [PAIRS]` (P = 5·10^5: about a minute). |
| `prime_counts.c` | Lucy_Hedgehog's method: π((X−1)/2) − 1 (the prime count `verify_sweep` must report) and the number of pairs Σ_q min(q−1, ⌊(X−1)/q⌋), for X = 10^9, …, XMAX. `prime_counts [XMAX]` (10^14: about 11 s). |

## Lean

| Program | Role |
|---|---|
| `gen_lean_table.py` | Writes `lean/Erdos1073/Table.lean` (kernel certificates for every u below a bound) from a list. |
| `check_lean_defs.sh` | Checks that `lean/Erdos1073/Defs.lean` has the exact formal-conjectures definitions (needs network). |
| `check_lean.sh` | Builds `lean/` and checks with `lean/CheckAxioms.lean` that the main theorems (21; the auxiliary ones enter through them) use only `propext`, `Classical.choice` and `Quot.sound`; prints `LEAN OK`. |

## Checks for non-specialists

| Program | Role |
|---|---|
| `check_counts.py` | Compares a list with the published values (erdosproblemaday, [Ja26], pending OEIS edit). |
| `spot_check.py` | Re-checks random rows of a list with exact Python integers, independently of the C code. |

Step-by-step instructions in Spanish: `COMPROBACIONES.md`.
