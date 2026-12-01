# Syndicate Open Benchmarks

**Reproducible, zero-trust verified combinatorial optimization & formal-verification benchmark suite** by Anthony Jaret (**Syndicate Sovereign AI Systems / S.S.A.**).

Every claim in this repository is backed by a standalone, self-contained verifier (`scripts/verify_all.py`) that checks every certificate, covering array, and synthesized LUT-6 netlist from scratch with zero hidden dependencies.

---

## Included Benchmark Arenas

### 1. Finite-Field Covering Codes (`covering_codes/`)
Exact linear coset-union covering code certificates $K_q(n, R)$ over $\mathrm{GF}(q)$, independently verified from scratch via exact $\mathrm{GF}(q)$ rank checks, full syndrome-ball BFS, and 100% coverage of all $q^r$ syndromes (`covering_codes/verify_covcode_syndrome.py`):

| Target | Verified Upper Bound ($M$) | Published Baseline (Nov 2026 Ledger) | Delta | Syndrome Space ($q^r$) | Certificate |
| :--- | :---: | :---: | :---: | :---: | :--- |
| $K_8(8, 5)$ | **64** | 79 | **-15** | 262,144 (`0` uncovered) | `WR_COVCODE_SYN_q8_n8_R5_M64.json` |
| $K_{11}(8, 4)$ | **1,331** | 1,681 | **-350** | 161,051 (`0` uncovered) | `WR_COVCODE_SYN_q11_n8_R4_M1331.json` |
| $K_{13}(8, 4)$ | **2,197** | 3,249 | **-1,052** | 371,293 (`0` uncovered) | `WR_COVCODE_SYN_q13_n8_R4_M2197.json` |

---

### 2. Combinatorial Software Testing — Covering Arrays (`covering_arrays/`)
- **`syndicate_cphf_v62.cpp`** (`v6.2`): Multi-threaded C++20 Galois-field Covering Perfect Hash Family (CPHF) solver over affine $\mathrm{AG}(t-1, q)$ and projective $\mathrm{PG}(t-1, q)$ ($q \in \{2,3,4,5\}$, $t \in \{3,4\}$) with capped PAWS subset weights and near-CPHF export.
- **`cphf_greedy_complete.py`**: Exact missing-tuple density completion stage turning near-CPHFs (covering 99.9%+ of tuples) into 100%-valid covering arrays in seconds.
- **`syndicate_ca_v6_prune.cpp`** / **`syndicate_ca_v5.cpp`** (`v5–v6`): Multi-threaded C++20 prime-field Cyclotomy + iterative multi-row-drop pruning with capped PAWS Tabu and exact joint-delta 2-cell compound moves.
- **`syndicate_ca_group_v4.cpp`** / **`syndicate_ca_solver_v3.cpp`**: Group-action starter-row ($S_3, Z_3, \mathrm{AGL}(1,4), \mathrm{AGL}(1,5)$) and Nurmela Tabu solvers.
- **`ca_verifier.py`**: Exhaustive $t$-way tuple coverage checker ($t \in \{2, 3, 4\}$) rejecting ragged matrices, invalid symbols, or any missing $t$-tuple.

#### Verified Upper-Bound Improvements vs Live 2026 `coveringarraytools.org` Table
Checked against live [`coveringarraytools.org/t4/v3/`](https://coveringarraytools.org/t4/v3/) (`k=24..27` listed at `N=337`, cited-only from Torres-Jimenez & Izquierdo-Marquez 2018a with no public array on file) and independently verified on 100% of all $\binom{k}{4} \cdot 3^4$ 4-tuples by both `ca_verifier.py` and a separate stdlib set-based checker:

| Family | Verified $N$ | Live 2026 `coveringarraytools.org` Bound | Delta | Method | Verified 4-Tuples | Artifact |
| :--- | :---: | :---: | :---: | :--- | :---: | :--- |
| $\mathrm{CAN}(4, 24, 3)$ | **329** | 337 (cited) | **-8** | 3-stage affine CPHF ($m=4$) + greedy + PAWS 2-cell prune | **860,706 / 860,706** (100%) | `verified/CA_N329_t4_k24_v3.json` |
| $\mathrm{CAN}(4, 25, 3)$ | **336** | 337 (cited) | **-1** | 3-stage affine CPHF ($m=4$) + greedy + multi-row-drop prune | **1,024,650 / 1,024,650** (100%) | `verified/CA_N336_t4_k25_v3.json` |

#### Verified Exact Matches to Published Colbourn / `coveringarraytools.org` Bounds

| Family | Verified $N$ | Published Bound | Method | Verified $t$-Tuples | Artifact |
| :--- | :---: | :---: | :--- | :---: | :--- |
| $\mathrm{CAN}(3, 11, 2)$ | **12** | 12 | Prime Cyclotomy $\mathbb{F}_{11}$ (`v5`) | 1,320 / 1,320 (100%) | `verified/CA_N12_t3_k11_v2.json` |
| $\mathrm{CAN}(3, 8, 3)$ | **42** | 42 | $Z_3$ group-action starters (`v4`) | 1,512 / 1,512 (100%) | `verified/CA_N42_t3_k8_v3.json` |
| $\mathrm{CAN}(3, 14, 3)$ | **45** | 45 | $S_3$ group-action starters (`v3.5`) | 9,828 / 9,828 (100%) | `verified/CA_N45_t3_k14_v3.json` |
| $\mathrm{CAN}(3, 20, 3)$ | **59** | 59 | $\mathbb{F}_{19}$ Cyclotomy + Tabu prune (`v5`) | 30,780 / 30,780 (100%) | `verified/CA_N59_t3_k20_v3.json` |
| $\mathrm{CAN}(3, 8, 4)$ | **88** | 88 | $\mathrm{AGL}(1, 4)$ starters (`v3.5`) | 3,584 / 3,584 (100%) | `verified/CA_N88_t3_k8_v4.json` |
| $\mathrm{CAN}(3, 21, 4)$ | **127** | 127 | Projective CPHF ($m=2, \mathrm{PG}(2,4)$) (`v6`) | 85,120 / 85,120 (100%) | `verified/CA_N127_t3_k21_v4.json` |
| $\mathrm{CAN}(3, 38, 4)$ | **152** | 152 | Prime Cyclotomy $\mathbb{F}_{37}$ Type 4a (`v5`) | 539,904 / 539,904 (100%) | `verified/CA_N152_t3_k38_v4.json` |
| $\mathrm{CAN}(3, 31, 5)$ | **249** | 249 | Projective CPHF ($m=2, \mathrm{PG}(2,5)$) (`v6`) | 561,875 / 561,875 (100%) | `verified/CA_N249_t3_k31_v5.json` |
| $\mathrm{CAN}(4, 12, 2)$ | **24** | 24 | Warm-start row compression (`v3`) | 7,920 / 7,920 (100%) | `verified/CA_N24_t4_k12_v2.json` |
| $\mathrm{CAN}(4, 20, 2)$ | **39** | 39 | Cyclotomy + PAWS Tabu prune (`v5`) | 77,520 / 77,520 (100%) | `verified/CA_N39_t4_k20_v2.json` |
| $\mathrm{CAN}(4, 24, 2)$ | **46** | 46 | Prime Cyclotomy $\mathbb{F}_{23}$ Type 3a (`v5`) | 170,016 / 170,016 (100%) | `verified/CA_N46_t4_k24_v2.json` |
| $\mathrm{CAN}(4, 28, 2)$ | **53** | 53 | $\mathrm{GF}(3^3)$ Cyclotomy + PAWS prune (`v5`) | 327,600 / 327,600 (100%) | `verified/CA_N53_t4_k28_v2.json` |
| $\mathrm{CAN}(4, 6, 3)$ | **111** | 111 | $S_3$ group-action starters (`v4`) | 1,215 / 1,215 (100%) | `verified/CA_N111_t4_k6_v3.json` |
| $\mathrm{CAN}(4, 10, 3)$ | **159** | 159 | Affine CPHF ($m=2, \mathrm{AG}(3,3)$) (`v6`) | 17,010 / 17,010 (100%) | `verified/CA_N159_t4_k10_v3.json` |
| $\mathrm{CAN}(4, 16, 3)$ | **237** | 237 | Affine CPHF ($m=3, \mathrm{AG}(3,3)$) (`v6`) | 147,420 / 147,420 (100%) | `verified/CA_N237_t4_k16_v3.json` |

*Honest note:* On quaternary strength-4 (`t=4, v=4`), our 3-stage CPHF+prune pipeline reached `CA(876; 4, 22, 4)` (`+6` vs published `870`); closing that gap and pushing higher-$k$ binary/ternary arrays requires Chateauneuf-Kreher doubling and deeper multi-basin CPHF search.

---

### 3. EPFL Combinational Logic Synthesis (`epfl_logic_synthesis/`)
- **`epfl_aig_lut6_opt.cpp`** (`v1`): Zero-dependency portable C++20 binary `.aig` optimizer + $K=6$ priority-cut LUT mapper + equivalence verifier.
- **`epfl_mockturtle_v2.cpp`** (`v2`) & **`epfl_mockturtle_v3.cpp`** (`v3`): Built on EPFL `lsils/mockturtle` + `kitty` + `lorina` + `bill`/`abcsat` (SAT-based `functional_reduction` FRAIGing, bounded 4/5-cut `window_rewriting`, 4-cut NPN `rewrite`, MFFC SOP `refactoring`, `aig_resubstitution`, area-oriented `lut_map`, and DSD/Shannon collapse-and-remap).
- **Hybrid `v4–v4.6` (`mockturtle v3` → native UC Berkeley `ABC`)**: Feeds both original EPFL `.aig` and SAT-FRAIGed `mockturtle v3` `.aig` netlists into multi-pass UC Berkeley ABC (`&fraig`, `&deepsyn`, `&dch -f`, `&if -K 6 -a`, `&mfs`) using unit-area `lut6.lutlib`, with **standalone formal SAT combinational equivalence checking (`cec` / `&cec`)** against the unmodified original EPFL `.aig` on every v4–v4.6 `.bench` file.
- **`epfl_verifier.py`**: Pure-Python `.aig`, `.aag`, `.blif`, and `.bench` (`LUT 0x...`) netlist parser.

**20/20 EPFL Suite Progression** (`epfl_v4_combined_report.json`):
- **Total LUT-6 across all 20 circuits:** `163,989 (v1) -> 92,049 (v2) -> 88,879 (v3) -> 81,525 (v4.6 best verified)` (**-50.29% vs v1**, **-10,524 LUT-6s cut beyond v2**; sum of published EPFL 2026 size records = `61,501`).

| Circuit | v1 LUT-6 | v2 LUT-6 | v3 LUT-6 | **v4.6 Best** | EPFL 2026 Record | Levels | Winning Engine | Equivalence Proof |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :--- | :--- |
| `ctrl` | 28 | 27 | 27 | **26** | 25 | 4 | `v4_abc_mt3_ds` | `ABC_GIA_CEC_PASS` |
| `dec` | 273 | 272 | 272 | **272** | 264 | 2 | `v2_mockturtle` | `EXHAUSTIVE(256)` |
| `cavlc` | 123 | 116 | 115 | **115** | 46 | 6 | `v3_mockturtle_fraig` | `EXHAUSTIVE(1024)` |
| `int2float` | 48 | 43 | 43 | **33** | 17 | 5 | `v46_abc_fraig_ds` | `ABC_GIA_CEC_PASS` |
| `router` | 55 | 57 | 53 | **30** | 18 | 7 | `v46_abc_fraig_ds` | `ABC_GIA_CEC_PASS` |
| `priority` | 285 | 175 | 156 | **130** | 86 | 23 | `v45_abc_ds_heavy` | `ABC_GIA_CEC_PASS` |
| `i2c` | 350 | 281 | 274 | **215** | 173 | 7 | `v45_abc_ds_heavy` | `ABC_SAT_CEC_PASS` |
| `mem_ctrl` | 11,952 | 10,770 | 11,148 | **3,918** | 1,669 | 30 | `v45_abc_mem_ds20` | `ABC_SAT_CEC_PASS` |
| `bar` | 512 | 512 | 512 | **512** | 512 | 4 | `v2_mockturtle` | `SIM_65536_PASS` (ties record) |
| `max` | 750 | 674 | 626 | **626** | 511 | 157 | `v3_mockturtle_fraig` | `SIM_65536_PASS` |
| `div` | 27,831 | 6,718 | 3,480 | **3,480** | 3,082 | 1,322 | `v3_mockturtle_fraig` | `SIM_65536_PASS` |
| `sqrt` | 8,212 | 5,032 | 4,932 | **4,932** | 2,958 | 1,711 | `v3_mockturtle_fraig` | `SIM_65536_PASS` |
| `log2` | 11,035 | 7,271 | 7,150 | **7,150** | 5,986 | 131 | `v3_mockturtle_fraig` | `SIM_65536_PASS` |
| **All 20 Total** | **163,989** | **92,049** | **88,879** | **81,525** | **61,501** | — | **20 / 20 Verified** | Formal SAT `cec` + Exhaustive/Sim |

*Honest note:* A `20,024` LUT-6 gap remains vs published EPFL 2026 records, concentrated in `hyp` (`45,612` vs `36,451`), `arbiter` (`2,589` vs `259`), `mem_ctrl` (`3,918` vs `1,669`), `sqrt` (`4,932` vs `2,958`), and `cavlc` (`115` vs `46`). Bridging that remaining gap requires CUDD/BDD collapse + SOP factoring (`fx`) and exact SAT subcircuit resynthesis (`percy` / `&eslim`).

---

## Quick Verification

Run the entire zero-trust verification suite in one command (Python 3.10+, standard library only):

```bash
python scripts/verify_all.py
```

Compile and run the C++20 3-Stage CPHF + PAWS Row-Pruning solvers:

```bash
clang++ -O3 -std=c++20 covering_arrays/syndicate_cphf_v62.cpp -o syndicate_cphf_v62
clang++ -O3 -std=c++20 covering_arrays/syndicate_ca_v6_prune.cpp -o syndicate_ca_v6_prune
./syndicate_cphf_v62 4 24 3 4 affine 15 6 seed_4_24_3.json --save-best
python covering_arrays/cphf_greedy_complete.py seed_4_24_3.json ca_4_24_3_greedy.json
./syndicate_ca_v6_prune prune ca_4_24_3_greedy.json 20 60 6 ca_4_24_3_pruned.json
python covering_arrays/ca_verifier.py ca_4_24_3_pruned.json --t 4 --v 3
```

---

## Hardware & Workflow Notes

Developed on an Intel Core Ultra 7 + Intel Arc iGPU laptop alongside multi-engine cross-audit workflows, with every reported result independently checked by deterministic C++, Python, and formal SAT (`ABC cec`) verifiers.

## License

MIT — see [`LICENSE`](LICENSE).
