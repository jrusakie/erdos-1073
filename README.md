# Erdős Problem #1073: composite divisors of n! + 1

For x ≥ 1 let A(x) be the number of composite u < x that divide n! + 1 for some n
(`Erdos1073.A` in [formal-conjectures](https://github.com/google-deepmind/formal-conjectures);
[erdosproblems.com/1073](https://www.erdosproblems.com/1073); OEIS
[A256519](https://oeis.org/A256519)). Erdős asked whether A(x) ≤ x^{o(1)}. The question
remains open; this repository contains partial results.

## Results

Full statements, proofs and references: [`proof.md`](proof.md). Each statement there is
labelled proved, cited, heuristic, computed or formal.

1. **Upper bound (proved, §2).** A(x) ≤ (c + o(1)) x/log x with c = 0.592551…. The best
   bound we found in the literature is A(x) ≪ x/√(log x · loglog x) (B. Jain, 2026). The new
   ingredient is a count through the least prime factor and a witness (Lemma 5), combined with
   Stewart's O(p^{2/3}) bound for the number of n < p with p | n!+1 (Lemma 6). If that number
   is p^{o(1)} on average, then A(x) = o(x/log x).
2. **Exact values (computed, §5).** A(x) for every x ≤ 10^14, with the complete list of the
   211 588 composite u < 10^14, their witnesses and factorizations (`data/`). For example
   A(10^12) = 29 985, A(10^13) = 78 773 and A(10^14) = 211 588. The list agrees with Jain's
   list below 10^12, with the OEIS b-files and with the values certified by
   erdosproblemaday.com. The pair lists of the main program are reproduced exactly by an
   independent implementation at every power of ten up to 10^14, and every listed u is
   re-certified with exact arithmetic.
3. **Heuristics (§4).** The Beeren–Harvey–Trudgian model, transferred to
   g(p) = #{1 ≤ n < p : p | n!+1}, is tested against the exact g(p) for all 664 579 primes
   below 10^7; the data also reproduce their published Table 2 exactly up to 10^7. Our
   finite-x version of Jain's model for A(x), evaluated by exact enumeration, is within
   1.72 % of the data on the grid {1, 2, 5}·10^k for 10^9 ≤ x ≤ 10^14, and within 0.45 %
   from 10^12 on.
4. **Lean 4 (formal, §6).** The elementary lemmas (Lemmas 1–3, Corollary 4), the new
   counting lemma (Lemma 5) and Stewart's bound (Lemma 6, in the exact form J³ ≤ 27N²),
   which are the inputs of Theorem 1 specific to factorials; a verified decision procedure,
   A(10^4) = 28 evaluated by the Lean kernel, and 960 ≤ A(2·10^8) from 960 kernel-checked
   certificates. Everything is stated for `Erdos1073.A` exactly as defined in
   formal-conjectures. No `sorry`, no `native_decide`.

## How to check

- [`COMPROBACIONES.md`](COMPROBACIONES.md) (in Spanish): ten checks that need no
  mathematics, each a command with its expected output.
- [`code/README.md`](code/README.md): build instructions and the role of every program.
- `./code/check_lean.sh` builds the Lean project and prints the axioms used.
- `shasum -a 256 -c data/SHA256SUMS` checks the data files.

## Layout

| Path | Content |
|---|---|
| `proof.md` | The mathematics: statements, proofs, heuristics, computational method, results. |
| `code/` | C and Python programs (standard library only). |
| `data/` | Lists and counts up to 10^12, 10^13 and 10^14; the model's prediction up to 10^14; hashes; verification log. |
| `lean/` | Lean 4 / Mathlib project. |
| `notes/` | Literature survey (Spanish) and the referee reports on the drafts. |
| `RESEARCH.md` | Working diary (Spanish). |

## How this was made

The research, the code, the computations, the Lean formalization and the literature survey
were done by Claude Opus 5.5 (Anthropic), working in Claude Code, at the request of
Juan Rusakiewicz Serna (@jrusakie). Each draft of `proof.md` was reviewed by a separate Claude Opus 5.5
instance acting as an adversarial referee (`notes/review_proof_*.md`), and every reported
problem was addressed. The work has not been peer reviewed by humans.
