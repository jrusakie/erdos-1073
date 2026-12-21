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

The memory use is small (a few hundred MB at X = 10^15). Rough timings on an Apple M5 Pro
with 13 threads: `sweep` X = 10^11 in 2.5 s, 10^13 in ~4 min, 10^14 in ~44 min;
`verify_sweep` X = 10^12 in 2 min, 10^13 in ~20 min, 10^14 in ~4 h.

## Theory and heuristics

| Program | Role |
|---|---|
| `constants.py` | The constants of Theorem 1: c(θ) = Σ_s I_s(1/(s+θ)) and the elementary c_e(θ), for θ = 1, 2/3, 1/2. |
| `model.c` | Finite-x prediction of the heuristic model (§4.1–4.2), split by Ω(u). `model XMAX`. |
| `pairstats.py` | From a pair file: exact g(p) for all p ≤ √X, its distribution vs the model (§4.3) with χ² by class and range, the middle-index fraction, structural checks of Lemma 3 (Wilson, odd pairs, even pairs, middle index), and N(y). `pairstats.py PAIRS X`. |

## Lean

| Program | Role |
|---|---|
| `gen_lean_table.py` | Writes `lean/Erdos1073/Table.lean` (kernel certificates for every u below a bound) from a list. |
| `check_lean_defs.sh` | Checks that `lean/Erdos1073/Defs.lean` has the exact formal-conjectures definitions (needs network). |
| `check_lean.sh` | Builds `lean/` and checks with `lean/CheckAxioms.lean` that every theorem uses only `propext`, `Classical.choice` and `Quot.sound`; prints `LEAN OK`. |

## Checks for non-specialists

| Program | Role |
|---|---|
| `check_counts.py` | Compares a list with the published values (erdosproblemaday, [Ja26], pending OEIS edit). |
| `spot_check.py` | Re-checks random rows of a list with exact Python integers, independently of the C code. |

Step-by-step instructions in Spanish: `COMPROBACIONES.md`.
