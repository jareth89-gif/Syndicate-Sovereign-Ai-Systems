// Copyright (c) 2026 Anthony — Syndicate Sovereign AI Systems (S.S.A.). All Rights Reserved.
// Software Track v4: Configurable Group-Action (S3, Z3, AGL14, GF4, Z4, AGL15, Z5, S2) Covering Array Solver
// Adds finer-step subgroups (Z3 -> N=39,42,45; GF4/Z4 -> N=76,80,84,88; S2 -> N=2m for t=4 binary),
// exact 2-cell compound orbit moves (apply-score-undo, zero shared-tuple double-count),
// and capped PAWS dynamic orbit weighting across 8 threads.
// Usage: syndicate_ca_group_v4.exe t k v m include_const group_name secs seed out_json [threads]

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <memory>
#include <numeric>
#include <random>
#include <stdexcept>
#include <string>
#include <thread>
#include <utility>
#include <vector>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

using Clock = std::chrono::steady_clock;

struct PermGroup {
    int v;
    std::vector<std::vector<uint8_t>> perms;
    std::string name;
    bool is_transitive = true;
};

static PermGroup build_group(int v, const std::string& gname) {
    PermGroup G;
    G.v = v;
    if (gname == "S3" || (gname == "auto" && v == 3)) {
        G.name = "S3";
        std::vector<uint8_t> p = {0, 1, 2};
        do { G.perms.push_back(p); } while (std::next_permutation(p.begin(), p.end()));
    } else if (gname == "Z3") {
        G.name = "Z3";
        for (int b = 0; b < 3; ++b) G.perms.push_back({(uint8_t)b, (uint8_t)((1 + b) % 3), (uint8_t)((2 + b) % 3)});
    } else if (gname == "AGL14" || (gname == "auto" && v == 4)) {
        G.name = "AGL(1,4)";
        int m4[4][4] = {{0,0,0,0},{0,1,2,3},{0,2,3,1},{0,3,1,2}};
        for (int a = 1; a < 4; ++a)
            for (int b = 0; b < 4; ++b) {
                std::vector<uint8_t> p(4);
                for (int x = 0; x < 4; ++x) p[x] = (uint8_t)(m4[a][x] ^ b);
                G.perms.push_back(std::move(p));
            }
    } else if (gname == "GF4" || gname == "V4") {
        G.name = "GF4+";
        for (int b = 0; b < 4; ++b)
            G.perms.push_back({(uint8_t)(0 ^ b), (uint8_t)(1 ^ b), (uint8_t)(2 ^ b), (uint8_t)(3 ^ b)});
    } else if (gname == "Z4") {
        G.name = "Z4";
        for (int b = 0; b < 4; ++b)
            G.perms.push_back({(uint8_t)b, (uint8_t)((1 + b) % 4), (uint8_t)((2 + b) % 4), (uint8_t)((3 + b) % 4)});
    } else if (gname == "S4") {
        G.name = "S4";
        std::vector<uint8_t> p = {0, 1, 2, 3};
        do { G.perms.push_back(p); } while (std::next_permutation(p.begin(), p.end()));
    } else if (gname == "AGL15" || (gname == "auto" && v == 5)) {
        G.name = "AGL(1,5)";
        for (int a = 1; a < 5; ++a)
            for (int b = 0; b < 5; ++b) {
                std::vector<uint8_t> p(5);
                for (int x = 0; x < 5; ++x) p[x] = (uint8_t)((a * x + b) % 5);
                G.perms.push_back(std::move(p));
            }
    } else if (gname == "Z5") {
        G.name = "Z5";
        for (int b = 0; b < 5; ++b) {
            std::vector<uint8_t> p(5);
            for (int x = 0; x < 5; ++x) p[x] = (uint8_t)((x + b) % 5);
            G.perms.push_back(std::move(p));
        }
    } else if (gname == "S2" || gname == "Z2" || (gname == "auto" && v == 2)) {
        G.name = "S2";
        G.perms = {{0, 1}, {1, 0}};
    } else {
        G.name = "Zv";
        for (int b = 0; b < v; ++b) {
            std::vector<uint8_t> p(v);
            for (int x = 0; x < v; ++x) p[x] = (uint8_t)((x + b) % v);
            G.perms.push_back(std::move(p));
        }
    }
    return G;
}

struct GroupCASolverV4 {
    int t, k, v, m;
    bool include_const;
    double seconds;
    uint64_t seed;
    const PermGroup& G;
    std::mt19937_64 rng;

    int vt = 1;
    std::vector<int> pow_v;
    int num_orbits = 0;
    std::vector<int> code_to_orbit;
    std::vector<bool> orbit_is_const;
    std::vector<std::vector<int>> combos;
    std::vector<std::vector<int>> col_combos;
    std::vector<std::vector<int>> col_pos;

    std::vector<uint8_t> S;
    std::vector<uint16_t> orb_count;
    std::vector<uint16_t> orb_w;
    std::vector<int> uncov_list;
    std::vector<int> uncov_pos;
    std::vector<uint64_t> tabu_until;
    int64_t total_w = 0;
    uint16_t max_w = 1;

    std::vector<uint8_t> best_S;
    int best_uncov = 0;
    uint64_t iterations = 0;
    uint64_t two_cell_accepts = 0;
    double elapsed = 0.0;

    GroupCASolverV4(int t_, int k_, int v_, int m_, bool inc_c, double secs_, uint64_t seed_, const PermGroup& G_)
        : t(t_), k(k_), v(v_), m(m_), include_const(inc_c), seconds(secs_), seed(seed_), G(G_), rng(seed_) {
        pow_v.resize(t, 1);
        for (int i = t - 2; i >= 0; --i) pow_v[i] = pow_v[i + 1] * v;
        vt = pow_v[0] * v;

        code_to_orbit.assign(vt, -1);
        for (int code = 0; code < vt; ++code) {
            if (code_to_orbit[code] != -1) continue;
            int vals[8], tmp = code;
            for (int p = t - 1; p >= 0; --p) { vals[p] = tmp % v; tmp /= v; }
            bool all_eq = true;
            for (int p = 1; p < t; ++p) if (vals[p] != vals[0]) all_eq = false;
            int oid = num_orbits++;
            orbit_is_const.push_back(all_eq);
            for (const auto& perm : G.perms) {
                int mc = 0;
                for (int p = 0; p < t; ++p) mc = mc * v + perm[vals[p]];
                code_to_orbit[mc] = oid;
            }
        }

        std::vector<int> cur(t);
        gen_combos(0, 0, cur);
        col_combos.resize(k);
        col_pos.resize(k);
        for (int ci = 0; ci < (int)combos.size(); ++ci) {
            for (int p = 0; p < t; ++p) {
                col_combos[combos[ci][p]].push_back(ci);
                col_pos[combos[ci][p]].push_back(p);
            }
        }

        S.assign((size_t)m * k, 0);
        orb_count.assign(combos.size() * num_orbits, 0);
        orb_w.assign(combos.size() * num_orbits, 1);
        uncov_pos.assign(combos.size() * num_orbits, -1);
        tabu_until.assign((size_t)m * k * v, 0);
    }

    void gen_combos(int start, int depth, std::vector<int>& cur) {
        if (depth == t) { combos.push_back(cur); return; }
        for (int c = start; c <= k - (t - depth); ++c) {
            cur[depth] = c;
            gen_combos(c + 1, depth + 1, cur);
        }
    }

    inline void add_uncov(int idx) {
        if (uncov_pos[idx] == -1) {
            uncov_pos[idx] = (int)uncov_list.size();
            uncov_list.push_back(idx);
            total_w += orb_w[idx];
        }
    }
    inline void rem_uncov(int idx) {
        int pos = uncov_pos[idx];
        if (pos != -1) {
            int last = uncov_list.back();
            uncov_list[pos] = last;
            uncov_pos[last] = pos;
            uncov_list.pop_back();
            uncov_pos[idx] = -1;
            total_w -= orb_w[idx];
        }
    }

    void init_and_rebuild() {
        for (int r = 0; r < m; ++r) {
            S[r * k + 0] = 0;
            for (int c = 1; c < k; ++c) S[r * k + c] = (uint8_t)(rng() % v);
        }
        std::fill(orb_count.begin(), orb_count.end(), 0);
        std::fill(orb_w.begin(), orb_w.end(), 1);
        uncov_list.clear();
        std::fill(uncov_pos.begin(), uncov_pos.end(), -1);
        total_w = 0;
        max_w = 1;

        for (int ci = 0; ci < (int)combos.size(); ++ci) {
            int base = ci * num_orbits;
            if (include_const) {
                for (int oid = 0; oid < num_orbits; ++oid)
                    if (orbit_is_const[oid]) orb_count[base + oid] = 1;
            }
            const auto& cb = combos[ci];
            for (int r = 0; r < m; ++r) {
                int code = 0;
                const uint8_t* row = &S[r * k];
                for (int p = 0; p < t; ++p) code = code * v + row[cb[p]];
                ++orb_count[base + code_to_orbit[code]];
            }
            for (int oid = 0; oid < num_orbits; ++oid) {
                if (orb_count[base + oid] == 0) add_uncov(base + oid);
            }
        }
    }

    inline std::pair<int, int64_t> eval_delta(int r, int c, uint8_t new_val) const {
        uint8_t old_val = S[r * k + c];
        if (old_val == new_val) return {0, 0};
        const uint8_t* row = &S[r * k];
        const auto& cbs = col_combos[c];
        const auto& ps = col_pos[c];
        int raw_d = 0;
        int64_t w_d = 0;
        for (size_t idx = 0; idx < cbs.size(); ++idx) {
            int ci = cbs[idx];
            int pos = ps[idx];
            const auto& cb = combos[ci];
            int old_code = 0;
            for (int p = 0; p < t; ++p) old_code = old_code * v + row[cb[p]];
            int new_code = old_code + ((int)new_val - (int)old_val) * pow_v[pos];
            int o_old = code_to_orbit[old_code];
            int o_new = code_to_orbit[new_code];
            if (o_old == o_new) continue;
            int base = ci * num_orbits;
            if (orb_count[base + o_old] == 1) { ++raw_d; w_d += orb_w[base + o_old]; }
            if (orb_count[base + o_new] == 0) { --raw_d; w_d -= orb_w[base + o_new]; }
        }
        return {raw_d, w_d};
    }

    void apply_move(int r, int c, uint8_t new_val) {
        uint8_t old_val = S[r * k + c];
        if (old_val == new_val) return;
        const uint8_t* row = &S[r * k];
        const auto& cbs = col_combos[c];
        const auto& ps = col_pos[c];
        for (size_t idx = 0; idx < cbs.size(); ++idx) {
            int ci = cbs[idx];
            int pos = ps[idx];
            const auto& cb = combos[ci];
            int old_code = 0;
            for (int p = 0; p < t; ++p) old_code = old_code * v + row[cb[p]];
            int new_code = old_code + ((int)new_val - (int)old_val) * pow_v[pos];
            int o_old = code_to_orbit[old_code];
            int o_new = code_to_orbit[new_code];
            if (o_old != o_new) {
                int base = ci * num_orbits;
                if (--orb_count[base + o_old] == 0) add_uncov(base + o_old);
                if (++orb_count[base + o_new] == 1) rem_uncov(base + o_new);
            }
        }
        S[r * k + c] = new_val;
    }

    void paws_bump() {
        for (int uidx : uncov_list) {
            if (orb_w[uidx] < 32) {
                ++orb_w[uidx];
                ++total_w;
                if (orb_w[uidx] > max_w) max_w = orb_w[uidx];
            }
        }
        if (max_w >= 32) {
            total_w = 0; max_w = 1;
            for (size_t i = 0; i < orb_w.size(); ++i) {
                orb_w[i] = (uint16_t)((orb_w[i] + 1u) >> 1);
                if (orb_w[i] > max_w) max_w = orb_w[i];
            }
            for (int uidx : uncov_list) total_w += orb_w[uidx];
        }
    }

    void solve(std::atomic<bool>* stop_flag) {
        auto t0 = Clock::now();
        init_and_rebuild();
        best_S = S;
        best_uncov = (int)uncov_list.size();
        if (best_uncov == 0) {
            elapsed = 0.0;
            if (stop_flag) stop_flag->store(true, std::memory_order_relaxed);
            return;
        }

        int base_tenure = std::max(3, std::min(16, (m * k) / 7));
        uint64_t stall = 0;

        while (true) {
            if ((iterations & 255ULL) == 0) {
                if (stop_flag && stop_flag->load(std::memory_order_relaxed)) break;
                elapsed = std::chrono::duration<double>(Clock::now() - t0).count();
                if (elapsed >= seconds) break;
            }
            if (uncov_list.empty()) {
                best_uncov = 0;
                best_S = S;
                if (stop_flag) stop_flag->store(true, std::memory_order_relaxed);
                break;
            }
            ++iterations;

            int uidx = uncov_list[rng() % uncov_list.size()];
            if (uncov_list.size() > 1 && (rng() & 1ULL)) {
                int cand = uncov_list[rng() % uncov_list.size()];
                if (orb_w[cand] > orb_w[uidx]) uidx = cand;
            }
            int ci = uidx / num_orbits;
            int target_oid = uidx % num_orbits;
            const auto& cb = combos[ci];
            int cur_u = (int)uncov_list.size();

            int best_r = -1, best_c = -1;
            uint8_t best_nv = 0;
            int best_raw = std::numeric_limits<int>::max();
            int64_t best_w = std::numeric_limits<int64_t>::max();
            int ties = 0;

            int fb_r = -1, fb_c = -1;
            uint8_t fb_nv = 0;
            int fb_raw = std::numeric_limits<int>::max();
            int64_t fb_w = std::numeric_limits<int64_t>::max();
            int fties = 0;

            for (int r = 0; r < m; ++r) {
                const uint8_t* row = &S[r * k];
                int cur_code = 0;
                for (int p = 0; p < t; ++p) cur_code = cur_code * v + row[cb[p]];
                for (int p = 0; p < t; ++p) {
                    int c = cb[p];
                    if (c == 0) continue;
                    uint8_t old_v = row[c];
                    for (uint8_t nv = 0; nv < v; ++nv) {
                        if (nv == old_v) continue;
                        int new_code = cur_code + ((int)nv - (int)old_v) * pow_v[p];
                        if (code_to_orbit[new_code] != target_oid) continue;
                        auto [rd, wd] = eval_delta(r, c, nv);
                        bool asp = (cur_u + rd < best_uncov);
                        bool is_tabu = tabu_until[((size_t)r * k + c) * v + nv] > iterations;
                        if (wd < fb_w || (wd == fb_w && rd < fb_raw)) {
                            fb_w = wd; fb_raw = rd; fb_r = r; fb_c = c; fb_nv = nv; fties = 1;
                        } else if (wd == fb_w && rd == fb_raw && (int)(rng() % (++fties)) == 0) {
                            fb_r = r; fb_c = c; fb_nv = nv;
                        }
                        if (is_tabu && !asp) continue;
                        if (wd < best_w || (wd == best_w && rd < best_raw)) {
                            best_w = wd; best_raw = rd; best_r = r; best_c = c; best_nv = nv; ties = 1;
                        } else if (wd == best_w && rd == best_raw && (int)(rng() % (++ties)) == 0) {
                            best_r = r; best_c = c; best_nv = nv;
                        }
                    }
                }
            }
            if (best_r == -1 && fb_r != -1) {
                best_r = fb_r; best_c = fb_c; best_nv = fb_nv; best_raw = fb_raw; best_w = fb_w;
            }

            // Exact 2-cell compound orbit move (apply-score-undo) when near solution and 1-cell stalls!
            bool did_2c = false;
            if (cur_u <= 10 && best_raw >= 0 && (iterations & 3ULL) == 0) {
                int b2_r = -1, b2_c1 = -1, b2_c2 = -1;
                uint8_t b2_v1 = 0, b2_v2 = 0;
                int b2_raw = best_raw;
                int64_t b2_w = best_w;
                int r_start = (int)(rng() % m);
                int max_scan = std::min(m, 10);
                for (int off = 0; off < max_scan; ++off) {
                    int r = (r_start + off) % m;
                    const uint8_t* row = &S[r * k];
                    int base_code = 0;
                    for (int p = 0; p < t; ++p) base_code = base_code * v + row[cb[p]];
                    for (int p1 = 0; p1 < t; ++p1) {
                        int c1 = cb[p1];
                        if (c1 == 0) continue;
                        for (int p2 = p1 + 1; p2 < t; ++p2) {
                            int c2 = cb[p2];
                            if (c2 == 0) continue;
                            uint8_t o1 = row[c1], o2 = row[c2];
                            for (uint8_t v1 = 0; v1 < v; ++v1) {
                                if (v1 == o1) continue;
                                int code1 = base_code + ((int)v1 - (int)o1) * pow_v[p1];
                                for (uint8_t v2 = 0; v2 < v; ++v2) {
                                    if (v2 == o2) continue;
                                    int code2 = code1 + ((int)v2 - (int)o2) * pow_v[p2];
                                    if (code_to_orbit[code2] != target_oid) continue;
                                    int u0 = (int)uncov_list.size();
                                    int64_t w0 = total_w;
                                    apply_move(r, c1, v1);
                                    auto [d2_r, d2_w] = eval_delta(r, c2, v2);
                                    int jr = ((int)uncov_list.size() - u0) + d2_r;
                                    int64_t jw = (total_w - w0) + d2_w;
                                    apply_move(r, c1, o1);
                                    if (jr < b2_raw || (jr == b2_raw && jw < b2_w)) {
                                        b2_raw = jr; b2_w = jw;
                                        b2_r = r; b2_c1 = c1; b2_c2 = c2; b2_v1 = v1; b2_v2 = v2;
                                    }
                                }
                            }
                        }
                    }
                }
                if (b2_r != -1 && (b2_raw < best_raw || (b2_raw == best_raw && b2_w < best_w))) {
                    uint8_t o1 = S[b2_r * k + b2_c1], o2 = S[b2_r * k + b2_c2];
                    apply_move(b2_r, b2_c1, b2_v1);
                    apply_move(b2_r, b2_c2, b2_v2);
                    int ct = std::max(2, std::min(base_tenure, cur_u + 2));
                    tabu_until[((size_t)b2_r * k + b2_c1) * v + o1] = iterations + ct + (rng() % 4);
                    tabu_until[((size_t)b2_r * k + b2_c2) * v + o2] = iterations + ct + (rng() % 4);
                    ++two_cell_accepts;
                    did_2c = true;
                }
            }

            if (!did_2c) {
                if (best_r == -1 || (rng() % 100) < 3) {
                    best_r = (int)(rng() % m);
                    best_c = 1 + (int)(rng() % (k - 1));
                    best_nv = (uint8_t)((S[best_r * k + best_c] + 1 + (rng() % (v - 1))) % v);
                }
                uint8_t old_val = S[best_r * k + best_c];
                apply_move(best_r, best_c, best_nv);
                int ct = std::max(2, std::min(base_tenure, cur_u + 2));
                tabu_until[((size_t)best_r * k + best_c) * v + old_val] = iterations + ct + (rng() % 4);
            }

            int next_u = (int)uncov_list.size();
            if (next_u < best_uncov) {
                best_uncov = next_u;
                best_S = S;
                stall = 0;
            } else {
                ++stall;
                if ((stall & 255ULL) == 0) paws_bump();
                if (stall > 15000) {
                    for (int kick = 0; kick < 3; ++kick) {
                        int kr = (int)(rng() % m);
                        int kc = 1 + (int)(rng() % (k - 1));
                        uint8_t knv = (uint8_t)((S[kr * k + kc] + 1 + (rng() % (v - 1))) % v);
                        apply_move(kr, kc, knv);
                    }
                    stall = 0;
                }
            }
        }
        elapsed = std::chrono::duration<double>(Clock::now() - t0).count();
    }

    void write_expanded_json(const std::string& path) const {
        std::vector<std::vector<uint8_t>> rows;
        if (include_const) {
            for (int sym = 0; sym < v; ++sym) rows.emplace_back(k, (uint8_t)sym);
        }
        for (int r = 0; r < m; ++r) {
            for (const auto& perm : G.perms) {
                std::vector<uint8_t> exp_row(k);
                for (int c = 0; c < k; ++c) exp_row[c] = perm[best_S[r * k + c]];
                rows.push_back(std::move(exp_row));
            }
        }
        int N = (int)rows.size();
        std::ofstream out(path);
        out << "{\n";
        out << "  \"solver\": \"syndicate_ca_group_v4\",\n";
        out << "  \"group\": \"" << G.name << "\", \"starters\": " << m << ", \"const_rows\": " << (include_const ? v : 0) << ",\n";
        out << "  \"t\": " << t << ", \"k\": " << k << ", \"v\": " << v << ", \"N\": " << N << ",\n";
        out << "  \"seed\": " << seed << ", \"elapsed_seconds\": " << std::fixed << std::setprecision(6) << elapsed << ",\n";
        out << "  \"iterations\": " << iterations << ", \"two_cell_accepts\": " << two_cell_accepts
            << ", \"uncovered_orbits\": " << best_uncov
            << ", \"uncovered\": " << best_uncov << ", \"verified\": " << (best_uncov == 0 ? "true" : "false") << ",\n";
        out << "  \"array\": [\n";
        for (int r = 0; r < N; ++r) {
            out << "    [";
            for (int c = 0; c < k; ++c) {
                if (c) out << ", ";
                out << (int)rows[r][c];
            }
            out << "]" << (r + 1 < N ? "," : "") << "\n";
        }
        out << "  ]\n}\n";
    }
};

int main(int argc, char** argv) {
#ifdef _WIN32
    SetPriorityClass(GetCurrentProcess(), BELOW_NORMAL_PRIORITY_CLASS);
#endif
    if (argc < 10 || argc > 11) {
        std::cerr << "usage: syndicate_ca_group_v4.exe t k v m include_const group_name secs seed out_json [threads]\n";
        return 64;
    }
    int t = std::stoi(argv[1]), k = std::stoi(argv[2]), v = std::stoi(argv[3]), m = std::stoi(argv[4]);
    bool inc_c = (std::stoi(argv[5]) != 0);
    std::string gname = argv[6];
    double secs = std::stod(argv[7]);
    uint64_t seed = std::stoull(argv[8]);
    unsigned hw = std::thread::hardware_concurrency();
    int threads = (argc == 11) ? std::max(1, std::stoi(argv[10])) : (int)std::max(1u, std::min(8u, hw ? hw : 4u));

    PermGroup G = build_group(v, gname);
    int N = (inc_c ? v : 0) + m * (int)G.perms.size();

    auto t0 = Clock::now();
    std::atomic<bool> stop_flag{false};
    std::vector<std::unique_ptr<GroupCASolverV4>> workers(threads);
    std::vector<std::thread> pool;
    for (int tid = 0; tid < threads; ++tid) {
        workers[tid] = std::make_unique<GroupCASolverV4>(t, k, v, m, inc_c, secs, seed + (uint64_t)tid * 1000003ULL, G);
        pool.emplace_back([&, tid]() { workers[tid]->solve(&stop_flag); });
    }
    for (auto& th : pool) th.join();

    int best_idx = 0;
    uint64_t total_iters = 0, total_2c = 0;
    for (int tid = 0; tid < threads; ++tid) {
        total_iters += workers[tid]->iterations;
        total_2c += workers[tid]->two_cell_accepts;
        if (workers[tid]->best_uncov < workers[best_idx]->best_uncov) best_idx = tid;
    }
    auto& winner = *workers[best_idx];
    winner.elapsed = std::chrono::duration<double>(Clock::now() - t0).count();
    winner.write_expanded_json(argv[9]);
    std::cout << "GROUP4_CA(" << N << ";" << t << "," << k << "," << v << ") group=" << G.name
              << " m=" << m << " const=" << (inc_c ? v : 0)
              << " uncov_orbits=" << winner.best_uncov
              << " iters=" << total_iters << " two_cell=" << total_2c
              << " threads=" << threads
              << " sec=" << std::fixed << std::setprecision(3) << winner.elapsed << "\n";
    return winner.best_uncov == 0 ? 0 : 1;
}
