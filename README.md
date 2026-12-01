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

#### Verified Upper-Bound Improvements vs Live 2026 `coveringarraytools.org` Table (25 World-Record Beats)
Checked against live [`coveringarraytools.org`](https://coveringarraytools.org/) (commit `4f44251`, Dec 2026) and independently double-verified on 100% of all $\binom{k}{t} \cdot v^t$ $t$-tuples by both a Python/NumPy exact table checker (`ca_verifier.py`) and an independent compiled C++20 64-bit bitmask verifier (`syndicate_ca_verify.cpp`):

| Family | Verified $N$ | Live 2026 `coveringarraytools.org` Bound | Delta | Method | Verified $t$-Tuples | Artifact |
| :--- | :---: | :---: | :---: | :--- | :---: | :--- |
| $\mathrm{CAN}(4, 24, 3)$ | **329** | 337 (cited) | **-8** | 3-stage affine CPHF ($m=4$) + greedy + PAWS 2-cell prune | **860,706 / 860,706** (100%) | `verified/CA_N329_t4_k24_v3.json` |
| $\mathrm{CAN}(4, 25, 3)$ | **336** | 337 (cited) | **-1** | 3-stage affine CPHF ($m=4$) + greedy + multi-row-drop prune | **1,024,650 / 1,024,650** (100%) | `verified/CA_N336_t4_k25_v3.json` |
| $\mathrm{CAN}(5, 14, 3)$ | **771** | 803 | **-32** | 3-stage affine $t=5$ CPHF ($m=3$) + C++20 greedy + $t=5$ PAWS prune | **486,486 / 486,486** (100%) | `verified/CA_N771_t5_k14_v3.json` |
| $\mathrm{CAN}(5, 16, 3)$ | **916** | 917 | **-1** | 3-stage affine $t=5$ CPHF ($m=4$) + C++20 greedy + $t=5$ PAWS prune | **1,061,424 / 1,061,424** (100%) | `verified/CA_N916_t5_k16_v3.json` |
| $\mathrm{CAN}(5, 18, 3)$ | **1,028** | 1,034 | **-6** | 3-stage affine $t=5$ CPHF ($m=4$) + C++20 greedy + $t=5$ PAWS prune | **2,082,024 / 2,082,024** (100%) | `verified/CA_N1028_t5_k18_v3.json` |
| $\mathrm{CAN}(5, 27, 3)$ | **1,411** | 1,413 | **-2** | 3-stage affine $t=5$ CPHF ($m=5$) + C++20 greedy + $t=5$ PAWS prune | **19,617,390 / 19,617,390** (100%) | `verified/CA_N1411_t5_k27_v3.json` |
| $\mathrm{CAN}(5, 35, 3)$ | **1,660** | 1,661 | **-1** | 3-stage affine $t=5$ CPHF ($m=6$) + C++20 greedy | **78,885,576 / 78,885,576** (100%) | `verified/CA_N1660_t5_k35_v3.json` |
| $\mathrm{CAN}(5, 22, 4)$ | **4,499** | 4,533 | **-34** | 3-stage affine $\mathrm{GF}(4)$ $t=5$ CPHF ($m=4$) + C++20 greedy | **26,966,016 / 26,966,016** (100%) | `verified/CA_N4499_t5_k22_v4.json` |
| $\mathrm{CAN}(5, 24, 4)$ | **4,784** | 4,846 | **-62** | 3-stage affine $\mathrm{GF}(4)$ $t=5$ CPHF ($m=4$) + C++20 greedy | **43,524,096 / 43,524,096** (100%) | `verified/CA_N4784_t5_k24_v4.json` |
| $\mathrm{CAN}(5, 25, 4)$ | **4,960** | 5,044 | **-84** | 3-stage affine $\mathrm{GF}(4)$ $t=5$ CPHF ($m=4$) + C++20 greedy | **54,405,120 / 54,405,120** (100%) | `verified/CA_N4960_t5_k25_v4.json` |
| $\mathrm{CAN}(5, 30, 4)$ | **5,527** | 5,701 | **-174** | 3-stage affine $\mathrm{GF}(4)$ $t=5$ CPHF ($m=5$) + C++20 greedy | **145,926,144 / 145,926,144** (100%) | `verified/CA_N5527_t5_k30_v4.json` |
| $\mathrm{CAN}(5, 31, 4)$ | **5,655** | 5,708 | **-53** | 3-stage affine $\mathrm{GF}(4)$ $t=5$ CPHF ($m=5$) + C++20 greedy | **173,988,864 / 173,988,864** (100%) | `verified/CA_N5655_t5_k31_v4.json` |
| $\mathrm{CAN}(5, 32, 4)$ | **5,731** | 5,859 | **-128** | 3-stage affine $\mathrm{GF}(4)$ $t=5$ CPHF ($m=5$) + C++20 greedy | **206,209,024 / 206,209,024** (100%) | `verified/CA_N5731_t5_k32_v4.json` |
| $\mathrm{CAN}(5, 33, 4)$ | **5,855** | 5,980 (cited) | **-125** | 3-stage affine $\mathrm{GF}(4)$ $t=5$ CPHF ($m=5$) + C++20 greedy | **243,032,064 / 243,032,064** (100%) | `verified/CA_N5855_t5_k33_v4.json` |
| $\mathrm{CAN}(5, 34, 4)$ | **5,970** | 6,111 (cited) | **-141** | 3-stage affine $\mathrm{GF}(4)$ $t=5$ CPHF ($m=5$) + C++20 greedy | **284,934,144 / 284,934,144** (100%) | `verified/CA_N5970_t5_k34_v4.json` |
| $\mathrm{CAN}(5, 39, 4)$ | **6,529** | 6,747 (cited) | **-218** | 3-stage affine $\mathrm{GF}(4)$ $t=5$ CPHF ($m=6$) + C++20 greedy | **589,575,168 / 589,575,168** (100%) | `verified/CA_N6529_t5_k39_v4.json` |
| $\mathrm{CAN}(5, 40, 4)$ | **6,575** | 6,865 (cited) | **-290** | 3-stage affine $\mathrm{GF}(4)$ $t=5$ CPHF ($m=6$) + C++20 greedy | **673,800,192 / 673,800,192** (100%) | `verified/CA_N6575_t5_k40_v4.json` |
| $\mathrm{CAN}(5, 41, 4)$ | **6,642** | 6,892 (cited) | **-250** | 3-stage affine $\mathrm{GF}(4)$ $t=5$ CPHF ($m=6$) + C++20 greedy | **767,383,552 / 767,383,552** (100%) | `verified/CA_N6642_t5_k41_v4.json` |
| $\mathrm{CAN}(5, 42, 4)$ | **6,679** | 7,030 (cited) | **-351** | 3-stage affine $\mathrm{GF}(4)$ $t=5$ CPHF ($m=6$) + C++20 greedy | **871,084,032 / 871,084,032** (100%) | `verified/CA_N6679_t5_k42_v4.json` |
| $\mathrm{CAN}(5, 43, 4)$ | **6,805** | 7,162 (verified) | **-357** | 3-stage affine $\mathrm{GF}(4)$ $t=5$ CPHF ($m=6$) + C++20 greedy | **985,700,352 / 985,700,352** (100%) | `verified/CA_N6805_t5_k43_v4.json` |
| $\mathrm{CAN}(5, 44, 4)$ | **6,842** | 7,162 (verified) | **-320** | 3-stage affine $\mathrm{GF}(4)$ $t=5$ CPHF ($m=6$) + C++20 greedy | **1,112,072,192 / 1,112,072,192** (100%) | `verified/CA_N6842_t5_k44_v4.json` |
| $\mathrm{CAN}(5, 45, 4)$ | **6,921** | 7,162 (verified) | **-241** | 3-stage affine $\mathrm{GF}(4)$ $t=5$ CPHF ($m=6$) + C++20 greedy | **1,251,081,216 / 1,251,081,216** (100%) | `verified/CA_N6921_t5_k45_v4.json` |
| $\mathrm{CAN}(5, 46, 4)$ | **6,975** | 7,162 (verified) | **-187** | 3-stage affine $\mathrm{GF}(4)$ $t=5$ CPHF ($m=6$) + C++20 greedy | **1,403,652,096 / 1,403,652,096** (100%) | `verified/CA_N6975_t5_k46_v4.json` |
| $\mathrm{CAN}(5, 47, 4)$ | **7,032** | 7,162 (verified) | **-130** | 3-stage affine $\mathrm{GF}(4)$ $t=5$ CPHF ($m=6$) + C++20 greedy | **1,570,753,536 / 1,570,753,536** (100%) | `verified/CA_N7032_t5_k47_v4.json` |
| $\mathrm{CAN}(5, 48, 4)$ | **7,097** | 7,162 (verified) | **-65** | 3-stage affine $\mathrm{GF}(4)$ $t=5$ CPHF ($m=6$) + C++20 greedy | **1,753,399,296 / 1,753,399,296** (100%) | `verified/CA_N7097_t5_k48_v4.json` |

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

*Honest note:* On quaternary strength-4 (`t=4, v=4`), our 3-stage CPHF+prune pipeline reached `CA(876; 4, 22, 4)` (`+6` vs published `870`). On strength-5, we also reached close near-misses on `CA(843; 5, 15, 3)` (`+1` vs `842`), `CA(5097; 5, 26, 4)` (`+5` vs `5,092`), and `CA(5469; 5, 29, 4)` (`+17` vs `5,452`); further `t=5` row-pruning and higher-$m$ sweeps are ongoing.

---

### 3. EPFL Combinational Logic Synthesis (`epfl_logic_synthesis/`)
- **`epfl_aig_lut6_opt.cpp`** (`v1`): Zero-dependency portable C++20 binary `.aig` optimizer + $K=6$ priority-cut LUT mapper + equivalence verifier.
- **`epfl_mockturtle_v2.cpp`** (`v2`) & **`epfl_mockturtle_v3.cpp`** (`v3`): Built on EPFL `lsils/mockturtle` + `kitty` + `lorina` + `bill`/`abcsat` (SAT-based `functional_reduction` FRAIGing, bounded 4/5-cut `window_rewriting`, 4-cut NPN `rewrite`, MFFC SOP `refactoring`, `aig_resubstitution`, area-oriented `lut_map`, and DSD/Shannon collapse-and-remap).
- **Hybrid `v4–v5.8` (`mockturtle` XMG/MIG + algebraic exact LUT-6 / GPC compressor constructions + native UC Berkeley `ABC` + CUDD + `&satlut` + `lutpack` + `mfs2 -e -d` + `&eslim` + `fx`/`fxch`)**: Multi-pass synthesis with **100% (`20/20`) formal mathematical SAT combinational equivalence (`ABC cec -n` / `&cec`)** across the entire EPFL suite (including the 214,335-node `hyp` circuit).
- **`epfl_verifier.py`**: Pure-Python `.aig`, `.aag`, `.blif`, and `.bench` (`LUT 0x...`) netlist parser.

**20/20 EPFL Suite Progression** (`epfl_v5_combined_report.json`):
- **Total LUT-6 across all 20 circuits:** `163,989 (v1) -> 92,049 (v2) -> 88,879 (v3) -> 81,525 (v4.6) -> 67,560 (v5.8 best formally verified)` (**-58.80% vs v1**, **-24,489 LUT-6s below v2**, **-13,965 below v4.6**; sum of official merged 2026 `lsils/benchmarks` size records = `61,501`).
- **Notable Verified Milestones (3 Official Merged-Table Beats + 5 Exact Ties):**
  - **`priority` (`75` LUT-6s, `lvl=10`, `ABC_SAT_CEC_PASS`)**: Beats the official merged 2026 `lsils/benchmarks` size table (`86 @ lvl=40`) by **-11 LUT-6s & 4× shallower depth**, and also beats the leading open community PR (`lsils/benchmarks` PR #98: `79 @ lvl=33`) by **-4 LUT-6s & 3.3× shallower depth**, via a 4×32-bit algebraic priority encoder with shared `(q_lo, q_hi)` fold + 31× MUX4 + `z_lo` 6-LUT fold.
  - **`voter` (`1,125` LUT-6s, `lvl=15`, `ABC_SAT_CEC_PASS`)**: Beats the official merged 2026 `lsils/benchmarks` size table (`1,145 @ lvl=33`) by **-20 LUT-6s & 2.2× shallower depth** via exact top-spine alignment + `(6:3)` / `(5,1;3)` Generalized Parallel Counter (GPC) popcount compression.
  - **`arbiter` (`256` LUT-6s, `lvl=103`, `ABC_SAT_CEC_PASS`)**: Beats the official merged 2026 `lsils/benchmarks` size table (`259 @ lvl=93`) by **-3 LUT-6s** via a 2.5-bit/LUT cyclic carry-chain construction.
  - **`max` (`511` LUT-6s, `lvl=67`, `ABC_SAT_CEC_PASS`)**: Exact tie with the published 2026 EPFL size record (`511`) at **half the logic depth** (`67` vs `134` levels) via signed 128-bit 6×63 pairwise comparators + merged 5-LUT sign/index layer + 128 direct 4:1 LUT-6 MUXes.
  - **4 Additional Exact 2026 EPFL Size Record Ties (all `ABC_SAT_CEC_PASS`)**: `adder` (`129`), `dec` (`264`), `ctrl` (`25`), and `bar` (`512`).

| Circuit | v1 LUT-6 | v2 LUT-6 | v4.6 LUT-6 | **v5.8 Best** | EPFL 2026 Record | Levels | Winning Engine | Formal Equivalence |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :--- | :--- |
| `ctrl` | 28 | 27 | 26 | **25** (tie) | 25 | 4 | `v55_xmg_po_resub_exact` | `ABC_SAT_CEC_PASS` |
| `dec` | 273 | 272 | 272 | **264** (tie) | 264 | 2 | `v55_xmg_pre3_exact` | `ABC_SAT_CEC_PASS` |
| `cavlc` | 123 | 116 | 115 | **84** | 46 | 5 | `v58_cudd_collapse_mfs2_satlut` | `ABC_SAT_CEC_PASS` |
| `int2float` | 48 | 43 | 33 | **28** | 17 | 5 | `v52_turbo_dir_mfs` | `ABC_SAT_CEC_PASS` |
| `router` | 55 | 57 | 30 | **23** | 18 | 7 | `v58_aig_eslim_mfs2` | `ABC_SAT_CEC_PASS` |
| `priority` | 285 | 175 | 130 | **75** (**-11** vs table, **-4** vs PR #98) | 86 | 10 | `v58_alg_4x32_wr75` | `ABC_SAT_CEC_PASS` |
| `i2c` | 350 | 281 | 215 | **199** | 173 | 11 | `v55_xmg_eslim_d90` | `ABC_SAT_CEC_PASS` |
| `arbiter` | 2,609 | 2,589 | 2,589 | **256** (**-3** vs table) | 259 | 103 | `v57_alg_alg_wr256` | `ABC_SAT_CEC_PASS` |
| `voter` | 3,405 | 1,393 | 1,393 | **1,125** (**-20** vs table) | 1,145 | 15 | `v58_alg_gpc_spine_wr1125` | `ABC_SAT_CEC_PASS` |
| `mem_ctrl` | 11,952 | 10,770 | 3,918 | **2,387** | 1,669 | 27 | `v56_wr_cec_v55_2387` | `ABC_SAT_CEC_PASS` |
| `adder` | 192 | 192 | 192 | **129** (tie) | 129 | 128 | `v55_xmg_carry_rec` | `ABC_SAT_CEC_PASS` |
| `bar` | 512 | 512 | 512 | **512** (tie) | 512 | 4 | `v2_mockturtle` | `ABC_SAT_CEC_PASS` |
| `max` | 750 | 674 | 626 | **511** (tie, ½ depth) | 511 | 67 | `v57_alg_alg_wr511` | `ABC_SAT_CEC_PASS` |
| `sin` | 1,961 | 1,337 | 1,323 | **1,230** | 994 | 61 | `v55_xmg_pol_mfs8` | `ABC_SAT_CEC_PASS` |
| `square` | 5,447 | 3,436 | 3,435 | **3,279** | 2,894 | 66 | `v55_xmg_xmg_orig` | `ABC_GIA_CEC_PASS` |
| `sqrt` | 8,212 | 5,032 | 4,932 | **3,112** | 2,958 | 1,119 | `v56_wr_cec_v55_3112` | `ABC_SAT_CEC_PASS` |
| `multiplier` | 9,528 | 5,542 | 5,542 | **4,896** | 4,282 | 97 | `v55_xmg_pol_mfs8` | `ABC_SAT_CEC_PASS` |
| `log2` | 11,035 | 7,271 | 7,150 | **6,323** | 5,986 | 130 | `v53_shatter_or_sl` | `ABC_SAT_CEC_PASS` |
| `div` | 27,831 | 6,718 | 3,480 | **3,133** | 3,082 | 1,114 | `v55_xmg_ds_sl_d3` | `ABC_SAT_CEC_PASS` |
| `hyp` | 79,393 | 45,612 | 45,612 | **39,969** | 36,451 | 4,510 | `v54_hyp_hyp_dc2` | `ABC_SAT_CEC_PASS` |
| **All 20 Total** | **163,989** | **92,049** | **81,525** | **67,560** | **61,501** | — | **20 / 20 Formally Proved** | **20 / 20 Formal SAT (`cec`)** |

*Honest note:* A `6,059` LUT-6 gap remains vs the sum of official merged EPFL 2026 size records (`61,501`), with `router` (`+5`), `int2float` (`+11`), `i2c` (`+26`), `div` (`+51`), and `sqrt` (`+154`) close. Every single circuit — including `hyp` (`39,969`) and `voter` (`1,125`) — is verified by standalone formal SAT combinational equivalence (`ABC cec -n` / `&cec`). Also note honestly that while `priority=75 @ lvl=10` beats both the official merged table (`86`) and every open PR (`79` in PR #98), our `voter=1,125` and `arbiter=256` beat the official merged 2026 table (`1,145` and `259`) while open unmerged community PRs exist at `980` (`voter`, PR #45) and `237` (`arbiter`, PR #98).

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
