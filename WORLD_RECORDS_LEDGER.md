# Syndicate Sovereign AI Systems — Master World-Record & Peer-Review Ledger

> **Last Updated:** 2026-12-01 16:02:00  
> **Reference Baselines:** Live 2026 [`coveringarraytools.org`](https://coveringarraytools.org/) (commit `4f44251`) & Official [EPFL 2026 Combinational Benchmark Suite](https://github.com/lsils/benchmarks)  
> **Verification Standard:** Dual independent exact checkers for every Covering Array (`0` missing tuples); standalone UC Berkeley ABC SAT `cec` formal proofs for EPFL LUT-6 netlists.

## 1. Software Track — Confirmed Beats Over Live 2026 `coveringarraytools.org` Upper Bounds (25 Records)

| Covering Array | Our Verified `N` | Live 2026 Published `N` | Improvement | Verification | Submission File | SHA-256 (prefix) |
|---|---:|---:|---:|---|---|---|
| **`CA(N; t=4, k=24, v=3)`** | **`329`** | `337` | **`-8` rows** | DOUBLE_VERIFIED (860,706/860,706 4-tuples, 0 missing) | `CA_329_4_24_3.txt` | `22953e2e7cc8c306` |
| **`CA(N; t=4, k=25, v=3)`** | **`336`** | `337` | **`-1` rows** | DOUBLE_VERIFIED (1,024,650/1,024,650 4-tuples, 0 missing) | `CA_336_4_25_3.txt` | `70fb616a473bfc19` |
| **`CA(N; t=5, k=14, v=3)`** | **`771`** | `803` | **`-32` rows** | DOUBLE_VERIFIED (486,486/486,486 5-tuples, 0 missing) | `CA_771_5_14_3.txt` | `dd07927fe0682810` |
| **`CA(N; t=5, k=16, v=3)`** | **`916`** | `917` | **`-1` rows** | DOUBLE_VERIFIED (1,061,424/1,061,424 5-tuples, 0 missing) | `CA_916_5_16_3.txt` | `8e882345ffa72a58` |
| **`CA(N; t=5, k=18, v=3)`** | **`1028`** | `1034` | **`-6` rows** | DOUBLE_VERIFIED (2,082,024/2,082,024 5-tuples, 0 missing) | `CA_1028_5_18_3.txt` | `b670a506e645d7b4` |
| **`CA(N; t=5, k=22, v=4)`** | **`4499`** | `4533` | **`-34` rows** | DOUBLE_VERIFIED (26,966,016/26,966,016 5-tuples, 0 missing) | `CA_4499_5_22_4.txt` | `3b4938886aee676f` |
| **`CA(N; t=5, k=24, v=4)`** | **`4784`** | `4846` | **`-62` rows** | DOUBLE_VERIFIED (43,524,096/43,524,096 5-tuples, 0 missing) | `CA_4784_5_24_4.txt` | `8a7a148298c4c66e` |
| **`CA(N; t=5, k=25, v=4)`** | **`4960`** | `5044` | **`-84` rows** | DOUBLE_VERIFIED (54,405,120/54,405,120 5-tuples, 0 missing) | `CA_4960_5_25_4.txt` | `40687b2cb977a1e9` |
| **`CA(N; t=5, k=27, v=3)`** | **`1411`** | `1413` | **`-2` rows** | DOUBLE_VERIFIED (19,617,390/19,617,390 5-tuples, 0 missing) | `CA_1411_5_27_3.txt` | `5d394a4578980699` |
| **`CA(N; t=5, k=30, v=4)`** | **`5527`** | `5701` | **`-174` rows** | DOUBLE_VERIFIED (145,926,144/145,926,144 5-tuples, 0 missing) | `CA_5527_5_30_4.txt` | `8a970f79c8b208d1` |
| **`CA(N; t=5, k=31, v=4)`** | **`5655`** | `5708` | **`-53` rows** | DOUBLE_VERIFIED (173,988,864/173,988,864 5-tuples, 0 missing) | `CA_5655_5_31_4.txt` | `182cabf0af1e4363` |
| **`CA(N; t=5, k=32, v=4)`** | **`5731`** | `5859` | **`-128` rows** | DOUBLE_VERIFIED (206,209,024/206,209,024 5-tuples, 0 missing) | `CA_5731_5_32_4.txt` | `a8a4ba201d22d477` |
| **`CA(N; t=5, k=33, v=4)`** | **`5855`** | `5980` | **`-125` rows** | DOUBLE_VERIFIED (243,032,064/243,032,064 5-tuples, 0 missing) | `CA_5855_5_33_4.txt` | `a487a35fe2ba50c2` |
| **`CA(N; t=5, k=34, v=4)`** | **`5970`** | `6111` | **`-141` rows** | DOUBLE_VERIFIED (284,934,144/284,934,144 5-tuples, 0 missing) | `CA_5970_5_34_4.txt` | `56b144c188437cbc` |
| **`CA(N; t=5, k=35, v=3)`** | **`1660`** | `1661` | **`-1` rows** | DOUBLE_VERIFIED (78,885,576/78,885,576 5-tuples, 0 missing) | `CA_1660_5_35_3.txt` | `6df3df9dfd40492a` |
| **`CA(N; t=5, k=39, v=4)`** | **`6529`** | `6747` | **`-218` rows** | DOUBLE_VERIFIED (589,575,168/589,575,168 5-tuples, 0 missing) | `CA_6529_5_39_4.txt` | `f02fdcbd1159676b` |
| **`CA(N; t=5, k=40, v=4)`** | **`6575`** | `6865` | **`-290` rows** | DOUBLE_VERIFIED (673,800,192/673,800,192 5-tuples, 0 missing) | `CA_6575_5_40_4.txt` | `b643edf5319ac5f1` |
| **`CA(N; t=5, k=41, v=4)`** | **`6642`** | `6892` | **`-250` rows** | DOUBLE_VERIFIED (767,383,552/767,383,552 5-tuples, 0 missing) | `CA_6642_5_41_4.txt` | `32763ed1ab439202` |
| **`CA(N; t=5, k=42, v=4)`** | **`6679`** | `7030` | **`-351` rows** | DOUBLE_VERIFIED (871,084,032/871,084,032 5-tuples, 0 missing) | `CA_6679_5_42_4.txt` | `eb38a9d7211f98a2` |
| **`CA(N; t=5, k=43, v=4)`** | **`6805`** | `7162` | **`-357` rows** | DOUBLE_VERIFIED (985,700,352/985,700,352 5-tuples, 0 missing) | `CA_6805_5_43_4.txt` | `568362f96ca9515d` |
| **`CA(N; t=5, k=44, v=4)`** | **`6842`** | `7162` | **`-320` rows** | DOUBLE_VERIFIED (1,112,072,192/1,112,072,192 5-tuples, 0 missing) | `CA_6842_5_44_4.txt` | `eda3b2c1aee32568` |
| **`CA(N; t=5, k=45, v=4)`** | **`6921`** | `7162` | **`-241` rows** | DOUBLE_VERIFIED (1,251,081,216/1,251,081,216 5-tuples, 0 missing) | `CA_6921_5_45_4.txt` | `fcbcf8fa2081ed62` |
| **`CA(N; t=5, k=46, v=4)`** | **`6975`** | `7162` | **`-187` rows** | DOUBLE_VERIFIED (1,403,652,096/1,403,652,096 5-tuples, 0 missing) | `CA_6975_5_46_4.txt` | `a5d2a70249afd145` |
| **`CA(N; t=5, k=47, v=4)`** | **`7032`** | `7162` | **`-130` rows** | DOUBLE_VERIFIED (1,570,753,536/1,570,753,536 5-tuples, 0 missing) | `CA_7032_5_47_4.txt` | `8392925005fd0315` |
| **`CA(N; t=5, k=48, v=4)`** | **`7097`** | `7162` | **`-65` rows** | DOUBLE_VERIFIED (1,753,399,296/1,753,399,296 5-tuples, 0 missing) | `CA_7097_5_48_4.txt` | `358eafafb0745dc1` |

## 2. Software Track — Confirmed Exact Ties to Live 2026 Published Optima (19 Arrays)

| Covering Array | Verified `N` | Live 2026 `N` | Verification | File |
|---|---:|---:|---|---|
| `CA(N; t=3, k=10, v=8)` | `512` | `512` | DOUBLE_VERIFIED (61,440/61,440 3-tuples, 0 missing) | `CA_512_3_10_8.txt` |
| `CA(N; t=3, k=10, v=9)` | `729` | `729` | DOUBLE_VERIFIED (87,480/87,480 3-tuples, 0 missing) | `CA_729_3_10_9.txt` |
| `CA(N; t=3, k=11, v=2)` | `12` | `12` | DOUBLE_VERIFIED (1,320/1,320 3-tuples, 0 missing) | `CA_12_3_11_2.txt` |
| `CA(N; t=3, k=20, v=3)` | `59` | `59` | DOUBLE_VERIFIED (30,780/30,780 3-tuples, 0 missing) | `CA_59_3_20_3.txt` |
| `CA(N; t=3, k=21, v=4)` | `127` | `127` | DOUBLE_VERIFIED (85,120/85,120 3-tuples, 0 missing) | `CA_127_3_21_4.txt` |
| `CA(N; t=3, k=31, v=5)` | `249` | `249` | DOUBLE_VERIFIED (561,875/561,875 3-tuples, 0 missing) | `CA_249_3_31_5.txt` |
| `CA(N; t=3, k=38, v=4)` | `152` | `152` | DOUBLE_VERIFIED (539,904/539,904 3-tuples, 0 missing) | `CA_152_3_38_4.txt` |
| `CA(N; t=4, k=10, v=3)` | `159` | `159` | DOUBLE_VERIFIED (17,010/17,010 4-tuples, 0 missing) | `CA_159_4_10_3.txt` |
| `CA(N; t=4, k=13, v=4)` | `508` | `508` | DOUBLE_VERIFIED (183,040/183,040 4-tuples, 0 missing) | `CA_508_4_13_4.txt` |
| `CA(N; t=4, k=14, v=4)` | `508` | `508` | DOUBLE_VERIFIED (256,256/256,256 4-tuples, 0 missing) | `CA_508_4_14_4.txt` |
| `CA(N; t=4, k=15, v=4)` | `508` | `508` | DOUBLE_VERIFIED (349,440/349,440 4-tuples, 0 missing) | `CA_508_4_15_4.txt` |
| `CA(N; t=4, k=16, v=3)` | `237` | `237` | DOUBLE_VERIFIED (147,420/147,420 4-tuples, 0 missing) | `CA_237_4_16_3.txt` |
| `CA(N; t=4, k=16, v=4)` | `508` | `508` | DOUBLE_VERIFIED (465,920/465,920 4-tuples, 0 missing) | `CA_508_4_16_4.txt` |
| `CA(N; t=4, k=18, v=3)` | `271` | `271` | DOUBLE_VERIFIED (247,860/247,860 4-tuples, 0 missing) | `CA_271_4_18_3.txt` |
| `CA(N; t=4, k=20, v=2)` | `39` | `39` | DOUBLE_VERIFIED (77,520/77,520 4-tuples, 0 missing) | `CA_39_4_20_2.txt` |
| `CA(N; t=4, k=24, v=2)` | `46` | `46` | DOUBLE_VERIFIED (170,016/170,016 4-tuples, 0 missing) | `CA_46_4_24_2.txt` |
| `CA(N; t=4, k=28, v=2)` | `53` | `53` | DOUBLE_VERIFIED (327,600/327,600 4-tuples, 0 missing) | `CA_53_4_28_2.txt` |
| `CA(N; t=5, k=12, v=3)` | `483` | `483` | DOUBLE_VERIFIED (192,456/192,456 5-tuples, 0 missing) | `CA_483_5_12_3.txt` |
| `CA(N; t=5, k=17, v=3)` | `963` | `963` | DOUBLE_VERIFIED (1,503,684/1,503,684 5-tuples, 0 missing) | `CA_963_5_17_3.txt` |

## 3. Hardware Track — EPFL 2026 Combinational Logic Synthesis (20/20 Circuits)

- **Verified 20-Circuit LUT-6 Progression:** `163,989` (v1) → `92,049` (v2) → `88,879` (v3) → `81,525` (v4.6) → **`67,560` (v5.7 — 20/20 Formally SAT-Proved!)** (**`-58.8%`** vs v1; official 2026 EPFL record sum = `61,501`).

| Circuit | Category | v4.6 LUT-6 | Current Best LUT-6 | 2026 EPFL Record | Gap | Depth | Verification |
|---|---|---:|---:|---:|---:|---:|---|
| `ctrl` | random_control | 26 | **25** | 25 | +0 | 4 | `ABC_SAT_CEC_PASS` |
| `dec` | random_control | 272 | **264** | 264 | +0 | 2 | `ABC_SAT_CEC_PASS` |
| `cavlc` | random_control | 115 | **84** | 46 | +38 | 5 | `ABC_SAT_CEC_PASS` |
| `int2float` | random_control | 33 | **28** | 17 | +11 | 5 | `ABC_SAT_CEC_PASS` |
| `router` | random_control | 30 | **23** | 18 | +5 | 7 | `ABC_SAT_CEC_PASS` |
| `priority` | random_control | 130 | **75** | 86 | -11 | 10 | `ABC_SAT_CEC_PASS` |
| `i2c` | random_control | 215 | **199** | 173 | +26 | 11 | `ABC_SAT_CEC_PASS` |
| `arbiter` | random_control | 2,589 | **256** | 259 | -3 | 103 | `ABC_SAT_CEC_PASS` |
| `voter` | random_control | 1,393 | **1,125** | 1,145 | -20 | 15 | `ABC_SAT_CEC_PASS` |
| `mem_ctrl` | random_control | 3,918 | **2,387** | 1,669 | +718 | 27 | `ABC_SAT_CEC_PASS` |
| `adder` | arithmetic | 192 | **129** | 129 | +0 | 128 | `ABC_SAT_CEC_PASS` |
| `bar` | arithmetic | 512 | **512** | 512 | +0 | 4 | `ABC_SAT_CEC_PASS` |
| `max` | arithmetic | 626 | **511** | 511 | +0 | 67 | `ABC_SAT_CEC_PASS` |
| `sin` | arithmetic | 1,323 | **1,230** | 994 | +236 | 61 | `ABC_SAT_CEC_PASS` |
| `square` | arithmetic | 3,435 | **3,279** | 2,894 | +385 | 66 | `ABC_GIA_CEC_PASS` |
| `sqrt` | arithmetic | 4,932 | **3,112** | 2,958 | +154 | 1119 | `ABC_SAT_CEC_PASS` |
| `multiplier` | arithmetic | 5,542 | **4,896** | 4,282 | +614 | 97 | `ABC_SAT_CEC_PASS` |
| `log2` | arithmetic | 7,150 | **6,323** | 5,986 | +337 | 130 | `ABC_SAT_CEC_PASS` |
| `div` | arithmetic | 3,480 | **3,133** | 3,082 | +51 | 1114 | `ABC_SAT_CEC_PASS` |
| `hyp` | arithmetic | 45,612 | **39,969** | 36,451 | +3518 | 4510 | `ABC_SAT_CEC_PASS` |

## 4. Peer-Review Submission Ready Package (`peer_review_submission/`)
- **`coveringarraytools_pr/claims.csv`:** Formatted to the exact 10-column schema of `chrispbsmolen/ca-tools` (`t,v,k,N,file,source_detail,construction,builds_on,credit,notes`) with verified `references.csv` IDs (`cphf-smc2006;twostage-sc2019;tabu-n2004`).
- **`coveringarraytools_pr/HOW.md` + `PR_DESCRIPTION_TEMPLATE.md` + `SHA256SUMS.txt` + `independent_verification.log`**.
- **`epfl_logic_synthesis/`:** All 20 scrubbed `.bench` netlists, `epfl_v5_combined_report.json`, and `SHA256SUMS.txt`.
