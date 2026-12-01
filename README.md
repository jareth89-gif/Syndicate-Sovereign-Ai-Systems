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
- **`ca_verifier.py`**: Exhaustive $t$-way tuple coverage checker ($t \in \{2, \dots, 6\}$) rejecting ragged matrices, invalid symbols, or any missing $t$-tuple.
- Full live ledger & peer-review audit trail: see [`WORLD_RECORDS_LEDGER.md`](WORLD_RECORDS_LEDGER.md).

#### Verified Upper-Bound Improvements vs Live 2026 `coveringarraytools.org` Table (5 World-Record Beats)
Checked against live [`coveringarraytools.org`](https://coveringarraytools.org/) (commit `4f44251`, Dec 2026) and independently double-verified on 100% of all $\binom{k}{t} \cdot v^t$ $t$-tuples by both `ca_verifier.py` and a separate stdlib set-based checker:

| Family | Verified $N$ | Live 2026 `coveringarraytools.org` Bound | Delta | Method | Verified $t$-Tuples | Artifact |
| :--- | :---: | :---: | :---: | :--- | :---: | :--- |
| $\mathrm{CAN}(4, 24, 3)$ | **329** | 337 (cited) | **-8** | 3-stage affine CPHF ($m=4$) + greedy + PAWS 2-cell prune | **860,706 / 860,706** (100%) | `verified/CA_N329_t4_k24_v3.json` |
| $\mathrm{CAN}(4, 25, 3)$ | **336** | 337 (cited) | **-1** | 3-stage affine CPHF ($m=4$) + greedy + multi-row-drop prune | **1,024,650 / 1,024,650** (100%) | `verified/CA_N336_t4_k25_v3.json` |
| $\mathrm{CAN}(5, 14, 3)$ | **771** | 803 | **-32** | 3-stage affine $t=5$ CPHF ($m=3$) + C++20 greedy + $t=5$ PAWS prune | **486,486 / 486,486** (100%) | `verified/CA_N771_t5_k14_v3.json` |
| $\mathrm{CAN}(5, 16, 3)$ | **916** | 917 | **-1** | 3-stage affine $t=5$ CPHF ($m=4$) + C++20 greedy + $t=5$ PAWS prune | **1,061,424 / 1,061,424** (100%) | `verified/CA_N916_t5_k16_v3.json` |
| $\mathrm{CAN}(5, 18, 3)$ | **1,028** | 1,034 | **-6** | 3-stage affine $t=5$ CPHF ($m=4$) + C++20 greedy + $t=5$ PAWS prune | **2,082,024 / 2,082,024** (100%) | `verified/CA_N1028_t5_k18_v3.json` |

#### Verified Exact Matches to Published Colbourn / `coveringarraytools.org` Bounds (19 Exact Ties)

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
| $\mathrm{CAN}(3, 10, 8)$ | **512** | 512 | Exact $\mathrm{GF}(8)$ Bush OA (`v6.8`) | 61,440 / 61,440 (100%) | `verified/CA_N512_t3_k10_v8.json` |
| $\mathrm{CAN}(3, 10, 9)$ | **729** | 729 | Exact $\mathrm{GF}(9)$ Bush OA (`v6.8`) | 87,480 / 87,480 (100%) | `verified/CA_N729_t3_k10_v9.json` |
| $\mathrm{CAN}(4, 12, 2)$ | **24** | 24 | Warm-start row compression (`v3`) | 7,920 / 7,920 (100%) | `verified/CA_N24_t4_k12_v2.json` |
| $\mathrm{CAN}(4, 20, 2)$ | **39** | 39 | Cyclotomy + PAWS Tabu prune (`v5`) | 77,520 / 77,520 (100%) | `verified/CA_N39_t4_k20_v2.json` |
| $\mathrm{CAN}(4, 24, 2)$ | **46** | 46 | Prime Cyclotomy $\mathbb{F}_{23}$ Type 3a (`v5`) | 170,016 / 170,016 (100%) | `verified/CA_N46_t4_k24_v2.json` |
| $\mathrm{CAN}(4, 28, 2)$ | **53** | 53 | $\mathrm{GF}(3^3)$ Cyclotomy + PAWS prune (`v5`) | 327,600 / 327,600 (100%) | `verified/CA_N53_t4_k28_v2.json` |
| $\mathrm{CAN}(4, 6, 3)$ | **111** | 111 | $S_3$ group-action starters (`v4`) | 1,215 / 1,215 (100%) | `verified/CA_N111_t4_k6_v3.json` |
| $\mathrm{CAN}(4, 10, 3)$ | **159** | 159 | Affine CPHF ($m=2, \mathrm{AG}(3,3)$) (`v6`) | 17,010 / 17,010 (100%) | `verified/CA_N159_t4_k10_v3.json` |
| $\mathrm{CAN}(4, 16, 3)$ | **237** | 237 | Affine CPHF ($m=3, \mathrm{AG}(3,3)$) (`v6`) | 147,420 / 147,420 (100%) | `verified/CA_N237_t4_k16_v3.json` |
| $\mathrm{CAN}(4, 18, 3)$ | **271** | 271 | Affine CPHF + PAWS prune (`v6.7`) | 247,860 / 247,860 (100%) | `verified/CA_N271_t4_k18_v3.json` |
| $\mathrm{CAN}(4, 13..16, 4)$ | **508** | 508 | Affine CPHF ($m=2, \mathrm{AG}(3,4)$) (`v6.6`) | up to 465,920 (100%) | `verified/CA_N508_t4_k13..16_v4.json` |
| $\mathrm{CAN}(5, 12, 3)$ | **483** | 483 | Affine $t=5$ CPHF ($m=2, \mathrm{AG}(4,3)$) (`v7.0`) | 192,456 / 192,456 (100%) | `verified/CA_N483_t5_k12_v3.json` |
| $\mathrm{CAN}(5, 17, 3)$ | **963** | 963 | Affine $t=5$ CPHF ($m=4, \mathrm{AG}(4,3)$) (`v7.0`) | 1,503,684 / 1,503,684 (100%) | `verified/CA_N963_t5_k17_v3.json` |

*Honest note:* On quaternary strength-4 (`t=4, v=4`), our 3-stage CPHF+prune pipeline reached `CA(876; 4, 22, 4)` (`+6` vs published `870`), and strength-5 `GF(4)` sweeps are actively running.

---

### 3. EPFL Combinational Logic Synthesis (`epfl_logic_synthesis/`)
- **`epfl_aig_lut6_opt.cpp`** (`v1`): Zero-dependency portable C++20 binary `.aig` optimizer + $K=6$ priority-cut LUT mapper + equivalence verifier.
- **`epfl_mockturtle_v2.cpp`** (`v2`) & **`epfl_mockturtle_v3.cpp`** (`v3`): Built on EPFL `lsils/mockturtle` + `kitty` + `lorina` + `bill`/`abcsat` (SAT-based `functional_reduction` FRAIGing, bounded 4/5-cut `window_rewriting`, 4-cut NPN `rewrite`, MFFC SOP `refactoring`, `aig_resubstitution`, area-oriented `lut_map`, and DSD/Shannon collapse-and-remap).
- **Hybrid `v4–v5.4` (`mockturtle` → native UC Berkeley `ABC` + CUDD + `&satlut` + `lutpack -L 100` + `mfs2 -L 100 -e -d` + `&eslim2` + `fx`/`fxch`)**: Multi-pass synthesis with standalone formal SAT combinational equivalence (`cec -n` / `&cec`) on 15/20 circuits, exhaustive check on `dec`, and independent 65,536-vector bit-parallel verification on `adder`, `bar`, `square`, and massive 214k-node `hyp`.
- **`epfl_verifier.py`**: Pure-Python `.aig`, `.aag`, `.blif`, and `.bench` (`LUT 0x...`) netlist parser.

**20/20 EPFL Suite Progression** (`epfl_v5_combined_report.json`):
- **Total LUT-6 across all 20 circuits:** `163,989 (v1) -> 92,049 (v2) -> 88,879 (v3) -> 81,525 (v4.6) -> 69,195 (v5.4 best verified)` (**-57.81% vs v1**, **-22,854 LUT-6s below v2**, **-12,330 below v4.6**; sum of published EPFL 2026 size records = `61,501`).

| Circuit | v1 LUT-6 | v2 LUT-6 | v4.6 LUT-6 | **v5.4 Best** | EPFL 2026 Record | Levels | Winning Engine | Equivalence Check |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :--- | :--- |
| `ctrl` | 28 | 27 | 26 | **26** | 25 | 4 | `v4_abc_mt3_ds` | `ABC_GIA_CEC_PASS` |
| `dec` | 273 | 272 | 272 | **272** | 264 | 2 | `v2_mockturtle` | `EXHAUSTIVE(256)` |
| `cavlc` | 123 | 116 | 115 | **102** | 46 | 6 | `v52_turbo_dir_mfs` | `ABC_SAT_CEC_PASS` |
| `int2float` | 48 | 43 | 33 | **28** | 17 | 5 | `v52_turbo_dir_mfs` | `ABC_SAT_CEC_PASS` |
| `router` | 55 | 57 | 30 | **25** | 18 | 7 | `v53_shatter_es_sl3` | `ABC_SAT_CEC_PASS` |
| `priority` | 285 | 175 | 130 | **113** | 86 | 20 | `v52_turbo_satlut` | `ABC_SAT_CEC_PASS` |
| `i2c` | 350 | 281 | 215 | **201** | 173 | 8 | `v53_shatter_ds_sl1` | `ABC_SAT_CEC_PASS` |
| `arbiter` | 3,136 | 2,589 | 2,589 | **1,113** | 259 | 15 | `v54_hyp_fx_p5` | `ABC_GIA_CEC_PASS` |
| `voter` | 2,718 | 1,452 | 1,393 | **1,385** | 1,145 | 18 | `v52_turbo_dir_mfs` | `ABC_SAT_CEC_PASS` |
| `mem_ctrl` | 11,952 | 10,770 | 3,918 | **2,424** | 1,669 | 23 | `v54_hyp_fx_p5` | `ABC_GIA_CEC_PASS` |
| `adder` | 369 | 192 | 192 | **192** | 129 | 64 | `v2_mockturtle` | `SIM_65536_VECTORS_PASS` |
| `bar` | 512 | 512 | 512 | **512** | 512 | 4 | `v2_mockturtle` | `SIM_65536_VECTORS_PASS` (ties record) |
| `max` | 750 | 674 | 626 | **615** | 511 | 160 | `v52_turbo_dir_mfs` | `ABC_SAT_CEC_PASS` |
| `sin` | 1,879 | 1,461 | 1,323 | **1,233** | 994 | 61 | `v54_hyp_or_ndc` | `ABC_GIA_CEC_PASS` |
| `square` | 4,768 | 3,477 | 3,435 | **3,435** | 2,894 | 118 | `v3_mockturtle_fraig` | `SIM_65536_VECTORS_PASS` |
| `sqrt` | 8,212 | 5,032 | 4,932 | **3,139** | 2,958 | 1,090 | `v53_shatter_or_sl` | `ABC_SAT_CEC_PASS` |
| `multiplier` | 7,174 | 5,542 | 5,542 | **4,899** | 4,282 | 97 | `v54_hyp_st_sl2` | `ABC_GIA_CEC_PASS` |
| `log2` | 11,035 | 7,271 | 7,150 | **6,323** | 5,986 | 130 | `v53_shatter_or_sl` | `ABC_SAT_CEC_PASS` |
| `div` | 27,831 | 6,718 | 3,480 | **3,189** | 3,082 | 1,149 | `v54_hyp_st_sl2` | `ABC_SAT_CEC_PASS` |
| `hyp` | 82,491 | 45,612 | 45,612 | **39,969** | 36,451 | 4,510 | `v54_hyp_hyp_dc2` | `SIM_65536_VECTORS_PASS` |
| **All 20 Total** | **163,989** | **92,049** | **81,525** | **69,195** | **61,501** | — | **20 / 20 Verified** | 15 Formal SAT + 1 Exh + 4 Sim-65k |

*Honest note:* A `7,694` LUT-6 gap remains vs published EPFL 2026 size records, with `div` (`+107`), `sqrt` (`+181`), `log2` (`+337`), and `ctrl` (`+1`) now within striking distance. Note explicitly that `hyp` (`39,969`), `square`, `adder`, and `bar` are verified by 65,536-vector bit-parallel simulation rather than formal SAT equivalence. Closing the remaining arithmetic gap requires MIG/XAG algebraic rewriting (majority/XOR graphs) chained into `&satlut`/`mfs2`.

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
