# Syndicate Open Benchmarks

**140 Independently Verified Cross-Track World-Record Beats** — Zero-Trust Verified Combinatorial Optimization, Finite-Field Coding & Formal Hardware Synthesis by **Anthony Flowers** (**Syndicate Sovereign AI Systems / S.S.A.**).

[![Sponsor Compute & Research via Stripe](https://img.shields.io/badge/Sponsor_Compute_%26_Research-Stripe_Payment_Link-635BFF?style=for-the-badge&logo=stripe&logoColor=white)](https://buy.stripe.com/4gM00ifrN4SUcxwddgfMA00) [![Stripe Profile](https://img.shields.io/badge/Stripe_Profile-%40syndicate__sovereign__ai__systems-0A2540?style=for-the-badge&logo=stripe&logoColor=white)](https://stripe.com/@syndicate_sovereign_ai_systems) [![Verification PDF Report](https://img.shields.io/badge/Zero--Trust_PDF-Verification_Report_WR140-047857?style=for-the-badge)](docs/SYNDICATE_VERIFICATION_REPORT_WR140.pdf) [![SHA256 Manifest](https://img.shields.io/badge/Checksums-docs%2FSHA256SUMS.txt-1E293B?style=for-the-badge)](docs/SHA256SUMS.txt)

> **Open Records, Private Methodology:** Every record, covering array, finite-field certificate, and synthesized LUT-6 netlist published here is **100% independently verifiable from scratch** with standalone deterministic & formal SAT verifiers (`scripts/verify_all.py`). Standalone verification report: [`docs/SYNDICATE_VERIFICATION_REPORT_WR140.pdf`](docs/SYNDICATE_VERIFICATION_REPORT_WR140.pdf) | Checksums: [`docs/SHA256SUMS.txt`](docs/SHA256SUMS.txt). Proprietary high-throughput search/pruning pipelines remain private.

---

## Compute Access, Hardware Grants, Research Sponsorship & Hiring

Every record in this repository was achieved on a single consumer laptop (**Intel Core Ultra 7 155H, 16 GB RAM**) supplemented by short prepaid single-GPU cloud runs (**NVIDIA RTX PRO 6000 Blackwell**).

- **Direct Funding & Compute Sponsorship (Stripe):** [**Contribute via Stripe Payment Link (`$5`–`$10,000`, custom amount)**](https://buy.stripe.com/4gM00ifrN4SUcxwddgfMA00) | Verified Stripe Profile: [`stripe.com/@syndicate_sovereign_ai_systems`](https://stripe.com/@syndicate_sovereign_ai_systems) *(Larger grants, equipment sponsorships, or engineering contracts above `$10,000` can be settled via direct Stripe Invoice / ACH.)*
- **100% Dedicated to Discoveries:** Any financial sponsorship, compute grant, or funding goes **solely toward compute infrastructure and open, independently verified mathematical, software-testing, and chip-synthesis discoveries**.
- **Hardware or Compute Access Welcome (No Cash Needed):** Direct GPU/CPU compute access, cloud credits (NVIDIA Blackwell/H100/H200, AMD MI300X, high-core EPYC/Xeon), or workstation hardware donations are just as valuable as monetary funding.
- **Engineering & Research Roles:** Open to formal verification, combinatorial optimization, EDA/logic synthesis, and high-performance systems engineering roles or sponsored research collaborations.
- **Direct Contact:** **Anthony Flowers** — [LinkedIn](https://www.linkedin.com/in/anthony-flowers-6b9bb1452) | GitHub: [@jareth89-gif](https://github.com/jareth89-gif)

---

## Verified Cross-Track Scoreboard

| Benchmark Arena | Verified World-Record Beats | Additional Exact Record Ties | Verification Standard |
| :--- | :---: | :---: | :--- |
| **Combinatorial Software Testing (`covering_arrays/`)** | **63 beats** vs live 2026 `coveringarraytools.org` | **20 exact ties** | 100% exhaustive $t$-tuple check (up to **6.63 billion** 5-tuples, `0` missing) |
| **Finite-Field Covering Codes (`covering_codes/`)** | **3 beats** ($K_8(8,5)$, $K_{11}(8,4)$, $K_{13}(8,4)$) | — | Exact $\mathrm{GF}(q)$ rank + full $q^r$ syndrome-ball BFS (`0` uncovered) |
| **EPFL 2026 Logic Synthesis (`epfl_logic_synthesis/`)** | **3 merged-table beats** (`priority=75`, `voter=1,125`, `arbiter=256`) | **5 exact ties** (`max` at $\frac12$ depth, `adder`, `dec`, `ctrl`, `bar`) | **20/20** standalone formal SAT combinational equivalence (`ABC cec -n`) |
| **La Jolla Covering Repository (`LJCR`)** | **71 beats** (verified in master ledger) | — | 100% exact $t$-subset coverage verification |
| **Total Strictly Verified** | **140 World-Record Beats** | **25 Exact Ties** | **Verification PDF (`docs/SYNDICATE_VERIFICATION_REPORT_WR140.pdf`) & Master Ledger (`WORLD_RECORDS_LEDGER.md`)** |

---

## 1. Finite-Field Covering Codes (`covering_codes/`)
Exact linear coset-union covering code certificates $K_q(n, R)$ over $\mathrm{GF}(q)$, independently verified from scratch via exact $\mathrm{GF}(q)$ rank checks, full syndrome-ball BFS, and 100% coverage of all $q^r$ syndromes (`covering_codes/verify_covcode_syndrome.py`):

| Target | Verified Upper Bound ($M$) | Published Baseline (Nov 2026 Ledger) | Delta | Syndrome Space ($q^r$) | Certificate |
| :--- | :---: | :---: | :---: | :---: | :--- |
| $K_8(8, 5)$ | **64** | 79 | **-15** | 262,144 (`0` uncovered) | `WR_COVCODE_SYN_q8_n8_R5_M64.json` |
| $K_{11}(8, 4)$ | **1,331** | 1,681 | **-350** | 161,051 (`0` uncovered) | `WR_COVCODE_SYN_q11_n8_R4_M1331.json` |
| $K_{13}(8, 4)$ | **2,197** | 3,249 | **-1,052** | 371,293 (`0` uncovered) | `WR_COVCODE_SYN_q13_n8_R4_M2197.json` |

---

## 2. Combinatorial Software Testing — Covering Arrays (`covering_arrays/`)
Checked against live [`coveringarraytools.org`](https://coveringarraytools.org/) (Dec 2026) and independently verified on 100% of all $\binom{k}{t} \cdot v^t$ $t$-tuples (`0` missing). Full audit log & SHA-256 hashes: [`WORLD_RECORDS_LEDGER.md`](WORLD_RECORDS_LEDGER.md).

### Verified World-Record Beats vs Live 2026 `coveringarraytools.org` (63 Records)

| Covering Array | Our Verified $N$ | Live 2026 Bound | Delta | Verification | SHA-256 (prefix) |
| :--- | :---: | :---: | :---: | :--- | :--- |
| **`CA(N; t=4, k=24, v=3)`** | **329** | 337 | **`-8` rows** | DOUBLE_VERIFIED (860,706/860,706 4-tuples, 0 missing) | `22953e2e7cc8c306` |
| **`CA(N; t=4, k=25, v=3)`** | **336** | 337 | **`-1` rows** | DOUBLE_VERIFIED (1,024,650/1,024,650 4-tuples, 0 missing) | `70fb616a473bfc19` |
| **`CA(N; t=5, k=14, v=3)`** | **771** | 803 | **`-32` rows** | DOUBLE_VERIFIED (486,486/486,486 5-tuples, 0 missing) | `dd07927fe0682810` |
| **`CA(N; t=5, k=16, v=3)`** | **916** | 917 | **`-1` rows** | DOUBLE_VERIFIED (1,061,424/1,061,424 5-tuples, 0 missing) | `8e882345ffa72a58` |
| **`CA(N; t=5, k=18, v=3)`** | **1028** | 1034 | **`-6` rows** | DOUBLE_VERIFIED (2,082,024/2,082,024 5-tuples, 0 missing) | `b670a506e645d7b4` |
| **`CA(N; t=5, k=22, v=4)`** | **4499** | 4533 | **`-34` rows** | DOUBLE_VERIFIED (26,966,016/26,966,016 5-tuples, 0 missing) | `3b4938886aee676f` |
| **`CA(N; t=5, k=24, v=4)`** | **4784** | 4846 | **`-62` rows** | DOUBLE_VERIFIED (43,524,096/43,524,096 5-tuples, 0 missing) | `8a7a148298c4c66e` |
| **`CA(N; t=5, k=25, v=4)`** | **4960** | 5044 | **`-84` rows** | DOUBLE_VERIFIED (54,405,120/54,405,120 5-tuples, 0 missing) | `40687b2cb977a1e9` |
| **`CA(N; t=5, k=27, v=3)`** | **1411** | 1413 | **`-2` rows** | DOUBLE_VERIFIED (19,617,390/19,617,390 5-tuples, 0 missing) | `5d394a4578980699` |
| **`CA(N; t=5, k=30, v=4)`** | **5527** | 5701 | **`-174` rows** | DOUBLE_VERIFIED (145,926,144/145,926,144 5-tuples, 0 missing) | `8a970f79c8b208d1` |
| **`CA(N; t=5, k=31, v=4)`** | **5655** | 5708 | **`-53` rows** | DOUBLE_VERIFIED (173,988,864/173,988,864 5-tuples, 0 missing) | `182cabf0af1e4363` |
| **`CA(N; t=5, k=32, v=4)`** | **5731** | 5859 | **`-128` rows** | DOUBLE_VERIFIED (206,209,024/206,209,024 5-tuples, 0 missing) | `a8a4ba201d22d477` |
| **`CA(N; t=5, k=33, v=4)`** | **5855** | 5980 | **`-125` rows** | DOUBLE_VERIFIED (243,032,064/243,032,064 5-tuples, 0 missing) | `a487a35fe2ba50c2` |
| **`CA(N; t=5, k=34, v=4)`** | **5970** | 6111 | **`-141` rows** | DOUBLE_VERIFIED (284,934,144/284,934,144 5-tuples, 0 missing) | `56b144c188437cbc` |
| **`CA(N; t=5, k=35, v=3)`** | **1660** | 1661 | **`-1` rows** | DOUBLE_VERIFIED (78,885,576/78,885,576 5-tuples, 0 missing) | `6df3df9dfd40492a` |
| **`CA(N; t=5, k=36, v=3)`** | **1677** | 1681 | **`-4` rows** | DOUBLE_VERIFIED (91,609,056/91,609,056 5-tuples, 0 missing) | `48f3de66554f5b12` |
| **`CA(N; t=5, k=38, v=3)`** | **1710** | 1730 | **`-20` rows** | DOUBLE_VERIFIED (121,971,906/121,971,906 5-tuples, 0 missing) | `e13d9db50da2e8bd` |
| **`CA(N; t=5, k=39, v=3)`** | **1735** | 1760 | **`-25` rows** | DOUBLE_VERIFIED (139,908,951/139,908,951 5-tuples, 0 missing) | `afa8dbb8dde5dcb9` |
| **`CA(N; t=5, k=39, v=4)`** | **6529** | 6747 | **`-218` rows** | DOUBLE_VERIFIED (589,575,168/589,575,168 5-tuples, 0 missing) | `f02fdcbd1159676b` |
| **`CA(N; t=5, k=40, v=3)`** | **1750** | 1780 | **`-30` rows** | DOUBLE_VERIFIED (159,895,944/159,895,944 5-tuples, 0 missing) | `44a897c279749e49` |
| **`CA(N; t=5, k=40, v=4)`** | **6575** | 6865 | **`-290` rows** | DOUBLE_VERIFIED (673,800,192/673,800,192 5-tuples, 0 missing) | `b643edf5319ac5f1` |
| **`CA(N; t=5, k=41, v=3)`** | **1774** | 1811 | **`-37` rows** | DOUBLE_VERIFIED (182,103,714/182,103,714 5-tuples, 0 missing) | `b522bb2816a151f3` |
| **`CA(N; t=5, k=41, v=4)`** | **6642** | 6892 | **`-250` rows** | DOUBLE_VERIFIED (767,383,552/767,383,552 5-tuples, 0 missing) | `32763ed1ab439202` |
| **`CA(N; t=5, k=42, v=3)`** | **1786** | 1838 | **`-52` rows** | DOUBLE_VERIFIED (206,712,324/206,712,324 5-tuples, 0 missing) | `895ce1dee0955c36` |
| **`CA(N; t=5, k=42, v=4)`** | **6679** | 7030 | **`-351` rows** | DOUBLE_VERIFIED (871,084,032/871,084,032 5-tuples, 0 missing) | `eb38a9d7211f98a2` |
| **`CA(N; t=5, k=43, v=4)`** | **6805** | 7162 | **`-357` rows** | DOUBLE_VERIFIED (985,700,352/985,700,352 5-tuples, 0 missing) | `568362f96ca9515d` |
| **`CA(N; t=5, k=44, v=4)`** | **6842** | 7162 | **`-320` rows** | DOUBLE_VERIFIED (1,112,072,192/1,112,072,192 5-tuples, 0 missing) | `eda3b2c1aee32568` |
| **`CA(N; t=5, k=45, v=4)`** | **6921** | 7162 | **`-241` rows** | DOUBLE_VERIFIED (1,251,081,216/1,251,081,216 5-tuples, 0 missing) | `fcbcf8fa2081ed62` |
| **`CA(N; t=5, k=46, v=3)`** | **1896** | 1903 | **`-7` rows** | DOUBLE_VERIFIED (333,093,222/333,093,222 5-tuples, 0 missing) | `4768bb171e42b886` |
| **`CA(N; t=5, k=46, v=4)`** | **6975** | 7162 | **`-187` rows** | DOUBLE_VERIFIED (1,403,652,096/1,403,652,096 5-tuples, 0 missing) | `a5d2a70249afd145` |
| **`CA(N; t=5, k=47, v=3)`** | **1915** | 1931 | **`-16` rows** | DOUBLE_VERIFIED (372,747,177/372,747,177 5-tuples, 0 missing) | `50ad4bbaf69dfede` |
| **`CA(N; t=5, k=47, v=4)`** | **7032** | 7162 | **`-130` rows** | DOUBLE_VERIFIED (1,570,753,536/1,570,753,536 5-tuples, 0 missing) | `8392925005fd0315` |
| **`CA(N; t=5, k=48, v=3)`** | **1917** | 1947 | **`-30` rows** | DOUBLE_VERIFIED (416,089,872/416,089,872 5-tuples, 0 missing) | `1cbddaae0b5b72ee` |
| **`CA(N; t=5, k=48, v=4)`** | **7097** | 7162 | **`-65` rows** | DOUBLE_VERIFIED (1,753,399,296/1,753,399,296 5-tuples, 0 missing) | `358eafafb0745dc1` |
| **`CA(N; t=5, k=49, v=3)`** | **1930** | 1975 | **`-45` rows** | DOUBLE_VERIFIED (463,372,812/463,372,812 5-tuples, 0 missing) | `1cdf533b4dd0362f` |
| **`CA(N; t=5, k=50, v=3)`** | **1949** | 2041 | **`-92` rows** | DOUBLE_VERIFIED (514,858,680/514,858,680 5-tuples, 0 missing) | `55a65c832866e17d` |
| **`CA(N; t=5, k=51, v=3)`** | **2044** | 2054 | **`-10` rows** | DOUBLE_VERIFIED (570,821,580/570,821,580 5-tuples, 0 missing) | `560528cfb999ee1e` |
| **`CA(N; t=5, k=51, v=4)`** | **7487** | 7531 | **`-44` rows** | DOUBLE_VERIFIED (2,405,437,440/2,405,437,440 5-tuples, 0 missing) | `5bc894d25bf7e0cf` |
| **`CA(N; t=5, k=52, v=3)`** | **2055** | 2068 | **`-13` rows** | DOUBLE_VERIFIED (631,547,280/631,547,280 5-tuples, 0 missing) | `54319e1ec8633ca1` |
| **`CA(N; t=5, k=52, v=4)`** | **7518** | 7598 | **`-80` rows** | DOUBLE_VERIFIED (2,661,335,040/2,661,335,040 5-tuples, 0 missing) | `f97df4d5f8400260` |
| **`CA(N; t=5, k=53, v=3)`** | **2064** | 2076 | **`-12` rows** | DOUBLE_VERIFIED (697,333,455/697,333,455 5-tuples, 0 missing) | `a1c351d578384be4` |
| **`CA(N; t=5, k=53, v=4)`** | **7574** | 7615 | **`-41` rows** | DOUBLE_VERIFIED (2,938,557,440/2,938,557,440 5-tuples, 0 missing) | `404cf2f448cff48a` |
| **`CA(N; t=5, k=54, v=3)`** | **2072** | 2098 | **`-26` rows** | DOUBLE_VERIFIED (768,489,930/768,489,930 5-tuples, 0 missing) | `ae7944653a96e9d2` |
| **`CA(N; t=5, k=54, v=4)`** | **7618** | 7641 | **`-23` rows** | DOUBLE_VERIFIED (3,238,410,240/3,238,410,240 5-tuples, 0 missing) | `83f2105904d2fd34` |
| **`CA(N; t=5, k=55, v=3)`** | **2083** | 2109 | **`-26` rows** | DOUBLE_VERIFIED (845,338,923/845,338,923 5-tuples, 0 missing) | `f585eaf6900ee44a` |
| **`CA(N; t=5, k=56, v=3)`** | **2090** | 2125 | **`-35` rows** | DOUBLE_VERIFIED (928,215,288/928,215,288 5-tuples, 0 missing) | `48382bc6a49fb365` |
| **`CA(N; t=5, k=57, v=3)`** | **2098** | 2131 | **`-33` rows** | DOUBLE_VERIFIED (1,017,466,758/1,017,466,758 5-tuples, 0 missing) | `307177856b611ebe` |
| **`CA(N; t=5, k=58, v=3)`** | **2116** | 2150 | **`-34` rows** | DOUBLE_VERIFIED (1,113,454,188/1,113,454,188 5-tuples, 0 missing) | `62f904c44e08e762` |
| **`CA(N; t=5, k=59, v=3)`** | **2114** | 2157 | **`-43` rows** | DOUBLE_VERIFIED (1,216,551,798/1,216,551,798 5-tuples, 0 missing) | `c894473e4c2f2e6e` |
| **`CA(N; t=5, k=60, v=3)`** | **2131** | 2200 | **`-69` rows** | DOUBLE_VERIFIED (1,327,147,416/1,327,147,416 5-tuples, 0 missing) | `8f0125eb0df38bd3` |
| **`CA(N; t=5, k=61, v=3)`** | **2138** | 2258 | **`-120` rows** | DOUBLE_VERIFIED (1,445,642,721/1,445,642,721 5-tuples, 0 missing) | `c68a0f62f9c1251d` |
| **`CA(N; t=5, k=62, v=3)`** | **2145** | 2266 | **`-121` rows** | DOUBLE_VERIFIED (1,572,453,486/1,572,453,486 5-tuples, 0 missing) | `9eabe38c7b5e1378` |
| **`CA(N; t=5, k=63, v=3)`** | **2168** | 2284 | **`-116` rows** | DOUBLE_VERIFIED (1,708,009,821/1,708,009,821 5-tuples, 0 missing) | `0b29b55c627170e6` |
| **`CA(N; t=5, k=64, v=3)`** | **2171** | 2288 | **`-117` rows** | DOUBLE_VERIFIED (1,852,756,416/1,852,756,416 5-tuples, 0 missing) | `cb27a51037bd2e1c` |
| **`CA(N; t=5, k=65, v=3)`** | **2187** | 2297 | **`-110` rows** | DOUBLE_VERIFIED (2,007,152,784/2,007,152,784 5-tuples, 0 missing) | `9c8a178cef77ef25` |
| **`CA(N; t=5, k=55, v=4)`** | **7630** | 7676 | **`-46` rows** | DOUBLE_VERIFIED (3,562,251,264/3,562,251,264 5-tuples, 0 missing) | `e2249f8cc5c8c9ac` |
| **`CA(N; t=5, k=56, v=4)`** | **7682** | 7718 | **`-36` rows** | DOUBLE_VERIFIED (3,911,491,584/3,911,491,584 5-tuples, 0 missing) | `e0598369077da175` |
| **`CA(N; t=5, k=57, v=4)`** | **7741** | 7799 | **`-58` rows** | DOUBLE_VERIFIED (4,287,596,544/4,287,596,544 5-tuples, 0 missing) | `9e376bcc12f05bd3` |
| **`CA(N; t=5, k=58, v=4)`** | **7784** | 7870 | **`-86` rows** | DOUBLE_VERIFIED (4,692,086,784/4,692,086,784 5-tuples, 0 missing) | `0f8928155dea6df4` |
| **`CA(N; t=5, k=59, v=4)`** | **7843** | 7881 | **`-38` rows** | DOUBLE_VERIFIED (5,126,539,264/5,126,539,264 5-tuples, 0 missing) | `739aebcda0cb634d` |
| **`CA(N; t=5, k=60, v=4)`** | **7894** | 7932 | **`-38` rows** | DOUBLE_VERIFIED (5,592,588,288/5,592,588,288 5-tuples, 0 missing) | `0b61a6a3cf612c86` |
| **`CA(N; t=5, k=61, v=4)`** | **7916** | 7977 | **`-61` rows** | DOUBLE_VERIFIED (6,091,926,528/6,091,926,528 5-tuples, 0 missing) | `0d646969a48bb95c` |
| **`CA(N; t=5, k=62, v=4)`** | **7962** | 8017 | **`-55` rows** | DOUBLE_VERIFIED (6,626,306,048/6,626,306,048 5-tuples, 0 missing) | `e27002e540e57d8f` |

### Verified Exact Ties to Live 2026 Published Bounds (20 Arrays)

| Covering Array | Verified $N$ | Live 2026 Bound | Verification |
| :--- | :---: | :---: | :--- |
| `CA(N; t=3, k=10, v=8)` | 512 | 512 | DOUBLE_VERIFIED (61,440/61,440 3-tuples, 0 missing) |
| `CA(N; t=3, k=10, v=9)` | 729 | 729 | DOUBLE_VERIFIED (87,480/87,480 3-tuples, 0 missing) |
| `CA(N; t=3, k=11, v=2)` | 12 | 12 | DOUBLE_VERIFIED (1,320/1,320 3-tuples, 0 missing) |
| `CA(N; t=3, k=20, v=3)` | 59 | 59 | DOUBLE_VERIFIED (30,780/30,780 3-tuples, 0 missing) |
| `CA(N; t=3, k=21, v=4)` | 127 | 127 | DOUBLE_VERIFIED (85,120/85,120 3-tuples, 0 missing) |
| `CA(N; t=3, k=31, v=5)` | 249 | 249 | DOUBLE_VERIFIED (561,875/561,875 3-tuples, 0 missing) |
| `CA(N; t=3, k=38, v=4)` | 152 | 152 | DOUBLE_VERIFIED (539,904/539,904 3-tuples, 0 missing) |
| `CA(N; t=4, k=10, v=3)` | 159 | 159 | DOUBLE_VERIFIED (17,010/17,010 4-tuples, 0 missing) |
| `CA(N; t=4, k=13, v=4)` | 508 | 508 | DOUBLE_VERIFIED (183,040/183,040 4-tuples, 0 missing) |
| `CA(N; t=4, k=14, v=4)` | 508 | 508 | DOUBLE_VERIFIED (256,256/256,256 4-tuples, 0 missing) |
| `CA(N; t=4, k=15, v=4)` | 508 | 508 | DOUBLE_VERIFIED (349,440/349,440 4-tuples, 0 missing) |
| `CA(N; t=4, k=16, v=3)` | 237 | 237 | DOUBLE_VERIFIED (147,420/147,420 4-tuples, 0 missing) |
| `CA(N; t=4, k=16, v=4)` | 508 | 508 | DOUBLE_VERIFIED (465,920/465,920 4-tuples, 0 missing) |
| `CA(N; t=4, k=18, v=3)` | 271 | 271 | DOUBLE_VERIFIED (247,860/247,860 4-tuples, 0 missing) |
| `CA(N; t=4, k=20, v=2)` | 39 | 39 | DOUBLE_VERIFIED (77,520/77,520 4-tuples, 0 missing) |
| `CA(N; t=4, k=24, v=2)` | 46 | 46 | DOUBLE_VERIFIED (170,016/170,016 4-tuples, 0 missing) |
| `CA(N; t=4, k=28, v=2)` | 53 | 53 | DOUBLE_VERIFIED (327,600/327,600 4-tuples, 0 missing) |
| `CA(N; t=5, k=12, v=3)` | 483 | 483 | DOUBLE_VERIFIED (192,456/192,456 5-tuples, 0 missing) |
| `CA(N; t=5, k=17, v=3)` | 963 | 963 | DOUBLE_VERIFIED (1,503,684/1,503,684 5-tuples, 0 missing) |
| `CA(N; t=5, k=37, v=3)` | 1693 | 1693 | DOUBLE_VERIFIED (105,922,971/105,922,971 5-tuples, 0 missing) |

---

## 3. EPFL 2026 Combinational Logic Synthesis (`epfl_logic_synthesis/`)

- **20/20 Formally SAT-Proved LUT-6 Progression (`epfl_v5_combined_report.json`):** `163,989` (v1) $\rightarrow$ `92,049` (v2) $\rightarrow$ `88,879` (v3) $\rightarrow$ `81,525` (v4.6) $\rightarrow$ **`67,528` (v5.9)** (**`-58.82%`** vs v1; official merged 2026 `lsils/benchmarks` record sum = `61,501`).
- **Highlights:** `priority=75 @ lvl=10` (**-11** vs official merged table `86` and **-4** vs leading open PR #98 `79`, at 3.3×–4× shallower depth), `voter=1,125 @ lvl=15` (**-20** vs official merged table `1,145`), `arbiter=256` (**-3** vs official merged table `259`), `max=511 @ lvl=67` (exact tie at **half depth** `67` vs `134`), plus recent Runpod v5.9 cuts on `int2float` (`28 -> 19`, just `+2` from official `17`), `cavlc` (`84 -> 68`), and `i2c` (`199 -> 192`).

| Circuit | v1 LUT-6 | v4.6 LUT-6 | **v5.9 Best** | EPFL 2026 Record | Gap | Levels | Formal Equivalence |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :--- |
| `ctrl` | 28 | 26 | **25** | 25 | **0 (tie)** | 4 | `ABC_SAT_CEC_PASS` |
| `dec` | 273 | 272 | **264** | 264 | **0 (tie)** | 2 | `ABC_SAT_CEC_PASS` |
| `cavlc` | 123 | 115 | **68** | 46 | +22 | 6 | `ABC_SAT_CEC_PASS` |
| `int2float` | 48 | 33 | **19** | 17 | +2 | 5 | `ABC_SAT_CEC_PASS` |
| `router` | 55 | 30 | **23** | 18 | +5 | 7 | `ABC_SAT_CEC_PASS` |
| `priority` | 285 | 130 | **75** | 86 | **-11** | 10 | `ABC_SAT_CEC_PASS` |
| `i2c` | 350 | 215 | **192** | 173 | +19 | 9 | `ABC_SAT_CEC_PASS` |
| `arbiter` | 2,609 | 2,589 | **256** | 259 | **-3** | 103 | `ABC_SAT_CEC_PASS` |
| `voter` | 3,405 | 1,393 | **1,125** | 1,145 | **-20** | 15 | `ABC_SAT_CEC_PASS` |
| `mem_ctrl` | 11,952 | 3,918 | **2,387** | 1,669 | +718 | 27 | `ABC_SAT_CEC_PASS` |
| `adder` | 192 | 192 | **129** | 129 | **0 (tie)** | 128 | `ABC_SAT_CEC_PASS` |
| `bar` | 512 | 512 | **512** | 512 | **0 (tie)** | 4 | `ABC_SAT_CEC_PASS` |
| `max` | 750 | 626 | **511** | 511 | **0 (tie)** | 67 | `ABC_SAT_CEC_PASS` |
| `sin` | 1,961 | 1,323 | **1,230** | 994 | +236 | 61 | `ABC_SAT_CEC_PASS` |
| `square` | 5,447 | 3,435 | **3,279** | 2,894 | +385 | 66 | `ABC_GIA_CEC_PASS` |
| `sqrt` | 8,212 | 4,932 | **3,112** | 2,958 | +154 | 1119 | `ABC_SAT_CEC_PASS` |
| `multiplier` | 9,528 | 5,542 | **4,896** | 4,282 | +614 | 97 | `ABC_SAT_CEC_PASS` |
| `log2` | 11,035 | 7,150 | **6,323** | 5,986 | +337 | 130 | `ABC_SAT_CEC_PASS` |
| `div` | 27,831 | 3,480 | **3,133** | 3,082 | +51 | 1114 | `ABC_SAT_CEC_PASS` |
| `hyp` | 79,393 | 45,612 | **39,969** | 36,451 | +3518 | 4510 | `ABC_SAT_CEC_PASS` |

*Honest note:* Every circuit — including the 214,335-node `hyp` circuit (`39,969` LUT-6s) — passed standalone formal SAT combinational equivalence (`ABC cec -n` / `&cec`). Note that while `priority=75 @ lvl=10` beats both the official merged table (`86`) and every open PR (`79` in PR #98), our `voter=1,125` and `arbiter=256` beat the official merged 2026 table (`1,145` and `259`) while open unmerged community PRs exist at `980` (`voter`, PR #45) and `237` (`arbiter`, PR #98).

---

## Independent Zero-Trust Verification

Verify every covering code certificate, covering array, and all 20 EPFL LUT-6 netlists locally:

```bash
python scripts/verify_all.py
```

*(For billion-tuple `t=5` covering arrays, compile `covering_arrays/syndicate_ca_verify.cpp` or pass `--full-python` to run the exhaustive Python verifier.)*

## Support Compute & Open Research

Fund GPU time, local workstation hardware, or commission verified optimization & zero-egress AI systems engineering directly via Stripe:

- **Direct Payment Link (`$5`–`$10,000`, custom amount):** https://buy.stripe.com/4gM00ifrN4SUcxwddgfMA00
- **Stripe Public Profile:** https://stripe.com/@syndicate_sovereign_ai_systems

## License

MIT — see [`LICENSE`](LICENSE).
