# Syndicate Open Benchmarks

**Reproducible, zero-trust verified combinatorial optimization & formal-verification benchmark suite** by Anthony Jaret (**Syndicate Sovereign AI Systems / S.S.A.**).

Every claim in this repository is backed by a standalone, self-contained verifier (`scripts/verify_all.py`) that checks all certificates and test matrices from scratch with zero hidden dependencies.

---

## Included Benchmark Arenas

### 1. Finite-Field Covering Codes (`covering_codes/`)
Exact linear coset-union covering code certificates $K_q(n, R)$ over $\mathrm{GF}(q)$, independently verified from scratch via exact $\mathrm{GF}(q)$ rank checks, full syndrome-ball BFS, and 100% coverage of all $q^r$ syndromes (`covering_codes/verify_covcode_syndrome.py`):

| Target | Verified Upper Bound ($M$) | Published Baseline (Nov 2026 Ledger) | Delta | Syndrome Space ($q^r$) | Certificate |
| :--- | :---: | :---: | :---: | :---: | :--- |
| $K_8(8, 5)$ | **64** | 79 | **-15** | 262,144 (`0` uncovered) | `WR_COVCODE_SYN_q8_n8_R5_M64.json` |
| $K_{11}(8, 4)$ | **1,331** | 1,681 | **-350** | 161,051 (`0` uncovered) | `WR_COVCODE_SYN_q11_n8_R4_M1331.json` |
| $K_{13}(8, 4)$ | **2,197** | 3,249 | **-1,052** | 371,293 (`0` uncovered) | `WR_COVCODE_SYN_q13_n8_R4_M2197.json` |

### 2. Combinatorial Software Testing — Covering Arrays (`covering_arrays/`)
- **`syndicate_ca_solver.cpp`**: Portable C++20 Simulated Annealing + Tabu Search solver with incremental $t$-way missing-tuple delta scoring for $\mathrm{CA}(N; t, k, v)$.
- **`ca_verifier.py`**: Exhaustive $t$-way tuple coverage checker ($t \in \{2, 3, 4\}$) that rejects ragged matrices, out-of-range symbols, or any single missing $t$-tuple.
- **`ca_3_6_2.json`**: Sample C++ solver output verified to 100% triple coverage.

### 3. EPFL Combinational Logic Synthesis (`epfl_logic_synthesis/`)
- **`epfl_verifier.py`**: Pure-Python `.aig`, `.aag`, `.blif`, and `.bench` netlist parser reporting exact primary inputs, primary outputs, latches, gate counts, and logic depth, plus a Berkeley ABC `cec` formal combinational-equivalence hook when `abc` is installed.

---

## Quick Verification

Run the entire zero-trust verification suite in one command (Python 3.10+, standard library only):

```bash
python scripts/verify_all.py
```

Compile the C++20 Covering Array solver:

```bash
g++ -O3 -std=c++20 covering_arrays/syndicate_ca_solver.cpp -o syndicate_ca_solver
./syndicate_ca_solver 3 6 2 12 3 42 ca_out.json
python covering_arrays/ca_verifier.py ca_out.json --t 3 --v 2
```

---

## Hardware & AI Workflow Notes

Developed on a heterogeneous local setup (Intel Core Ultra 7 + Intel Arc iGPU + Galaxy S26 Ultra local lanes) alongside **AMD TokenLab** (`DeepSeek-V4.1-Flash`, `Qwen3.8-27B`, `Gemma-4-31B-IT`) for code review and synthesis strategy drafting, with planned ROCm / AMD Instinct MI300X GPU kernel expansion for large-scale syndrome covering and covering-array batch search.

## License

MIT — see [`LICENSE`](LICENSE).
