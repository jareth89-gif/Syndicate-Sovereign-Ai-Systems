// Copyright (c) 2026 Anthony — Syndicate Sovereign AI Systems (S.S.A.). All Rights Reserved.
// Software Track v5: Hybrid Group-Action + Free-Row + Cyclotomy Covering Array Engine (C++20, 8-thread)
// Modes:
//   1. cyclotomy <t> <v> <q_max> <out_dir>
//      Generates Colbourn (2010) Cyclotomy CAs (Types 1, 2, 3, 3a, 3b, 4, 4a) over prime fields F_q
//      with exact brute-force verification of ALL C(k,t)*v^t tuples, saving strictly verified records!
//   2. hybrid <t> <k> <v> <group> <m_orbits> <const_rows> <free_rows> <stage1_sec> <stage2_sec> <threads> <out_json>
//      Stage 1: 8-thread symbol-group orbit search (Z3, S3, GF4, Z4, AGL14, AGL15, S2, Z5) to reach minimum
//               uncovered orbits on m*|G| + const_rows.
//      Stage 2: Expands best orbit matrix, appends `free_rows` randomized/greedy rows (breaking |G|-row
//               quantization!), and runs 8-thread exact joint-delta 2-cell + 1-cell PAWS Tabu on the full
//               N = const_rows + m*|G| + free_rows matrix until uncov == 0!
//      Always finishes with an independent full-matrix O(N * C(k,t)) verification before writing JSON.

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <mutex>
#include <numeric>
#include <random>
#include <string>
#include <thread>
#include <vector>

struct XorShift64 {
    uint64_t s;
    explicit XorShift64(uint64_t seed) : s(seed ? seed : 0x9e3779b97f4a7c15ULL) {}
    inline uint64_t next() {
        uint64_t x = s;
        x ^= x << 13;
        x ^= x >> 7;
        x ^= x << 17;
        return s = x;
    }
    inline uint32_t next_u32(uint32_t bound) { return static_cast<uint32_t>(next() % bound); }
};

struct GroupDef {
    std::string name;
    int v;
    std::vector<std::vector<uint8_t>> perms;
};

static GroupDef make_group(const std::string& gname, int v) {
    GroupDef g;
    g.name = gname;
    g.v = v;
    if (gname == "S2" && v == 2) {
        g.perms = {{0, 1}, {1, 0}};
    } else if (gname == "Z3" && v == 3) {
        g.perms = {{0, 1, 2}, {1, 2, 0}, {2, 0, 1}};
    } else if (gname == "S3" && v == 3) {
        g.perms = {{0, 1, 2}, {0, 2, 1}, {1, 0, 2}, {1, 2, 0}, {2, 0, 1}, {2, 1, 0}};
    } else if (gname == "Z4" && v == 4) {
        g.perms = {{0, 1, 2, 3}, {1, 2, 3, 0}, {2, 3, 0, 1}, {3, 0, 1, 2}};
    } else if (gname == "GF4" && v == 4) {
        g.perms = {{0, 1, 2, 3}, {1, 0, 3, 2}, {2, 3, 0, 1}, {3, 2, 1, 0}};
    } else if (gname == "AGL14" && v == 4) {
        // GF(4) mul table: 0->0, 1->1, 2->alpha, 3->alpha+1 (alpha^2 = alpha + 1)
        static const uint8_t mul4[4][4] = {
            {0, 0, 0, 0}, {0, 1, 2, 3}, {0, 2, 3, 1}, {0, 3, 1, 2}
        };
        for (uint8_t a = 1; a < 4; ++a) {
            for (uint8_t b = 0; b < 4; ++b) {
                std::vector<uint8_t> p(4);
                for (uint8_t x = 0; x < 4; ++x) p[x] = mul4[a][x] ^ b;
                g.perms.push_back(std::move(p));
            }
        }
    } else if (gname == "Z5" && v == 5) {
        for (int b = 0; b < 5; ++b) {
            std::vector<uint8_t> p(5);
            for (int x = 0; x < 5; ++x) p[x] = static_cast<uint8_t>((x + b) % 5);
            g.perms.push_back(std::move(p));
        }
    } else if (gname == "AGL15" && v == 5) {
        for (int a = 1; a < 5; ++a) {
            for (int b = 0; b < 5; ++b) {
                std::vector<uint8_t> p(5);
                for (int x = 0; x < 5; ++x) p[x] = static_cast<uint8_t>((a * x + b) % 5);
                g.perms.push_back(std::move(p));
            }
        }
    } else if (gname == "NONE") {
        std::vector<uint8_t> id(v);
        std::iota(id.begin(), id.end(), 0);
        g.perms.push_back(std::move(id));
    }
    return g;
}

static uint64_t pow_u64(uint64_t base, int exp) {
    uint64_t r = 1;
    for (int i = 0; i < exp; ++i) r *= base;
    return r;
}

static void enumerate_combos(int k, int t, std::vector<std::array<int, 4>>& combos) {
    combos.clear();
    if (t == 3) {
        for (int a = 0; a < k; ++a)
            for (int b = a + 1; b < k; ++b)
                for (int c = b + 1; c < k; ++c)
                    combos.push_back({a, b, c, 0});
    } else if (t == 4) {
        for (int a = 0; a < k; ++a)
            for (int b = a + 1; b < k; ++b)
                for (int c = b + 1; c < k; ++c)
                    for (int d = c + 1; d < k; ++d)
                        combos.push_back({a, b, c, d});
    }
}

static bool verify_matrix_exact(
    const std::vector<uint8_t>& mat, int N, int k, int t, int v, uint64_t& covered, uint64_t& total
) {
    std::vector<std::array<int, 4>> combos;
    enumerate_combos(k, t, combos);
    const uint64_t vt = pow_u64(v, t);
    total = static_cast<uint64_t>(combos.size()) * vt;
    covered = 0;
    std::vector<uint8_t> seen(vt, 0);
    for (const auto& cb : combos) {
        std::fill(seen.begin(), seen.end(), 0);
        uint64_t c_hit = 0;
        for (int r = 0; r < N; ++r) {
            const uint8_t* row = &mat[static_cast<size_t>(r) * k];
            uint64_t code = 0;
            for (int j = 0; j < t; ++j) code = code * v + row[cb[j]];
            if (!seen[code]) {
                seen[code] = 1;
                ++c_hit;
                if (c_hit == vt) break;
            }
        }
        covered += c_hit;
    }
    return covered == total;
}

static void save_ca_json(
    const std::string& path, int N, int t, int k, int v,
    const std::string& method, const std::vector<uint8_t>& mat, double sec
) {
    std::ofstream out(path, std::ios::out | std::ios::trunc);
    out << "{\n";
    out << "  \"N\": " << N << ",\n";
    out << "  \"t\": " << t << ",\n";
    out << "  \"k\": " << k << ",\n";
    out << "  \"v\": " << v << ",\n";
    out << "  \"method\": \"" << method << "\",\n";
    out << "  \"verified\": true,\n";
    out << "  \"sec\": " << std::fixed << std::setprecision(4) << sec << ",\n";
    out << "  \"rows\": [\n";
    for (int r = 0; r < N; ++r) {
        out << "    [";
        for (int c = 0; c < k; ++c) {
            out << static_cast<int>(mat[static_cast<size_t>(r) * k + c]);
            if (c + 1 < k) out << ",";
        }
        out << "]" << (r + 1 < N ? ",\n" : "\n");
    }
    out << "  ]\n}\n";
}

// =========================================================================
// MODE 1: Exact Cyclotomy Generator (Colbourn 2010 Types 1, 2, 3, 3a, 3b, 4, 4a)
// =========================================================================
static bool is_prime(int n) {
    if (n < 2) return false;
    for (int d = 2; d * d <= n; ++d) if (n % d == 0) return false;
    return true;
}

static int find_primitive_root(int q) {
    int phi = q - 1;
    std::vector<int> factors;
    int tmp = phi;
    for (int d = 2; d * d <= tmp; ++d) {
        if (tmp % d == 0) {
            factors.push_back(d);
            while (tmp % d == 0) tmp /= d;
        }
    }
    if (tmp > 1) factors.push_back(tmp);
    for (int g = 2; g < q; ++g) {
        bool ok = true;
        for (int p : factors) {
            int e = phi / p;
            long long res = 1, b = g;
            while (e > 0) {
                if (e & 1) res = (res * b) % q;
                b = (b * b) % q;
                e >>= 1;
            }
            if (res == 1) { ok = false; break; }
        }
        if (ok) return g;
    }
    return -1;
}

static int run_cyclotomy_mode(int t, int v, int q_max, const std::string& out_dir) {
    auto t0 = std::chrono::steady_clock::now();
    std::cout << "CYCLOTOMY_SWEEP t=" << t << " v=" << v << " q_max=" << q_max << "\n";
    int verified_cnt = 0;

    for (int q = v + 1; q <= q_max; ++q) {
        if (!is_prime(q)) continue;
        if ((q - 1) % v != 0) continue;
        int g = find_primitive_root(q);
        if (g < 0) continue;

        std::vector<uint8_t> xstart(q, 0);
        int cur = g;
        for (int i = 1; i <= q - 1; ++i) {
            xstart[cur] = static_cast<uint8_t>(i % v);
            cur = (cur * g) % q;
        }

        // Base q x q circulant matrix A
        auto build_type = [&](const std::string& type, int& N_out, int& k_out) -> std::vector<uint8_t> {
            std::vector<std::vector<uint8_t>> base;
            for (int i = 0; i < q; ++i) {
                std::vector<uint8_t> row(q);
                for (int j = 0; j < q; ++j) row[j] = xstart[(j - i + q) % q];
                base.push_back(std::move(row));
            }
            std::vector<std::vector<uint8_t>> rows;
            if (type == "1") {
                rows = base;
            } else if (type == "2") {
                rows = base;
                for (int s = 1; s < v; ++s) rows.emplace_back(q, static_cast<uint8_t>(s));
            } else if (type == "3" || type == "3a") {
                if (type == "3a") for (auto& r : base) r.push_back(0);
                for (int sh = 0; sh < v; ++sh) {
                    for (const auto& r : base) {
                        std::vector<uint8_t> nr = r;
                        for (auto& x : nr) x = static_cast<uint8_t>((x + sh) % v);
                        rows.push_back(std::move(nr));
                    }
                }
            } else if (type == "4" || type == "4a") {
                base.emplace_back(q, 0);
                if (type == "4a") for (auto& r : base) r.push_back(0);
                for (int sh = 0; sh < v; ++sh) {
                    for (const auto& r : base) {
                        std::vector<uint8_t> nr = r;
                        for (auto& x : nr) x = static_cast<uint8_t>((x + sh) % v);
                        rows.push_back(std::move(nr));
                    }
                }
            }
            N_out = static_cast<int>(rows.size());
            k_out = static_cast<int>(rows[0].size());
            std::vector<uint8_t> flat(static_cast<size_t>(N_out) * k_out);
            for (int r = 0; r < N_out; ++r)
                std::copy(rows[r].begin(), rows[r].end(), &flat[static_cast<size_t>(r) * k_out]);
            return flat;
        };

        const std::vector<std::string> types = {"1", "2", "3a", "3", "4a", "4"};
        int best_N_for_q = INT32_MAX;
        for (const auto& tp : types) {
            int N = 0, k = 0;
            auto mat = build_type(tp, N, k);
            if (N > best_N_for_q) continue; // already found strictly smaller N for this q
            if (k < t || k > 64) continue;
            // Skip if C(k,t) is huge for brute check (> 350k combos)
            uint64_t ncombos = 1;
            for (int i = 0; i < t; ++i) ncombos = ncombos * (k - i) / (i + 1);
            if (ncombos > 350000ULL) continue;

            uint64_t cov = 0, tot = 0;
            if (verify_matrix_exact(mat, N, k, t, v, cov, tot)) {
                ++verified_cnt;
                best_N_for_q = N;
                double sec = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
                std::string fname = out_dir + "\\CA_" + std::to_string(N) + "_" + std::to_string(t) + "_" +
                                    std::to_string(k) + "_" + std::to_string(v) + "_cyc_q" +
                                    std::to_string(q) + "_t" + tp + ".json";
                save_ca_json(fname, N, t, k, v, "cyclotomy_q" + std::to_string(q) + "_type" + tp, mat, sec);
                std::cout << "CYC_VERIFIED CA(" << N << ";" << t << "," << k << "," << v
                          << ") q=" << q << " g=" << g << " type=" << tp
                          << " tuples=" << cov << "/" << tot << " sec=" << std::fixed << std::setprecision(3) << sec << "\n" << std::flush;
                break; // Found smallest N (preferring k=q+1 '3a'/'4a' over '3'/'4') for this q!
            }
        }
    }
    std::cout << "CYCLOTOMY_DONE verified=" << verified_cnt << "\n";
    return 0;
}

// =========================================================================
// MODE 2: Hybrid Group-Action + Free-Row 8-Thread PAWS Tabu Solver
// =========================================================================
static std::vector<uint8_t> solve_stage1_orbits(
    int t, int k, int v, const GroupDef& grp, int m, int const_rows,
    double time_sec, int num_threads, int& best_uncov_out
) {
    const int G = static_cast<int>(grp.perms.size());
    const int vt = static_cast<int>(pow_u64(v, t));
    std::vector<std::array<int, 4>> combos;
    enumerate_combos(k, t, combos);
    const int ncombos = static_cast<int>(combos.size());

    // Build symbol-orbit classes on v^t tuples
    std::vector<int> tuple_to_orb(vt, -1);
    int n_orbs_per_combo = 0;
    std::vector<uint8_t> orb_is_const;
    for (int code = 0; code < vt; ++code) {
        if (tuple_to_orb[code] != -1) continue;
        int oid = n_orbs_per_combo++;
        int tmp = code;
        std::array<uint8_t, 4> dig{};
        for (int j = t - 1; j >= 0; --j) { dig[j] = static_cast<uint8_t>(tmp % v); tmp /= v; }
        bool all_eq = true;
        for (int j = 1; j < t; ++j) if (dig[j] != dig[0]) all_eq = false;
        orb_is_const.push_back(all_eq ? 1 : 0);
        for (const auto& p : grp.perms) {
            int nc = 0;
            for (int j = 0; j < t; ++j) nc = nc * v + p[dig[j]];
            tuple_to_orb[nc] = oid;
        }
    }

    // Check which constant tuples are covered by const_rows (0..const_rows-1)
    std::vector<uint8_t> base_covered(n_orbs_per_combo, 0);
    for (int cr = 0; cr < const_rows && cr < v; ++cr) {
        int code = 0;
        for (int j = 0; j < t; ++j) code = code * v + cr;
        base_covered[tuple_to_orb[code]] = 1;
    }

    // Active orbits per combo (skip ones already covered by constant rows)
    std::vector<int> orb_remap(n_orbs_per_combo, -1);
    int active_orbs = 0;
    for (int o = 0; o < n_orbs_per_combo; ++o) {
        if (!base_covered[o]) orb_remap[o] = active_orbs++;
    }
    std::vector<int> tuple_to_active(vt, -1);
    for (int code = 0; code < vt; ++code) tuple_to_active[code] = orb_remap[tuple_to_orb[code]];

    std::vector<std::vector<int>> col_combos(k);
    for (int ci = 0; ci < ncombos; ++ci)
        for (int j = 0; j < t; ++j) col_combos[combos[ci][j]].push_back(ci);

    const int total_slots = ncombos * active_orbs;
    std::atomic<bool> found_zero{false};
    std::mutex best_mtx;
    int global_best_uncov = total_slots + 1;
    std::vector<uint8_t> global_best_starters(static_cast<size_t>(m) * k, 0);
    auto t0 = std::chrono::steady_clock::now();

    auto worker = [&](int tid) {
        XorShift64 rng(0x91e10da5c79e7b1dULL ^ (static_cast<uint64_t>(tid + 1) * 0xbf58476d1ce4e5b9ULL));
        std::vector<uint8_t> S(static_cast<size_t>(m) * k);
        for (auto& x : S) x = static_cast<uint8_t>(rng.next_u32(v));

        std::vector<uint16_t> cnt(total_slots, 0);
        std::vector<uint16_t> wgt(total_slots, 1);
        std::vector<int> uncov_list;
        std::vector<int> uncov_pos(total_slots, -1);
        uncov_list.reserve(total_slots);

        auto add_uncov = [&](int id) {
            if (uncov_pos[id] == -1) {
                uncov_pos[id] = static_cast<int>(uncov_list.size());
                uncov_list.push_back(id);
            }
        };
        auto rem_uncov = [&](int id) {
            int pos = uncov_pos[id];
            if (pos != -1) {
                int last = uncov_list.back();
                uncov_list[pos] = last;
                uncov_pos[last] = pos;
                uncov_list.pop_back();
                uncov_pos[id] = -1;
            }
        };

        auto row_combo_slot = [&](int r, int ci) -> int {
            const uint8_t* row = &S[static_cast<size_t>(r) * k];
            int code = 0;
            for (int j = 0; j < t; ++j) code = code * v + row[combos[ci][j]];
            int ao = tuple_to_active[code];
            return (ao < 0) ? -1 : (ci * active_orbs + ao);
        };

        for (int r = 0; r < m; ++r) {
            for (int ci = 0; ci < ncombos; ++ci) {
                int s = row_combo_slot(r, ci);
                if (s >= 0) ++cnt[s];
            }
        }
        for (int s = 0; s < total_slots; ++s) if (cnt[s] == 0) add_uncov(s);

        std::vector<uint32_t> tabu(static_cast<size_t>(m) * k * v, 0);
        int local_best = static_cast<int>(uncov_list.size());
        std::vector<uint8_t> local_best_S = S;

        uint32_t iter = 0;
        const uint32_t tabu_ten = std::max(5, (m * k) / 9);
        while (!found_zero.load(std::memory_order_relaxed)) {
            if ((iter & 255u) == 0) {
                double el = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
                if (el >= time_sec) break;
            }
            if (uncov_list.empty()) {
                local_best = 0;
                local_best_S = S;
                found_zero.store(true, std::memory_order_relaxed);
                break;
            }
            ++iter;
            int pick_slot = uncov_list[rng.next_u32(static_cast<uint32_t>(uncov_list.size()))];
            int ci0 = pick_slot / active_orbs;
            int target_ao = pick_slot % active_orbs;
            const auto& cb0 = combos[ci0];

            int best_r = -1, best_c = -1, best_val = -1;
            int64_t best_wdelta = INT64_MAX;
            int best_udelta = INT32_MAX;
            int ties = 0;

            for (int r = 0; r < m; ++r) {
                const uint8_t* row = &S[static_cast<size_t>(r) * k];
                for (int j = 0; j < t; ++j) {
                    int c = cb0[j];
                    uint8_t old_v = row[c];
                    for (uint8_t nv = 0; nv < v; ++nv) {
                        if (nv == old_v) continue;
                        // Quick check: does (r, c -> nv) actually cover pick_slot?
                        int code0 = 0;
                        for (int jj = 0; jj < t; ++jj)
                            code0 = code0 * v + (jj == j ? nv : row[cb0[jj]]);
                        if (tuple_to_active[code0] != target_ao) continue;

                        int64_t wd = 0;
                        int ud = 0;
                        for (int ci : col_combos[c]) {
                            const auto& cb = combos[ci];
                            int oc = 0, nc = 0;
                            for (int jj = 0; jj < t; ++jj) {
                                uint8_t val = row[cb[jj]];
                                oc = oc * v + val;
                                nc = nc * v + (cb[jj] == c ? nv : val);
                            }
                            int os = tuple_to_active[oc];
                            int ns = tuple_to_active[nc];
                            if (os == ns) continue;
                            if (os >= 0) {
                                int id = ci * active_orbs + os;
                                if (cnt[id] == 1) { wd += wgt[id]; ud += 1; }
                            }
                            if (ns >= 0) {
                                int id = ci * active_orbs + ns;
                                if (cnt[id] == 0) { wd -= wgt[id]; ud -= 1; }
                            }
                        }

                        bool is_tabu = tabu[(static_cast<size_t>(r) * k + c) * v + nv] > iter;
                        if (is_tabu && static_cast<int>(uncov_list.size()) + ud >= local_best) continue;

                        if (wd < best_wdelta || (wd == best_wdelta && ud < best_udelta)) {
                            best_wdelta = wd; best_udelta = ud;
                            best_r = r; best_c = c; best_val = nv; ties = 1;
                        } else if (wd == best_wdelta && ud == best_udelta) {
                            if (rng.next_u32(++ties) == 0) { best_r = r; best_c = c; best_val = nv; }
                        }
                    }
                }
            }

            if (best_r < 0) {
                // Random perturbation on one column of cb0
                best_r = rng.next_u32(m);
                best_c = cb0[rng.next_u32(t)];
                uint8_t ov = S[static_cast<size_t>(best_r) * k + best_c];
                best_val = (ov + 1 + rng.next_u32(v - 1)) % v;
            }

            // Apply move
            uint8_t ov = S[static_cast<size_t>(best_r) * k + best_c];
            for (int ci : col_combos[best_c]) {
                int os = row_combo_slot(best_r, ci);
                if (os >= 0) {
                    if (--cnt[os] == 0) add_uncov(os);
                }
            }
            S[static_cast<size_t>(best_r) * k + best_c] = static_cast<uint8_t>(best_val);
            for (int ci : col_combos[best_c]) {
                int ns = row_combo_slot(best_r, ci);
                if (ns >= 0) {
                    if (cnt[ns]++ == 0) rem_uncov(ns);
                }
            }
            tabu[(static_cast<size_t>(best_r) * k + best_c) * v + ov] = iter + tabu_ten + rng.next_u32(4);

            if (static_cast<int>(uncov_list.size()) < local_best) {
                local_best = static_cast<int>(uncov_list.size());
                local_best_S = S;
            }

            // Capped PAWS weight bump on stall
            if ((iter & 255u) == 0 && !uncov_list.empty()) {
                bool need_halve = false;
                for (int id : uncov_list) {
                    if (wgt[id] < 32) ++wgt[id];
                    if (wgt[id] >= 32) need_halve = true;
                }
                if (need_halve) {
                    for (auto& w : wgt) w = std::max<uint16_t>(1, w >> 1);
                }
            }
        }

        std::lock_guard<std::mutex> lk(best_mtx);
        if (local_best < global_best_uncov) {
            global_best_uncov = local_best;
            global_best_starters = local_best_S;
        }
    };

    std::vector<std::thread> ths;
    for (int i = 0; i < num_threads; ++i) ths.emplace_back(worker, i);
    for (auto& th : ths) th.join();

    best_uncov_out = global_best_uncov;

    // Expand best orbit core to full matrix of (const_rows + m * G) rows
    int core_N = const_rows + m * G;
    std::vector<uint8_t> expanded(static_cast<size_t>(core_N) * k);
    int r_out = 0;
    for (int cr = 0; cr < const_rows; ++cr) {
        for (int c = 0; c < k; ++c) expanded[static_cast<size_t>(r_out) * k + c] = static_cast<uint8_t>(cr % v);
        ++r_out;
    }
    for (int r = 0; r < m; ++r) {
        for (const auto& p : grp.perms) {
            for (int c = 0; c < k; ++c) {
                expanded[static_cast<size_t>(r_out) * k + c] = p[global_best_starters[static_cast<size_t>(r) * k + c]];
            }
            ++r_out;
        }
    }
    return expanded;
}

// Stage 2: Full-matrix 8-thread Tabu + Exact Joint-Delta 2-Cell Repair + Capped PAWS
static bool solve_stage2_full(
    const std::vector<uint8_t>& seed_mat, int core_N, int free_rows, int t, int k, int v,
    double time_sec, int num_threads, std::vector<uint8_t>& out_mat, int& best_uncov_out, uint64_t& two_cell_out
) {
    const int N = core_N + free_rows;
    const int vt = static_cast<int>(pow_u64(v, t));
    std::vector<std::array<int, 4>> combos;
    enumerate_combos(k, t, combos);
    const int ncombos = static_cast<int>(combos.size());
    const int total_slots = ncombos * vt;

    std::vector<std::vector<int>> col_combos(k);
    for (int ci = 0; ci < ncombos; ++ci)
        for (int j = 0; j < t; ++j) col_combos[combos[ci][j]].push_back(ci);

    std::atomic<bool> found_zero{false};
    std::atomic<uint64_t> total_two_cell{0};
    std::mutex best_mtx;
    int global_best = total_slots + 1;
    std::vector<uint8_t> global_mat;
    auto t0 = std::chrono::steady_clock::now();

    auto worker = [&](int tid) {
        XorShift64 rng(0x517cc1b727220a95ULL ^ (static_cast<uint64_t>(tid + 1) * 0x94d049bb133111ebULL));
        std::vector<uint8_t> M(static_cast<size_t>(N) * k);
        std::copy(seed_mat.begin(), seed_mat.end(), M.begin());
        for (int r = core_N; r < N; ++r)
            for (int c = 0; c < k; ++c) M[static_cast<size_t>(r) * k + c] = static_cast<uint8_t>(rng.next_u32(v));

        // Slight diversity on threads >= 2
        if (tid >= 2 && free_rows == 0) {
            for (int p = 0; p < std::max(1, tid); ++p) {
                int rr = rng.next_u32(N), cc = rng.next_u32(k);
                M[static_cast<size_t>(rr) * k + cc] = static_cast<uint8_t>(rng.next_u32(v));
            }
        }

        std::vector<uint16_t> cnt(total_slots, 0);
        std::vector<uint16_t> wgt(total_slots, 1);
        std::vector<int> uncov_list;
        std::vector<int> uncov_pos(total_slots, -1);
        uncov_list.reserve(total_slots);

        auto add_uncov = [&](int id) {
            if (uncov_pos[id] == -1) {
                uncov_pos[id] = static_cast<int>(uncov_list.size());
                uncov_list.push_back(id);
            }
        };
        auto rem_uncov = [&](int id) {
            int pos = uncov_pos[id];
            if (pos != -1) {
                int last = uncov_list.back();
                uncov_list[pos] = last;
                uncov_pos[last] = pos;
                uncov_list.pop_back();
                uncov_pos[id] = -1;
            }
        };

        auto row_slot = [&](int r, int ci) -> int {
            const uint8_t* row = &M[static_cast<size_t>(r) * k];
            int code = 0;
            for (int j = 0; j < t; ++j) code = code * v + row[combos[ci][j]];
            return ci * vt + code;
        };

        auto apply_cell = [&](int r, int c, uint8_t nv) {
            if (M[static_cast<size_t>(r) * k + c] == nv) return;
            for (int ci : col_combos[c]) {
                int os = row_slot(r, ci);
                if (--cnt[os] == 0) add_uncov(os);
            }
            M[static_cast<size_t>(r) * k + c] = nv;
            for (int ci : col_combos[c]) {
                int ns = row_slot(r, ci);
                if (cnt[ns]++ == 0) rem_uncov(ns);
            }
        };

        for (int r = 0; r < N; ++r)
            for (int ci = 0; ci < ncombos; ++ci) ++cnt[row_slot(r, ci)];
        for (int s = 0; s < total_slots; ++s) if (cnt[s] == 0) add_uncov(s);

        // Greedy initialize free rows to immediately cover uncovered tuples
        for (int r = core_N; r < N && !uncov_list.empty(); ++r) {
            int pick = uncov_list[rng.next_u32(static_cast<uint32_t>(uncov_list.size()))];
            int ci0 = pick / vt;
            int code0 = pick % vt;
            std::array<uint8_t, 4> dig{};
            int tmp = code0;
            for (int j = t - 1; j >= 0; --j) { dig[j] = static_cast<uint8_t>(tmp % v); tmp /= v; }
            for (int j = 0; j < t; ++j) apply_cell(r, combos[ci0][j], dig[j]);
        }

        std::vector<uint32_t> tabu(static_cast<size_t>(N) * k * v, 0);
        int local_best = static_cast<int>(uncov_list.size());
        std::vector<uint8_t> local_mat = M;
        const uint32_t tabu_ten = std::max(6, (N * k) / 14);
        uint32_t iter = 0;

        while (!found_zero.load(std::memory_order_relaxed)) {
            if ((iter & 255u) == 0) {
                double el = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
                if (el >= time_sec) break;
            }
            if (uncov_list.empty()) {
                local_best = 0;
                local_mat = M;
                found_zero.store(true, std::memory_order_relaxed);
                break;
            }
            ++iter;
            int pick = uncov_list[rng.next_u32(static_cast<uint32_t>(uncov_list.size()))];
            int ci0 = pick / vt;
            int code0 = pick % vt;
            const auto& cb0 = combos[ci0];
            std::array<uint8_t, 4> tgt{};
            int tmp = code0;
            for (int j = t - 1; j >= 0; --j) { tgt[j] = static_cast<uint8_t>(tmp % v); tmp /= v; }

            // Exact joint-delta 2-cell compound repair whenever uncov <= 20!
            bool did_two_cell = false;
            if (static_cast<int>(uncov_list.size()) <= 20) {
                int b2_r = -1, b2_c1 = -1, b2_c2 = -1;
                uint8_t b2_v1 = 0, b2_v2 = 0;
                int cur_u = static_cast<int>(uncov_list.size());
                int best_u = cur_u; // only accept strictly improving 2-cell move!
                for (int r = 0; r < N; ++r) {
                    const uint8_t* row = &M[static_cast<size_t>(r) * k];
                    int diff_cnt = 0;
                    int d_idx[4];
                    for (int j = 0; j < t; ++j) if (row[cb0[j]] != tgt[j]) d_idx[diff_cnt++] = j;
                    if (diff_cnt != 2) continue;
                    int c1 = cb0[d_idx[0]], c2 = cb0[d_idx[1]];
                    uint8_t ov1 = row[c1], ov2 = row[c2];
                    uint8_t nv1 = tgt[d_idx[0]], nv2 = tgt[d_idx[1]];
                    apply_cell(r, c1, nv1);
                    apply_cell(r, c2, nv2);
                    int nu = static_cast<int>(uncov_list.size());
                    if (nu < best_u) {
                        best_u = nu;
                        b2_r = r; b2_c1 = c1; b2_c2 = c2; b2_v1 = nv1; b2_v2 = nv2;
                    }
                    apply_cell(r, c2, ov2);
                    apply_cell(r, c1, ov1);
                    if (best_u == 0) break;
                }
                if (b2_r >= 0) {
                    uint8_t ov1 = M[static_cast<size_t>(b2_r) * k + b2_c1];
                    uint8_t ov2 = M[static_cast<size_t>(b2_r) * k + b2_c2];
                    apply_cell(b2_r, b2_c1, b2_v1);
                    apply_cell(b2_r, b2_c2, b2_v2);
                    tabu[(static_cast<size_t>(b2_r) * k + b2_c1) * v + ov1] = iter + tabu_ten;
                    tabu[(static_cast<size_t>(b2_r) * k + b2_c2) * v + ov2] = iter + tabu_ten;
                    total_two_cell.fetch_add(1, std::memory_order_relaxed);
                    did_two_cell = true;
                }
            }

            if (!did_two_cell) {
                int best_r = -1, best_c = -1;
                uint8_t best_nv = 0;
                int64_t best_wd = INT64_MAX;
                int best_ud = INT32_MAX;
                int ties = 0;

                // Focus on rows differing from target tuple in 1 position (and 2 if none in 1)
                int min_diff = t + 1;
                for (int r = 0; r < N; ++r) {
                    const uint8_t* row = &M[static_cast<size_t>(r) * k];
                    int d = 0;
                    for (int j = 0; j < t; ++j) if (row[cb0[j]] != tgt[j]) ++d;
                    if (d > 0 && d < min_diff) min_diff = d;
                }
                int max_d = std::min(t, min_diff);

                for (int r = 0; r < N; ++r) {
                    const uint8_t* row = &M[static_cast<size_t>(r) * k];
                    int d = 0;
                    for (int j = 0; j < t; ++j) if (row[cb0[j]] != tgt[j]) ++d;
                    if (d != max_d) continue;
                    for (int j = 0; j < t; ++j) {
                        int c = cb0[j];
                        if (row[c] == tgt[j]) continue;
                        uint8_t nv = tgt[j];
                        int64_t wd = 0;
                        int ud = 0;
                        for (int ci : col_combos[c]) {
                            const auto& cb = combos[ci];
                            int oc = 0, nc = 0;
                            for (int jj = 0; jj < t; ++jj) {
                                uint8_t val = row[cb[jj]];
                                oc = oc * v + val;
                                nc = nc * v + (cb[jj] == c ? nv : val);
                            }
                            int os = ci * vt + oc;
                            int ns = ci * vt + nc;
                            if (cnt[os] == 1) { wd += wgt[os]; ud += 1; }
                            if (cnt[ns] == 0) { wd -= wgt[ns]; ud -= 1; }
                        }
                        bool is_tabu = tabu[(static_cast<size_t>(r) * k + c) * v + nv] > iter;
                        if (is_tabu && static_cast<int>(uncov_list.size()) + ud >= local_best) continue;
                        if (wd < best_wd || (wd == best_wd && ud < best_ud)) {
                            best_wd = wd; best_ud = ud; best_r = r; best_c = c; best_nv = nv; ties = 1;
                        } else if (wd == best_wd && ud == best_ud) {
                            if (rng.next_u32(++ties) == 0) { best_r = r; best_c = c; best_nv = nv; }
                        }
                    }
                }

                if (best_r < 0) {
                    best_r = rng.next_u32(N);
                    int j = rng.next_u32(t);
                    best_c = cb0[j];
                    best_nv = tgt[j];
                }
                uint8_t ov = M[static_cast<size_t>(best_r) * k + best_c];
                apply_cell(best_r, best_c, best_nv);
                tabu[(static_cast<size_t>(best_r) * k + best_c) * v + ov] = iter + tabu_ten + rng.next_u32(5);
            }

            if (static_cast<int>(uncov_list.size()) < local_best) {
                local_best = static_cast<int>(uncov_list.size());
                local_mat = M;
            }
            if ((iter & 255u) == 0 && !uncov_list.empty()) {
                bool need_halve = false;
                for (int id : uncov_list) {
                    if (wgt[id] < 32) ++wgt[id];
                    if (wgt[id] >= 32) need_halve = true;
                }
                if (need_halve) {
                    for (auto& w : wgt) w = std::max<uint16_t>(1, w >> 1);
                }
            }
        }

        std::lock_guard<std::mutex> lk(best_mtx);
        if (local_best < global_best) {
            global_best = local_best;
            global_mat = local_mat;
        }
    };

    std::vector<std::thread> ths;
    for (int i = 0; i < num_threads; ++i) ths.emplace_back(worker, i);
    for (auto& th : ths) th.join();

    best_uncov_out = global_best;
    two_cell_out = total_two_cell.load();
    out_mat = std::move(global_mat);
    return global_best == 0;
}

int main(int argc, char** argv) {
#ifdef _WIN32
    SetPriorityClass(GetCurrentProcess(), BELOW_NORMAL_PRIORITY_CLASS);
#endif
    if (argc < 2) {
        std::cerr << "Usage:\n"
                  << "  syndicate_ca_v5.exe cyclotomy <t> <v> <q_max> <out_dir>\n"
                  << "  syndicate_ca_v5.exe hybrid <t> <k> <v> <group> <m> <const_rows> <free_rows> <s1_sec> <s2_sec> <threads> <out_json>\n"
                  << "  syndicate_ca_v5.exe prune <in_json> <drop_rows> <sec> <threads> <out_json>\n"
                  << "  syndicate_ca_v5.exe repair <in_json> <add_free_rows> <sec> <threads> <out_json>\n";
        return 64;
    }
    std::string mode = argv[1];
    if (mode == "cyclotomy") {
        if (argc < 6) return 64;
        return run_cyclotomy_mode(std::stoi(argv[2]), std::stoi(argv[3]), std::stoi(argv[4]), argv[5]);
    }
    if (mode == "repair") {
        if (argc < 7) return 64;
        std::string in_path = argv[2];
        int add_free = std::stoi(argv[3]);
        double sec_lim = std::stod(argv[4]);
        int threads = std::stoi(argv[5]);
        std::string out_json = argv[6];

        std::ifstream inf(in_path);
        if (!inf) { std::cerr << "Cannot open " << in_path << "\n"; return 2; }
        std::string txt((std::istreambuf_iterator<char>(inf)), std::istreambuf_iterator<char>());
        auto get_int = [&](const std::string& key) -> int {
            size_t p = txt.find("\"" + key + "\"");
            if (p == std::string::npos) return -1;
            p = txt.find(':', p);
            return std::stoi(txt.substr(p + 1));
        };
        int N0 = get_int("N"), t = get_int("t"), k = get_int("k"), v = get_int("v");
        size_t rp = txt.find("\"rows\"");
        if (rp == std::string::npos) rp = txt.find("\"matrix\"");
        if (N0 <= 0 || t < 3 || k < t || v < 2 || rp == std::string::npos) {
            std::cerr << "Invalid input JSON\n"; return 2;
        }
        std::vector<uint8_t> mat0;
        mat0.reserve(static_cast<size_t>(N0) * k);
        size_t p = txt.find('[', rp);
        if (p != std::string::npos) ++p;
        int depth = 0;
        for (; p < txt.size(); ++p) {
            char ch = txt[p];
            if (ch == '[') ++depth;
            else if (ch == ']') { if (depth == 0) break; --depth; }
            else if (depth == 1 && ch >= '0' && ch <= '9') {
                mat0.push_back(static_cast<uint8_t>(ch - '0'));
            }
        }
        if (static_cast<int>(mat0.size()) != N0 * k) {
            std::cerr << "Parsed " << mat0.size() << " cells != " << (N0 * k) << "\n";
            return 2;
        }
        auto t0 = std::chrono::steady_clock::now();
        std::vector<uint8_t> repaired;
        int u = 0;
        uint64_t tc = 0;
        bool ok = solve_stage2_full(mat0, N0, add_free, t, k, v, sec_lim, threads, repaired, u, tc);
        double sec = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
        int total_N = N0 + add_free;
        if (!ok) {
            std::cout << "REPAIR_MISS CA(" << total_N << ";" << t << "," << k << "," << v
                      << ") from=" << N0 << " add=" << add_free << " uncov=" << u
                      << " two_cell=" << tc << " sec=" << std::fixed << std::setprecision(3) << sec << "\n";
            return 1;
        }
        uint64_t cov = 0, tot = 0;
        if (!verify_matrix_exact(repaired, total_N, k, t, v, cov, tot)) return 3;
        std::string meth = "cphf_3stage_repair_N" + std::to_string(N0) + "_plus" + std::to_string(add_free);
        save_ca_json(out_json, total_N, t, k, v, meth, repaired, sec);
        std::cout << "REPAIR_PASS CA(" << total_N << ";" << t << "," << k << "," << v
                  << ") from=" << N0 << " add=" << add_free << " two_cell=" << tc
                  << " tuples=" << cov << "/" << tot << " sec=" << std::fixed << std::setprecision(3) << sec << "\n";
        return 0;
    }
    if (mode == "prune") {
        if (argc < 7) return 64;
        std::string in_path = argv[2];
        int drop_rows = std::stoi(argv[3]);
        double sec_lim = std::stod(argv[4]);
        int threads = std::stoi(argv[5]);
        std::string out_json = argv[6];

        // Minimal robust parser for our own saved CA JSON
        std::ifstream inf(in_path);
        if (!inf) { std::cerr << "Cannot open " << in_path << "\n"; return 2; }
        std::string txt((std::istreambuf_iterator<char>(inf)), std::istreambuf_iterator<char>());
        auto get_int = [&](const std::string& key) -> int {
            size_t p = txt.find("\"" + key + "\"");
            if (p == std::string::npos) return -1;
            p = txt.find(':', p);
            return std::stoi(txt.substr(p + 1));
        };
        int N0 = get_int("N"), t = get_int("t"), k = get_int("k"), v = get_int("v");
        size_t rp = txt.find("\"rows\"");
        if (rp == std::string::npos) rp = txt.find("\"matrix\"");
        if (N0 <= drop_rows || t < 3 || k < t || v < 2 || rp == std::string::npos) {
            std::cerr << "Invalid input JSON\n"; return 2;
        }
        std::vector<uint8_t> mat0;
        mat0.reserve(static_cast<size_t>(N0) * k);
        size_t p = txt.find('[', rp);
        if (p != std::string::npos) ++p;
        int depth = 0;
        for (; p < txt.size(); ++p) {
            char ch = txt[p];
            if (ch == '[') ++depth;
            else if (ch == ']') { if (depth == 0) break; --depth; }
            else if (depth == 1 && ch >= '0' && ch <= '9') {
                mat0.push_back(static_cast<uint8_t>(ch - '0'));
            }
        }
        if (static_cast<int>(mat0.size()) != N0 * k) {
            std::cerr << "Parsed " << mat0.size() << " cells != " << (N0 * k) << "\n";
            return 2;
        }

        auto t0 = std::chrono::steady_clock::now();
        // Iteratively remove 1 row at a time choosing minimum-damage row!
        std::vector<uint8_t> cur = std::move(mat0);
        int curN = N0;
        std::vector<std::array<int, 4>> combos;
        enumerate_combos(k, t, combos);
        const int vt = static_cast<int>(pow_u64(v, t));
        const int ncombos = static_cast<int>(combos.size());

        for (int step = 0; step < drop_rows; ++step) {
            // Count tuple multiplicities
            std::vector<uint16_t> cnt(static_cast<size_t>(ncombos) * vt, 0);
            for (int r = 0; r < curN; ++r) {
                const uint8_t* row = &cur[static_cast<size_t>(r) * k];
                for (int ci = 0; ci < ncombos; ++ci) {
                    int code = 0;
                    for (int j = 0; j < t; ++j) code = code * v + row[combos[ci][j]];
                    ++cnt[static_cast<size_t>(ci) * vt + code];
                }
            }
            std::vector<std::pair<int, int>> row_dmg;
            row_dmg.reserve(curN);
            for (int r = 0; r < curN; ++r) {
                const uint8_t* row = &cur[static_cast<size_t>(r) * k];
                int dmg = 0;
                for (int ci = 0; ci < ncombos; ++ci) {
                    int code = 0;
                    for (int j = 0; j < t; ++j) code = code * v + row[combos[ci][j]];
                    if (cnt[static_cast<size_t>(ci) * vt + code] == 1) ++dmg;
                }
                row_dmg.emplace_back(dmg, r);
            }
            std::sort(row_dmg.begin(), row_dmg.end());

            const int max_tries = std::min(6, curN);
            const double step_budget = sec_lim / std::max(1, drop_rows);
            std::vector<uint8_t> repaired;
            int best_u = INT32_MAX;
            uint64_t tc = 0;
            bool ok = false;
            int used_rank = 0;

            for (int rk = 0; rk < max_tries; ++rk) {
                int drop_r = row_dmg[rk].second;
                std::vector<uint8_t> nxt;
                nxt.reserve(static_cast<size_t>(curN - 1) * k);
                for (int r = 0; r < curN; ++r) {
                    if (r == drop_r) continue;
                    nxt.insert(nxt.end(), &cur[static_cast<size_t>(r) * k], &cur[static_cast<size_t>(r + 1) * k]);
                }
                std::vector<uint8_t> cand_rep;
                int u = 0;
                uint64_t tc_try = 0;
                double try_sec = (rk == 0) ? (step_budget * 0.45) : (step_budget * 0.25);
                if (solve_stage2_full(nxt, curN - 1, 0, t, k, v, std::max(1.5, try_sec), threads, cand_rep, u, tc_try)) {
                    repaired = std::move(cand_rep);
                    tc = tc_try;
                    ok = true;
                    used_rank = rk;
                    break;
                }
                if (u < best_u) best_u = u;
                tc += tc_try;
            }
            if (!ok) {
                double sec = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
                std::cout << "PRUNE6_STOP CA(" << (curN - 1) << ";" << t << "," << k << "," << v
                          << ") best_uncov=" << best_u << " tried=" << max_tries << " two_cell=" << tc
                          << " sec=" << std::fixed << std::setprecision(3) << sec << "\n";
                if (step > 0) return 0;
                return 1;
            }
            --curN;
            cur = std::move(repaired);
            uint64_t cov = 0, tot = 0;
            if (!verify_matrix_exact(cur, curN, k, t, v, cov, tot)) return 3;
            double sec = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
            std::string meth = "pruned_v6_from_N" + std::to_string(N0) + "_to_N" + std::to_string(curN);
            save_ca_json(out_json, curN, t, k, v, meth, cur, sec);
            std::cout << "PRUNE6_PASS CA(" << curN << ";" << t << "," << k << "," << v
                      << ") from=" << N0 << " rank=" << used_rank << " two_cell=" << tc
                      << " tuples=" << cov << "/" << tot
                      << " sec=" << std::fixed << std::setprecision(3) << sec << "\n" << std::flush;
        }
        return 0;
    }
    if (mode == "hybrid") {
        if (argc < 13) return 64;
        int t = std::stoi(argv[2]);
        int k = std::stoi(argv[3]);
        int v = std::stoi(argv[4]);
        std::string gname = argv[5];
        int m = std::stoi(argv[6]);
        int const_rows = std::stoi(argv[7]);
        int free_rows = std::stoi(argv[8]);
        double s1_sec = std::stod(argv[9]);
        double s2_sec = std::stod(argv[10]);
        int threads = std::stoi(argv[11]);
        std::string out_json = argv[12];

        auto t0 = std::chrono::steady_clock::now();
        GroupDef grp = make_group(gname, v);
        if (grp.perms.empty()) {
            std::cerr << "Unknown group " << gname << " for v=" << v << "\n";
            return 2;
        }
        int core_N = const_rows + m * static_cast<int>(grp.perms.size());
        int total_N = core_N + free_rows;

        int s1_uncov = 0;
        std::vector<uint8_t> core_mat = solve_stage1_orbits(t, k, v, grp, m, const_rows, s1_sec, threads, s1_uncov);

        std::vector<uint8_t> final_mat;
        int s2_uncov = 0;
        uint64_t two_cell = 0;
        bool solved = false;
        if (s1_uncov == 0 && free_rows == 0) {
            final_mat = std::move(core_mat);
            solved = true;
        } else {
            solved = solve_stage2_full(core_mat, core_N, free_rows, t, k, v, s2_sec, threads, final_mat, s2_uncov, two_cell);
        }

        double sec = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
        if (solved) {
            uint64_t cov = 0, tot = 0;
            bool ok = verify_matrix_exact(final_mat, total_N, k, t, v, cov, tot);
            if (!ok) {
                std::cerr << "VERIFY_MISMATCH cov=" << cov << "/" << tot << "\n";
                return 3;
            }
            std::string meth = "hybrid_" + gname + "_m" + std::to_string(m) + "_c" + std::to_string(const_rows) + "_f" + std::to_string(free_rows);
            save_ca_json(out_json, total_N, t, k, v, meth, final_mat, sec);
            std::cout << "HYBRID5_PASS CA(" << total_N << ";" << t << "," << k << "," << v
                      << ") grp=" << gname << " m=" << m << " const=" << const_rows << " free=" << free_rows
                      << " s1_orb_uncov=" << s1_uncov << " two_cell=" << two_cell
                      << " tuples=" << cov << "/" << tot << " sec=" << std::fixed << std::setprecision(3) << sec << "\n";
            return 0;
        } else {
            std::cout << "HYBRID5_MISS CA(" << total_N << ";" << t << "," << k << "," << v
                      << ") grp=" << gname << " m=" << m << " const=" << const_rows << " free=" << free_rows
                      << " s1_orb_uncov=" << s1_uncov << " s2_uncov=" << s2_uncov << " two_cell=" << two_cell
                      << " sec=" << std::fixed << std::setprecision(3) << sec << "\n";
            return 1;
        }
    }
    return 64;
}
