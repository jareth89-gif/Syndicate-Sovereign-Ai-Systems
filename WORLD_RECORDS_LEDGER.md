# Syndicate Sovereign AI Systems — Master World-Record & Peer-Review Ledger

> **Last Updated:** 2026-12-02 10:14:13  
> **Reference Baselines:** Live 2026 [`coveringarraytools.org`](https://coveringarraytools.org/) (commit `4f44251`) & Official [EPFL 2026 Combinational Benchmark Suite](https://github.com/lsils/benchmarks)  
> **Verification Standard:** Dual independent exact checkers for every Covering Array (`0` missing tuples); standalone UC Berkeley ABC SAT `cec` formal proofs for EPFL LUT-6 netlists.

## 1. Software Track — Confirmed Beats Over Live 2026 `coveringarraytools.org` Upper Bounds (77 Records)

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
| **`CA(N; t=5, k=36, v=3)`** | **`1677`** | `1681` | **`-4` rows** | DOUBLE_VERIFIED (91,609,056/91,609,056 5-tuples, 0 missing) | `CA_1677_5_36_3.txt` | `48f3de66554f5b12` |
| **`CA(N; t=5, k=38, v=3)`** | **`1710`** | `1730` | **`-20` rows** | DOUBLE_VERIFIED (121,971,906/121,971,906 5-tuples, 0 missing) | `CA_1710_5_38_3.txt` | `e13d9db50da2e8bd` |
| **`CA(N; t=5, k=39, v=3)`** | **`1735`** | `1760` | **`-25` rows** | DOUBLE_VERIFIED (139,908,951/139,908,951 5-tuples, 0 missing) | `CA_1735_5_39_3.txt` | `afa8dbb8dde5dcb9` |
| **`CA(N; t=5, k=39, v=4)`** | **`6529`** | `6747` | **`-218` rows** | DOUBLE_VERIFIED (589,575,168/589,575,168 5-tuples, 0 missing) | `CA_6529_5_39_4.txt` | `f02fdcbd1159676b` |
| **`CA(N; t=5, k=40, v=3)`** | **`1750`** | `1780` | **`-30` rows** | DOUBLE_VERIFIED (159,895,944/159,895,944 5-tuples, 0 missing) | `CA_1750_5_40_3.txt` | `44a897c279749e49` |
| **`CA(N; t=5, k=40, v=4)`** | **`6575`** | `6865` | **`-290` rows** | DOUBLE_VERIFIED (673,800,192/673,800,192 5-tuples, 0 missing) | `CA_6575_5_40_4.txt` | `b643edf5319ac5f1` |
| **`CA(N; t=5, k=41, v=3)`** | **`1774`** | `1811` | **`-37` rows** | DOUBLE_VERIFIED (182,103,714/182,103,714 5-tuples, 0 missing) | `CA_1774_5_41_3.txt` | `b522bb2816a151f3` |
| **`CA(N; t=5, k=41, v=4)`** | **`6642`** | `6892` | **`-250` rows** | DOUBLE_VERIFIED (767,383,552/767,383,552 5-tuples, 0 missing) | `CA_6642_5_41_4.txt` | `32763ed1ab439202` |
| **`CA(N; t=5, k=42, v=3)`** | **`1786`** | `1838` | **`-52` rows** | DOUBLE_VERIFIED (206,712,324/206,712,324 5-tuples, 0 missing) | `CA_1786_5_42_3.txt` | `895ce1dee0955c36` |
| **`CA(N; t=5, k=42, v=4)`** | **`6679`** | `7030` | **`-351` rows** | DOUBLE_VERIFIED (871,084,032/871,084,032 5-tuples, 0 missing) | `CA_6679_5_42_4.txt` | `eb38a9d7211f98a2` |
| **`CA(N; t=5, k=43, v=4)`** | **`6805`** | `7162` | **`-357` rows** | DOUBLE_VERIFIED (985,700,352/985,700,352 5-tuples, 0 missing) | `CA_6805_5_43_4.txt` | `568362f96ca9515d` |
| **`CA(N; t=5, k=44, v=4)`** | **`6842`** | `7162` | **`-320` rows** | DOUBLE_VERIFIED (1,112,072,192/1,112,072,192 5-tuples, 0 missing) | `CA_6842_5_44_4.txt` | `eda3b2c1aee32568` |
| **`CA(N; t=5, k=45, v=4)`** | **`6921`** | `7162` | **`-241` rows** | DOUBLE_VERIFIED (1,251,081,216/1,251,081,216 5-tuples, 0 missing) | `CA_6921_5_45_4.txt` | `fcbcf8fa2081ed62` |
| **`CA(N; t=5, k=46, v=3)`** | **`1896`** | `1903` | **`-7` rows** | DOUBLE_VERIFIED (333,093,222/333,093,222 5-tuples, 0 missing) | `CA_1896_5_46_3.txt` | `4768bb171e42b886` |
| **`CA(N; t=5, k=46, v=4)`** | **`6975`** | `7162` | **`-187` rows** | DOUBLE_VERIFIED (1,403,652,096/1,403,652,096 5-tuples, 0 missing) | `CA_6975_5_46_4.txt` | `a5d2a70249afd145` |
| **`CA(N; t=5, k=47, v=3)`** | **`1915`** | `1931` | **`-16` rows** | DOUBLE_VERIFIED (372,747,177/372,747,177 5-tuples, 0 missing) | `CA_1915_5_47_3.txt` | `50ad4bbaf69dfede` |
| **`CA(N; t=5, k=47, v=4)`** | **`7032`** | `7162` | **`-130` rows** | DOUBLE_VERIFIED (1,570,753,536/1,570,753,536 5-tuples, 0 missing) | `CA_7032_5_47_4.txt` | `8392925005fd0315` |
| **`CA(N; t=5, k=48, v=3)`** | **`1917`** | `1947` | **`-30` rows** | DOUBLE_VERIFIED (416,089,872/416,089,872 5-tuples, 0 missing) | `CA_1917_5_48_3.txt` | `1cbddaae0b5b72ee` |
| **`CA(N; t=5, k=48, v=4)`** | **`7097`** | `7162` | **`-65` rows** | DOUBLE_VERIFIED (1,753,399,296/1,753,399,296 5-tuples, 0 missing) | `CA_7097_5_48_4.txt` | `358eafafb0745dc1` |
| **`CA(N; t=5, k=49, v=3)`** | **`1930`** | `1975` | **`-45` rows** | DOUBLE_VERIFIED (463,372,812/463,372,812 5-tuples, 0 missing) | `CA_1930_5_49_3.txt` | `1cdf533b4dd0362f` |
| **`CA(N; t=5, k=50, v=3)`** | **`1949`** | `2041` | **`-92` rows** | DOUBLE_VERIFIED (514,858,680/514,858,680 5-tuples, 0 missing) | `CA_1949_5_50_3.txt` | `55a65c832866e17d` |
| **`CA(N; t=5, k=51, v=3)`** | **`2044`** | `2054` | **`-10` rows** | DOUBLE_VERIFIED (570,821,580/570,821,580 5-tuples, 0 missing) | `CA_2044_5_51_3.txt` | `560528cfb999ee1e` |
| **`CA(N; t=5, k=51, v=4)`** | **`7487`** | `7531` | **`-44` rows** | DOUBLE_VERIFIED (2,405,437,440/2,405,437,440 5-tuples, 0 missing) | `CA_7487_5_51_4.txt` | `5bc894d25bf7e0cf` |
| **`CA(N; t=5, k=52, v=3)`** | **`2055`** | `2068` | **`-13` rows** | DOUBLE_VERIFIED (631,547,280/631,547,280 5-tuples, 0 missing) | `CA_2055_5_52_3.txt` | `54319e1ec8633ca1` |
| **`CA(N; t=5, k=52, v=4)`** | **`7518`** | `7598` | **`-80` rows** | DOUBLE_VERIFIED (2,661,335,040/2,661,335,040 5-tuples, 0 missing) | `CA_7518_5_52_4.txt` | `f97df4d5f8400260` |
| **`CA(N; t=5, k=53, v=3)`** | **`2064`** | `2076` | **`-12` rows** | DOUBLE_VERIFIED (697,333,455/697,333,455 5-tuples, 0 missing) | `CA_2064_5_53_3.txt` | `a1c351d578384be4` |
| **`CA(N; t=5, k=53, v=4)`** | **`7574`** | `7615` | **`-41` rows** | DOUBLE_VERIFIED (2,938,557,440/2,938,557,440 5-tuples, 0 missing) | `CA_7574_5_53_4.txt` | `404cf2f448cff48a` |
| **`CA(N; t=5, k=54, v=3)`** | **`2072`** | `2098` | **`-26` rows** | DOUBLE_VERIFIED (768,489,930/768,489,930 5-tuples, 0 missing) | `CA_2072_5_54_3.txt` | `ae7944653a96e9d2` |
| **`CA(N; t=5, k=54, v=4)`** | **`7618`** | `7641` | **`-23` rows** | DOUBLE_VERIFIED (3,238,410,240/3,238,410,240 5-tuples, 0 missing) | `CA_7618_5_54_4.txt` | `83f2105904d2fd34` |
| **`CA(N; t=5, k=55, v=3)`** | **`2083`** | `2109` | **`-26` rows** | DOUBLE_VERIFIED (845,338,923/845,338,923 5-tuples, 0 missing) | `CA_2083_5_55_3.txt` | `f585eaf6900ee44a` |
| **`CA(N; t=5, k=55, v=4)`** | **`7630`** | `7676` | **`-46` rows** | DOUBLE_VERIFIED (3,562,251,264/3,562,251,264 5-tuples, 0 missing) | `CA_7630_5_55_4.txt` | `d7d9903921b0f9a7` |
| **`CA(N; t=5, k=56, v=3)`** | **`2090`** | `2125` | **`-35` rows** | DOUBLE_VERIFIED (928,215,288/928,215,288 5-tuples, 0 missing) | `CA_2090_5_56_3.txt` | `48382bc6a49fb365` |
| **`CA(N; t=5, k=56, v=4)`** | **`7682`** | `7711` | **`-29` rows** | DOUBLE_VERIFIED (3,911,491,584/3,911,491,584 5-tuples, 0 missing) | `CA_7682_5_56_4.txt` | `6608e3eabe017b8a` |
| **`CA(N; t=5, k=57, v=3)`** | **`2098`** | `2145` | **`-47` rows** | DOUBLE_VERIFIED (1,017,466,758/1,017,466,758 5-tuples, 0 missing) | `CA_2098_5_57_3.txt` | `fcdfd64cc670ea86` |
| **`CA(N; t=5, k=57, v=4)`** | **`7741`** | `7770` | **`-29` rows** | DOUBLE_VERIFIED (4,287,596,544/4,287,596,544 5-tuples, 0 missing) | `CA_7741_5_57_4.txt` | `4ba70b1aab8a4bae` |
| **`CA(N; t=5, k=58, v=3)`** | **`2116`** | `2158` | **`-42` rows** | DOUBLE_VERIFIED (1,113,454,188/1,113,454,188 5-tuples, 0 missing) | `CA_2116_5_58_3.txt` | `b81efbe64350aaf4` |
| **`CA(N; t=5, k=58, v=4)`** | **`7784`** | `7830` | **`-46` rows** | DOUBLE_VERIFIED (4,692,086,784/4,692,086,784 5-tuples, 0 missing) | `CA_7784_5_58_4.txt` | `ffe1532dc412ada4` |
| **`CA(N; t=5, k=59, v=3)`** | **`2114`** | `2178` | **`-64` rows** | DOUBLE_VERIFIED (1,216,551,798/1,216,551,798 5-tuples, 0 missing) | `CA_2114_5_59_3.txt` | `63129e8d7b7f7daa` |
| **`CA(N; t=5, k=59, v=4)`** | **`7843`** | `7889` | **`-46` rows** | DOUBLE_VERIFIED (5,126,539,264/5,126,539,264 5-tuples, 0 missing) | `CA_7843_5_59_4.txt` | `83a18d4a390b6fcf` |
| **`CA(N; t=5, k=60, v=3)`** | **`2131`** | `2196` | **`-65` rows** | DOUBLE_VERIFIED (1,327,147,416/1,327,147,416 5-tuples, 0 missing) | `CA_2131_5_60_3.txt` | `2694a52e0fc14424` |
| **`CA(N; t=5, k=60, v=4)`** | **`7894`** | `7948` | **`-54` rows** | DOUBLE_VERIFIED (5,592,588,288/5,592,588,288 5-tuples, 0 missing) | `CA_7894_5_60_4.txt` | `39666400122f3038` |
| **`CA(N; t=5, k=61, v=3)`** | **`2138`** | `2218` | **`-80` rows** | DOUBLE_VERIFIED (1,445,642,721/1,445,642,721 5-tuples, 0 missing) | `CA_2138_5_61_3.txt` | `911c6a1a8e178946` |
| **`CA(N; t=5, k=61, v=4)`** | **`7916`** | `8007` | **`-91` rows** | DOUBLE_VERIFIED (6,091,926,528/6,091,926,528 5-tuples, 0 missing) | `CA_7916_5_61_4.txt` | `9267d80187c83d3e` |
| **`CA(N; t=5, k=62, v=3)`** | **`2145`** | `2232` | **`-87` rows** | DOUBLE_VERIFIED (1,572,453,486/1,572,453,486 5-tuples, 0 missing) | `CA_2145_5_62_3.txt` | `3148e0604399b293` |
| **`CA(N; t=5, k=62, v=4)`** | **`7962`** | `8065` | **`-103` rows** | DOUBLE_VERIFIED (6,626,306,048/6,626,306,048 5-tuples, 0 missing) | `CA_7962_5_62_4.txt` | `672332da55629ed2` |
| **`CA(N; t=5, k=63, v=3)`** | **`2168`** | `2254` | **`-86` rows** | DOUBLE_VERIFIED (1,708,009,821/1,708,009,821 5-tuples, 0 missing) | `CA_2168_5_63_3.txt` | `90e82eaffe7b17b8` |
| **`CA(N; t=5, k=64, v=3)`** | **`2171`** | `2273` | **`-102` rows** | DOUBLE_VERIFIED (1,852,756,416/1,852,756,416 5-tuples, 0 missing) | `CA_2171_5_64_3.txt` | `31a861d88d9ab466` |
| **`CA(N; t=5, k=65, v=3)`** | **`2187`** | `2297` | **`-110` rows** | DOUBLE_VERIFIED (2,007,152,784/2,007,152,784 5-tuples, 0 missing) | `CA_2187_5_65_3.txt` | `e7956cdb35dc782d` |
| **`CA(N; t=5, k=66, v=3)`** | **`2214`** | `2304` | **`-90` rows** | DOUBLE_VERIFIED (2,171,673,504/2,171,673,504 5-tuples, 0 missing) | `CA_2214_5_66_3.txt` | `8c923e99d73ed896` |
| **`CA(N; t=5, k=67, v=3)`** | **`2228`** | `2308` | **`-80` rows** | DOUBLE_VERIFIED (2,346,808,464/2,346,808,464 5-tuples, 0 missing) | `CA_2228_5_67_3.txt` | `d5f72feaa5f9900c` |
| **`CA(N; t=5, k=68, v=3)`** | **`2246`** | `2318` | **`-72` rows** | DOUBLE_VERIFIED (2,533,063,104/2,533,063,104 5-tuples, 0 missing) | `CA_2246_5_68_3.txt` | `0c058fff806cfbbc` |
| **`CA(N; t=5, k=71, v=3)`** | **`2316`** | `2354` | **`-38` rows** | DOUBLE_VERIFIED (3,163,837,887/3,163,837,887 5-tuples, 0 missing) | `CA_2316_5_71_3.txt` | `6ffc99b01a0ace26` |
| **`CA(N; t=5, k=72, v=3)`** | **`2322`** | `2361` | **`-39` rows** | DOUBLE_VERIFIED (3,399,945,192/3,399,945,192 5-tuples, 0 missing) | `CA_2322_5_72_3.txt` | `3f12442cc6f31679` |
| **`CA(N; t=5, k=73, v=3)`** | **`2337`** | `2364` | **`-27` rows** | DOUBLE_VERIFIED (3,649,941,162/3,649,941,162 5-tuples, 0 missing) | `CA_2337_5_73_3.txt` | `eb41456d5e87194e` |
| **`CA(N; t=5, k=74, v=3)`** | **`2348`** | `2379` | **`-31` rows** | DOUBLE_VERIFIED (3,914,429,652/3,914,429,652 5-tuples, 0 missing) | `CA_2348_5_74_3.txt` | `ee327738347b9177` |
| **`CA(N; t=5, k=75, v=3)`** | **`2355`** | `2391` | **`-36` rows** | DOUBLE_VERIFIED (4,194,031,770/4,194,031,770 5-tuples, 0 missing) | `CA_2355_5_75_3.txt` | `7e65a511f0c0e221` |
| **`CA(N; t=5, k=76, v=3)`** | **`2359`** | `2403` | **`-44` rows** | DOUBLE_VERIFIED (4,489,386,120/4,489,386,120 5-tuples, 0 missing) | `CA_2359_5_76_3.txt` | `7990f3cc3e602c99` |
| **`CA(N; t=5, k=77, v=3)`** | **`2369`** | `2419` | **`-50` rows** | DOUBLE_VERIFIED (4,801,149,045/4,801,149,045 5-tuples, 0 missing) | `CA_2369_5_77_3.txt` | `19a2ba073933dd87` |
| **`CA(N; t=5, k=78, v=3)`** | **`2380`** | `2427` | **`-47` rows** | DOUBLE_VERIFIED (5,129,994,870/5,129,994,870 5-tuples, 0 missing) | `CA_2380_5_78_3.txt` | `56009646fb004005` |
| **`CA(N; t=5, k=79, v=3)`** | **`2391`** | `2438` | **`-47` rows** | DOUBLE_VERIFIED (5,476,616,145/5,476,616,145 5-tuples, 0 missing) | `CA_2391_5_79_3.txt` | `d7cb567b06f3e6b2` |
| **`CA(N; t=5, k=80, v=3)`** | **`2404`** | `2450` | **`-46` rows** | DOUBLE_VERIFIED (5,841,723,888/5,841,723,888 5-tuples, 0 missing) | `CA_2404_5_80_3.txt` | `b69fcbbf385d9b7b` |
| **`CA(N; t=5, k=81, v=3)`** | **`2411`** | `2457` | **`-46` rows** | DOUBLE_VERIFIED (6,226,047,828/6,226,047,828 5-tuples, 0 missing) | `CA_2411_5_81_3.txt` | `3e6d2df6f24906c5` |

## 2. Software Track — Confirmed Exact Ties to Live 2026 Published Optima (20 Arrays)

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
| `CA(N; t=5, k=37, v=3)` | `1693` | `1693` | DOUBLE_VERIFIED (105,922,971/105,922,971 5-tuples, 0 missing) | `CA_1693_5_37_3.txt` |

## 3. Hardware Track — EPFL 2026 Combinational Logic Synthesis (20/20 Circuits)

- **Verified 20-Circuit LUT-6 Progression:** `163,989` (v1) → `92,049` (v2) → `88,879` (v3) → `81,525` (v4.6) → **`67,526` (v5.7 — 20/20 Formally SAT-Proved!)** (**`-58.82%`** vs v1; official 2026 EPFL record sum = `61,501`).

| Circuit | Category | v4.6 LUT-6 | Current Best LUT-6 | 2026 EPFL Record | Gap | Depth | Verification |
|---|---|---:|---:|---:|---:|---:|---|
| `ctrl` | random_control | 26 | **25** | 25 | +0 | 4 | `ABC_SAT_CEC_PASS` |
| `dec` | random_control | 272 | **264** | 264 | +0 | 2 | `ABC_SAT_CEC_PASS` |
| `cavlc` | random_control | 115 | **66** | 46 | +20 | 5 | `ABC_SAT_CEC_PASS` |
| `int2float` | random_control | 33 | **19** | 17 | +2 | 4 | `ABC_SAT_CEC_PASS` |
| `router` | random_control | 30 | **23** | 18 | +5 | 7 | `ABC_SAT_CEC_PASS` |
| `priority` | random_control | 130 | **75** | 86 | -11 | 10 | `ABC_SAT_CEC_PASS` |
| `i2c` | random_control | 215 | **192** | 173 | +19 | 9 | `ABC_SAT_CEC_PASS` |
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
