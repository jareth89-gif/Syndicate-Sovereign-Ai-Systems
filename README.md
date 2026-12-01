# Syndicate Open Benchmarks

**Reproducible, zero-trust verified combinatorial optimization & formal-verification benchmark suite** by Anthony Jaret (**Syndicate Sovereign AI Systems / S.S.A.**).

Every claim in this repository is backed by a standalone, self-contained verifier (`scripts/verify_all.py`) that checks all certificates, test matrices, and synthesized LUT-6 netlists from scratch with zero hidden dependencies.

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
- **`syndicate_ca_solver_v3.cpp`**: 8-thread C++20 Nurmela Tabu solver with dynamic zero-truncation count tables, multi-basin warm-start row compression, capped PAWS dynamic tuple weights, exact joint-delta 2-cell compound moves, and $\mathrm{GF}(4)$ hyperoval $\mathrm{OA}(64; 3, 6, 4)$ seeding.
- **`syndicate_ca_group_v3.cpp`**: 8-thread C++20 exact group-action starter-row solver over $S_3$, $\mathrm{AGL}(1, 4)$, and $\mathrm{AGL}(1, 5)$ ($6\times$ to $20\times$ search-space compression with explicit full-matrix expansion).
- **`ca_verifier.py`**: Exhaustive $t$-way tuple coverage checker ($t \in \{2, 3, 4\}$) rejecting ragged matrices, out-of-range symbols, or any missing $t$-tuple.

| Family | Verified $N$ | Method | Verified $t$-Tuples | Wall Time | Artifact |
| :--- | :---: | :--- | :---: | :---: | :--- |
| $\mathrm{CAN}(4, 10, 2)$ | **24** | 8-thread Nurmela Tabu (`v2`/`v3`) | 3,360 / 3,360 (100%) | 0.006s | `verified/CA_N24_t4_k10_v2.json` |
| $\mathrm{CAN}(4, 12, 2)$ | **24** | Warm-start row compression (`v3`) | 7,920 / 7,920 (100%) | 0.005s | `verified/CA_N24_t4_k12_v2.json` |
| $\mathrm{CAN}(3, 14, 3)$ | **45** | $S_3$ group-action starters (`v3.5`) | 9,828 / 9,828 (100%) | 0.008s | `verified/CA_N45_t3_k14_v3.json` |
| $\mathrm{CAN}(3, 7, 4)$ | **88** | $\mathrm{AGL}(1, 4)$ starters (`v3.5`) | 2,240 / 2,240 (100%) | 0.017s | `verified/CA_N88_t3_k7_v4.json` |
| $\mathrm{CAN}(3, 8, 4)$ | **88** | $\mathrm{AGL}(1, 4)$ starters (`v3.5`) | 3,584 / 3,584 (100%) | 0.734s | `verified/CA_N88_t3_k8_v4.json` |
| $\mathrm{CAN}(3, 7, 5)$ | **165** | $\mathrm{AGL}(1, 5)$ starters (`v3.5`) | 4,375 / 4,375 (100%) | 0.028s | `verified/CA_N165_t3_k7_v5.json` |

*Honest note:* These match strong published/optimal bounds on several families (`24`, `45`, `88`) rather than setting new world records; breaking further on larger $k$ requires CPHF / cyclotomic starters and SAT/post-optimization hybrid passes.

### 3. EPFL Combinational Logic Synthesis (`epfl_logic_synthesis/`)
- **`epfl_aig_lut6_opt.cpp`** (v1): Zero-dependency portable C++20 binary `.aig` optimizer + $K=6$ priority-cut LUT mapper + equivalence verifier.
- **`epfl_mockturtle_v2.cpp`** (v2): Built on EPFL `lsils/mockturtle` + `kitty` + `lorina` (`rewrite` with 4-input complete NPN AIG library + MFFC SOP `refactoring` + `aig_resubstitution` + area-oriented `lut_map`), with bit-parallel equivalence verification comparing the original `.aig` directly against the final `klut_network` (exhaustive for $\mathrm{PI} \le 14$, up to 65,536 vectors for $\mathrm{PI} > 14$).
- **`epfl_verifier.py`**: Pure-Python `.aig`, `.aag`, `.blif`, and `.bench` (including `LUT 0x...`) netlist parser plus optional ABC `cec` hook.

**20/20 EPFL Suite Summary** (`epfl_v2_benchmark_report.json`):
- **AIG gates:** `462,884 -> 422,431` (**-40,453 gates** cut vs baseline; v1 cut `-2,028`)
- **LUT-6 count:** `163,989 (v1) -> 92,049 (v2)` (**-71,940 LUT-6s / -43.9%** across all 20 circuits; sum of published EPFL 2026 size records = `61,501`)
- **Highlights:** `bar` ties the EPFL record (`512` LUT-6, lvl 4); `ctrl` hits `27` LUT-6 vs record `25` (exhaustive 128-input proof); `dec` hits `272` vs `264` (exhaustive 256-input proof); `div` drops `-75.9%` LUT-6 (`27,831 -> 6,718`); `voter` drops `-59.1%` (`3,405 -> 1,393`); `hyp` (214,335 gates) drops `-42.5%` (`79,393 -> 45,612`).
- *Honest note:* Circuits dominated by global don't-cares and SAT exact subcircuit synthesis (`mem_ctrl`, `arbiter`, `div`, `cavlc`) remain above published SAT-exact records; bridging that remaining gap requires SAT-based window resynthesis (`percy`/`bill`/ABC `&mfs`).

---

## Quick Verification

Run the entire zero-trust verification suite in one command (Python 3.10+, standard library only):

```bash
python scripts/verify_all.py
```

Compile the C++20 Covering Array solvers:

```bash
clang++ -O3 -std=c++20 covering_arrays/syndicate_ca_solver_v3.cpp -o syndicate_ca_solver_v3
clang++ -O3 -std=c++20 covering_arrays/syndicate_ca_group_v3.cpp -o syndicate_ca_group_v3
./syndicate_ca_group_v3 3 14 3 7 1 5 42 ca_out.json 8
python covering_arrays/ca_verifier.py ca_out.json --t 3 --v 3
```

---

## Hardware & Workflow Notes

Developed on an Intel Core Ultra 7 + Intel Arc iGPU laptop alongside multi-engine cross-audit workflows (`Cerebras`, `Groq`, `NVIDIA NIM`, `AMD TokenLab`, `xAI Grok`, and local Vulkan inference), with every reported result independently checked by deterministic C++ / Python verifiers.

## License

MIT — see [`LICENSE`](LICENSE).
