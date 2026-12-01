// Copyright (c) 2026 Anthony — Syndicate Sovereign AI Systems (S.S.A.). All Rights Reserved.
// Software Track v3: Multi-Thread C++20 Covering Array CAN(t, k, v) Solver
// Incorporates full-crew 50/50 cross-audit fixes:
//   1. Multi-basin warm-start row deletion from verified N -> N-1 (threads diversify across top-k lowest-damage rows + fresh algebraic seeds)
//   2. PAWS dynamic tuple weighting with hard cap=32 and periodic halving decay (zero overflow)
//   3. Exact 2-cell compound repair moves using apply-score-undo (100% exact joint delta on shared t-tuples)
//   4. GF(4) PG(2,4) hyperoval OA(64; 3, 6, 4) + prime-power Bush OA(v^t; t, v+1, v) warm-start
//   5. Dynamic zero-truncation uint16_t cov_count (no fixed 64-bit cap) + 8-thread BelowNormal execution
// Usage: syndicate_ca_solver_v3.exe t k v N secs seed out_json [threads] [warm_json_or_dash]

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <memory>
#include <numeric>
#include <random>
#include <sstream>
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

struct SmallGF {
    int q;
    int add_t[8][8]{};
    int mul_t[8][8]{};
    explicit SmallGF(int q_) : q(q_) {
        if (q == 4) {
            int m4[4][4] = {{0,0,0,0},{0,1,2,3},{0,2,3,1},{0,3,1,2}};
            for (int a = 0; a < 4; ++a)
                for (int b = 0; b < 4; ++b) {
                    add_t[a][b] = a ^ b;
                    mul_t[a][b] = m4[a][b];
                }
        } else {
            for (int a = 0; a < q; ++a)
                for (int b = 0; b < q; ++b) {
                    add_t[a][b] = (a + b) % q;
                    mul_t[a][b] = (a * b) % q;
                }
        }
    }
    int eval_poly(const std::vector<int>& coeffs, int x) const {
        int acc = 0, xp = 1;
        for (int c : coeffs) {
            acc = add_t[acc][mul_t[c][xp]];
            xp = mul_t[xp][x];
        }
        return acc;
    }
};

// Minimal robust parser for `"array": [[...], [...]]` inside a verified JSON file
static bool load_warm_matrix(const std::string& path, int expected_k, int expected_v, std::vector<std::vector<uint8_t>>& rows_out) {
    if (path.empty() || path == "-") return false;
    std::ifstream f(path);
    if (!f) return false;
    std::stringstream ss;
    ss << f.rdbuf();
    std::string s = ss.str();
    size_t pos = s.find("\"array\"");
    if (pos == std::string::npos) pos = s.find("\"matrix\"");
    if (pos == std::string::npos) return false;
    pos = s.find('[', pos);
    if (pos == std::string::npos) return false;
    ++pos; // inside outer [
    rows_out.clear();
    while (pos < s.size()) {
        while (pos < s.size() && s[pos] != '[' && s[pos] != ']') ++pos;
        if (pos >= s.size() || s[pos] == ']') break;
        ++pos; // inside row [
        std::vector<uint8_t> row;
        while (pos < s.size() && s[pos] != ']') {
            if (s[pos] >= '0' && s[pos] <= '9') {
                int val = 0;
                while (pos < s.size() && s[pos] >= '0' && s[pos] <= '9') {
                    val = val * 10 + (s[pos++] - '0');
                }
                if (val < 0 || val >= expected_v) return false;
                row.push_back((uint8_t)val);
            } else {
                ++pos;
            }
        }
        if ((int)row.size() != expected_k) return false;
        rows_out.push_back(std::move(row));
        if (pos < s.size() && s[pos] == ']') ++pos;
    }
    return !rows_out.empty();
}

struct CASolverV3 {
    int t, k, v, N;
    double seconds;
    uint64_t seed;
    int tid;
    std::mt19937_64 rng;

    int vt = 1;
    std::vector<int> pow_v;
    std::vector<std::vector<int>> combos;
    std::vector<std::vector<int>> col_combos;
    std::vector<std::vector<int>> col_pos;

    std::vector<uint8_t> A;
    std::vector<uint16_t> cov_count;
    std::vector<uint16_t> tuple_w;       // PAWS dynamic weight in [1, 32]
    std::vector<int> uncov_list;
    std::vector<int> uncov_pos;
    std::vector<uint64_t> tabu_until;
    int64_t total_uncov_w = 0;
    uint16_t max_w = 1;

    std::vector<uint8_t> best_A;
    int best_uncov = 0;
    uint64_t iterations = 0;
    uint64_t two_cell_accepts = 0;
    double elapsed = 0.0;

    CASolverV3(int t_, int k_, int v_, int N_, double secs_, uint64_t seed_, int tid_)
        : t(t_), k(k_), v(v_), N(N_), seconds(secs_), seed(seed_), tid(tid_), rng(seed_) {
        pow_v.resize(t, 1);
        for (int i = t - 2; i >= 0; --i) pow_v[i] = pow_v[i + 1] * v;
        vt = pow_v[0] * v;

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
        A.assign((size_t)N * k, 0);
        cov_count.assign(combos.size() * vt, 0);
        tuple_w.assign(combos.size() * vt, 1);
        uncov_pos.assign(combos.size() * vt, -1);
        tabu_until.assign((size_t)N * k * v, 0);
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
            total_uncov_w += tuple_w[idx];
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
            total_uncov_w -= tuple_w[idx];
        }
    }

    void seed_algebraic() {
        bool is_pp = (v == 2 || v == 3 || v == 4 || v == 5 || v == 7);
        int oa_rows = is_pp ? vt : 0;
        if (is_pp && N >= 1) {
            SmallGF gf(v);
            std::vector<int> row_order(oa_rows);
            std::iota(row_order.begin(), row_order.end(), 0);
            std::shuffle(row_order.begin(), row_order.end(), rng);
            int use_rows = std::min(N, oa_rows);
            for (int r = 0; r < use_rows; ++r) {
                int poly_id = row_order[r];
                std::vector<int> coeffs(t);
                int tmp = poly_id;
                for (int d = 0; d < t; ++d) { coeffs[d] = tmp % v; tmp /= v; }
                for (int c = 0; c < k; ++c) {
                    if (c < v) {
                        A[r * k + c] = (uint8_t)gf.eval_poly(coeffs, c);
                    } else if (c == v) {
                        A[r * k + c] = (uint8_t)coeffs[t - 1];
                    } else if (v == 4 && t == 3 && c == 5) {
                        A[r * k + c] = (uint8_t)coeffs[1];
                    } else {
                        A[r * k + c] = (uint8_t)(rng() % v);
                    }
                }
            }
            for (int r = use_rows; r < N; ++r)
                for (int c = 0; c < k; ++c) A[r * k + c] = (uint8_t)(rng() % v);
        } else {
            for (int i = 0; i < N * k; ++i) A[i] = (uint8_t)(rng() % v);
        }
        for (int c = 0; c < k; ++c) {
            std::vector<uint8_t> perm(v);
            std::iota(perm.begin(), perm.end(), 0);
            std::shuffle(perm.begin(), perm.end(), rng);
            for (int r = 0; r < N; ++r) A[r * k + c] = perm[A[r * k + c]];
        }
    }

    // Multi-basin warm-start: iteratively drop low-damage rows down to N, diversifying choice by tid!
    void seed_from_warm(const std::vector<std::vector<uint8_t>>& warm_rows) {
        std::vector<std::vector<uint8_t>> cur = warm_rows;
        while ((int)cur.size() > N) {
            int M = (int)cur.size();
            std::vector<uint16_t> cc(combos.size() * vt, 0);
            for (int ci = 0; ci < (int)combos.size(); ++ci) {
                const auto& cb = combos[ci];
                int base = ci * vt;
                for (int r = 0; r < M; ++r) {
                    int code = 0;
                    for (int p = 0; p < t; ++p) code = code * v + cur[r][cb[p]];
                    ++cc[base + code];
                }
            }
            std::vector<std::pair<int, int>> dmg(M);
            for (int r = 0; r < M; ++r) {
                int loss = 0;
                for (int ci = 0; ci < (int)combos.size(); ++ci) {
                    const auto& cb = combos[ci];
                    int code = 0;
                    for (int p = 0; p < t; ++p) code = code * v + cur[r][cb[p]];
                    if (cc[ci * vt + code] == 1) ++loss;
                }
                dmg[r] = {loss, r};
            }
            std::sort(dmg.begin(), dmg.end());
            // Diversify across threads to prevent deterministic row-deletion basin lock-in!
            int pick_rank = std::min(M - 1, (tid == 0) ? 0 : (int)(rng() % std::min(M, 3 + tid * 2)));
            int drop_idx = dmg[pick_rank].second;
            cur.erase(cur.begin() + drop_idx);
        }
        while ((int)cur.size() < N) {
            std::vector<uint8_t> row(k);
            for (int c = 0; c < k; ++c) row[c] = (uint8_t)(rng() % v);
            cur.push_back(std::move(row));
        }
        for (int r = 0; r < N; ++r)
            for (int c = 0; c < k; ++c) A[r * k + c] = cur[r][c];
        // Slight per-thread perturbation for tids >= 3 so threads explore distinct neighborhoods
        if (tid >= 3) {
            int kicks = (tid - 2) * 2;
            for (int i = 0; i < kicks; ++i) {
                int r = (int)(rng() % N);
                int c = (int)(rng() % k);
                A[r * k + c] = (uint8_t)((A[r * k + c] + 1 + (rng() % (v - 1))) % v);
            }
        }
    }

    void rebuild_counts() {
        std::fill(cov_count.begin(), cov_count.end(), 0);
        std::fill(tuple_w.begin(), tuple_w.end(), 1);
        uncov_list.clear();
        std::fill(uncov_pos.begin(), uncov_pos.end(), -1);
        total_uncov_w = 0;
        max_w = 1;
        for (int ci = 0; ci < (int)combos.size(); ++ci) {
            const auto& cb = combos[ci];
            int base = ci * vt;
            for (int r = 0; r < N; ++r) {
                int code = 0;
                const uint8_t* row = &A[r * k];
                for (int p = 0; p < t; ++p) code = code * v + row[cb[p]];
                ++cov_count[base + code];
            }
            for (int code = 0; code < vt; ++code) {
                if (cov_count[base + code] == 0) add_uncov(base + code);
            }
        }
    }

    inline std::pair<int, int64_t> eval_delta(int r, int c, uint8_t new_val) const {
        uint8_t old_val = A[r * k + c];
        if (old_val == new_val) return {0, 0};
        const uint8_t* row = &A[r * k];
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
            int base = ci * vt;
            if (cov_count[base + old_code] == 1) {
                ++raw_d;
                w_d += tuple_w[base + old_code];
            }
            if (cov_count[base + new_code] == 0) {
                --raw_d;
                w_d -= tuple_w[base + new_code];
            }
        }
        return {raw_d, w_d};
    }

    void apply_move(int r, int c, uint8_t new_val) {
        uint8_t old_val = A[r * k + c];
        if (old_val == new_val) return;
        const uint8_t* row = &A[r * k];
        const auto& cbs = col_combos[c];
        const auto& ps = col_pos[c];
        for (size_t idx = 0; idx < cbs.size(); ++idx) {
            int ci = cbs[idx];
            int pos = ps[idx];
            const auto& cb = combos[ci];
            int old_code = 0;
            for (int p = 0; p < t; ++p) old_code = old_code * v + row[cb[p]];
            int new_code = old_code + ((int)new_val - (int)old_val) * pow_v[pos];
            int base = ci * vt;
            if (--cov_count[base + old_code] == 0) add_uncov(base + old_code);
            if (++cov_count[base + new_code] == 1) rem_uncov(base + new_code);
        }
        A[r * k + c] = new_val;
    }

    void paws_bump() {
        for (int uidx : uncov_list) {
            if (tuple_w[uidx] < 32) {
                ++tuple_w[uidx];
                ++total_uncov_w;
                if (tuple_w[uidx] > max_w) max_w = tuple_w[uidx];
            }
        }
        if (max_w >= 32) {
            // Smooth halving decay: guarantees zero overflow and preserves relative hardness
            total_uncov_w = 0;
            max_w = 1;
            for (size_t i = 0; i < tuple_w.size(); ++i) {
                tuple_w[i] = (uint16_t)((tuple_w[i] + 1u) >> 1);
                if (tuple_w[i] > max_w) max_w = tuple_w[i];
            }
            for (int uidx : uncov_list) total_uncov_w += tuple_w[uidx];
        }
    }

    void solve(std::atomic<bool>* stop_flag, const std::vector<std::vector<uint8_t>>* warm_rows) {
        auto t0 = Clock::now();
        // Threads 0..5 use multi-basin warm-start if available; threads 6..7 always do fresh algebraic exploration!
        if (warm_rows && !warm_rows->empty() && tid < 6) {
            seed_from_warm(*warm_rows);
        } else {
            seed_algebraic();
        }
        rebuild_counts();
        best_A = A;
        best_uncov = (int)uncov_list.size();
        if (best_uncov == 0) {
            elapsed = 0.0;
            if (stop_flag) stop_flag->store(true, std::memory_order_relaxed);
            return;
        }

        int base_tenure = std::max(4, std::min(18, (N * k) / 20));
        uint64_t stall = 0;
        uint64_t paws_ticks = 0;

        while (true) {
            if ((iterations & 255ULL) == 0) {
                if (stop_flag && stop_flag->load(std::memory_order_relaxed)) break;
                elapsed = std::chrono::duration<double>(Clock::now() - t0).count();
                if (elapsed >= seconds) break;
            }
            if (uncov_list.empty()) {
                best_uncov = 0;
                best_A = A;
                if (stop_flag) stop_flag->store(true, std::memory_order_relaxed);
                break;
            }
            ++iterations;

            // Weighted selection of uncovered tuple (bias toward stubborn high-PAWS tuples 50% of time)
            int uidx = uncov_list[rng() % uncov_list.size()];
            if (uncov_list.size() > 1 && (rng() & 1ULL)) {
                int cand = uncov_list[rng() % uncov_list.size()];
                if (tuple_w[cand] > tuple_w[uidx]) uidx = cand;
            }
            int ci = uidx / vt;
            int target_code = uidx % vt;
            const auto& cb = combos[ci];
            int target_vals[8];
            int tmp = target_code;
            for (int p = t - 1; p >= 0; --p) { target_vals[p] = tmp % v; tmp /= v; }

            int cur_u = (int)uncov_list.size();
            int min_diff = t + 1;
            for (int r = 0; r < N; ++r) {
                int diff = 0;
                const uint8_t* row = &A[r * k];
                for (int p = 0; p < t; ++p) if (row[cb[p]] != target_vals[p]) ++diff;
                if (diff < min_diff) min_diff = diff;
            }

            // Phase 1: Evaluate 1-cell repairs on rows at min_diff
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

            for (int r = 0; r < N; ++r) {
                int diff = 0;
                const uint8_t* row = &A[r * k];
                for (int p = 0; p < t; ++p) if (row[cb[p]] != target_vals[p]) ++diff;
                if (diff != min_diff) continue;
                for (int p = 0; p < t; ++p) {
                    int c = cb[p];
                    uint8_t nv = (uint8_t)target_vals[p];
                    if (row[c] == nv) continue;
                    auto [rd, wd] = eval_delta(r, c, nv);
                    // Aspiration overrides tabu if raw uncovered strictly beats best_uncov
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
            if (best_r == -1 && fb_r != -1) {
                best_r = fb_r; best_c = fb_c; best_nv = fb_nv; best_raw = fb_raw; best_w = fb_w;
            }

            // Phase 2: Exact 2-cell compound repair (apply-score-undo -> 100% exact joint delta on shared tuples!)
            // Triggered when near-solution (cur_u <= 12) and no strictly improving 1-cell move exists!
            bool did_two_cell = false;
            if (cur_u <= 12 && (best_raw >= 0 || min_diff == 2) && (iterations & 3ULL) == 0) {
                int best2_r = -1, best2_c1 = -1, best2_c2 = -1;
                uint8_t best2_v1 = 0, best2_v2 = 0;
                int best2_raw = best_raw;
                int64_t best2_w = best_w;
                int t2 = 0;

                // Scan rows with diff == 2 on cb -> simultaneous 2-cell exact cover of uidx!
                int scanned = 0;
                int start_r = (int)(rng() % N);
                for (int off = 0; off < N && scanned < 24; ++off) {
                    int r = (start_r + off) % N;
                    const uint8_t* row = &A[r * k];
                    int mpos[4];
                    int diff = 0;
                    for (int p = 0; p < t; ++p) {
                        if (row[cb[p]] != target_vals[p]) {
                            if (diff < 4) mpos[diff] = p;
                            ++diff;
                        }
                    }
                    if (diff != 2) continue;
                    ++scanned;
                    int c1 = cb[mpos[0]], c2 = cb[mpos[1]];
                    uint8_t v1 = (uint8_t)target_vals[mpos[0]];
                    uint8_t v2 = (uint8_t)target_vals[mpos[1]];
                    uint8_t old1 = A[r * k + c1];
                    int u0 = (int)uncov_list.size();
                    int64_t w0 = total_uncov_w;

                    // Apply cell 1 -> evaluate cell 2 on LIVE updated counts -> undo cell 1!
                    apply_move(r, c1, v1);
                    auto [d2_raw, d2_w] = eval_delta(r, c2, v2);
                    int joint_raw = ((int)uncov_list.size() - u0) + d2_raw;
                    int64_t joint_w = (total_uncov_w - w0) + d2_w;
                    apply_move(r, c1, old1);

                    bool asp2 = (cur_u + joint_raw < best_uncov);
                    bool tabu2 = (tabu_until[((size_t)r * k + c1) * v + v1] > iterations) &&
                                 (tabu_until[((size_t)r * k + c2) * v + v2] > iterations);
                    if (tabu2 && !asp2) continue;

                    if (joint_raw < best2_raw || (joint_raw == best2_raw && joint_w < best2_w)) {
                        best2_raw = joint_raw; best2_w = joint_w;
                        best2_r = r; best2_c1 = c1; best2_c2 = c2; best2_v1 = v1; best2_v2 = v2;
                        t2 = 1;
                    } else if (joint_raw == best2_raw && joint_w == best2_w && best2_r != -1 && (int)(rng() % (++t2)) == 0) {
                        best2_r = r; best2_c1 = c1; best2_c2 = c2; best2_v1 = v1; best2_v2 = v2;
                    }
                }

                if (best2_r != -1 && (best2_raw < best_raw || (best2_raw == best_raw && best2_w < best_w))) {
                    uint8_t old1 = A[best2_r * k + best2_c1];
                    uint8_t old2 = A[best2_r * k + best2_c2];
                    apply_move(best2_r, best2_c1, best2_v1);
                    apply_move(best2_r, best2_c2, best2_v2);
                    int ct = std::max(3, std::min(base_tenure, cur_u + 3));
                    tabu_until[((size_t)best2_r * k + best2_c1) * v + old1] = iterations + ct + (rng() % 5);
                    tabu_until[((size_t)best2_r * k + best2_c2) * v + old2] = iterations + ct + (rng() % 5);
                    ++two_cell_accepts;
                    did_two_cell = true;
                }
            }

            if (!did_two_cell) {
                if (best_r != -1 && (rng() % 100) < 3) {
                    int p = (int)(rng() % t);
                    int c = cb[p];
                    int r = (int)(rng() % N);
                    uint8_t nv = (uint8_t)target_vals[p];
                    if (A[r * k + c] != nv) { best_r = r; best_c = c; best_nv = nv; }
                }
                if (best_r == -1) {
                    best_r = (int)(rng() % N);
                    best_c = (int)(rng() % k);
                    best_nv = (uint8_t)((A[best_r * k + best_c] + 1 + (rng() % (v - 1))) % v);
                }
                uint8_t old_val = A[best_r * k + best_c];
                apply_move(best_r, best_c, best_nv);
                int ct = std::max(3, std::min(base_tenure, cur_u + 3));
                tabu_until[((size_t)best_r * k + best_c) * v + old_val] = iterations + ct + (rng() % 5);
            }

            int next_u = (int)uncov_list.size();
            if (next_u < best_uncov) {
                best_uncov = next_u;
                best_A = A;
                stall = 0;
            } else {
                ++stall;
                if ((stall & 511ULL) == 0) {
                    paws_bump();
                    ++paws_ticks;
                }
                if (stall > 20000) {
                    for (int kick = 0; kick < 4; ++kick) {
                        int kr = (int)(rng() % N);
                        int kc = (int)(rng() % k);
                        uint8_t knv = (uint8_t)((A[kr * k + kc] + 1 + (rng() % (v - 1))) % v);
                        apply_move(kr, kc, knv);
                    }
                    stall = 0;
                }
            }
        }
        elapsed = std::chrono::duration<double>(Clock::now() - t0).count();
    }

    void write_json(const std::string& path) const {
        std::ofstream out(path);
        out << "{\n";
        out << "  \"solver\": \"syndicate_ca_solver_v3\",\n";
        out << "  \"t\": " << t << ", \"k\": " << k << ", \"v\": " << v << ", \"N\": " << N << ",\n";
        out << "  \"seed\": " << seed << ", \"elapsed_seconds\": " << std::fixed << std::setprecision(6) << elapsed << ",\n";
        out << "  \"iterations\": " << iterations << ", \"two_cell_accepts\": " << two_cell_accepts
            << ", \"uncovered\": " << best_uncov << ", \"verified\": " << (best_uncov == 0 ? "true" : "false") << ",\n";
        out << "  \"array\": [\n";
        for (int r = 0; r < N; ++r) {
            out << "    [";
            for (int c = 0; c < k; ++c) {
                if (c) out << ", ";
                out << (int)best_A[r * k + c];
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
    if (argc < 8 || argc > 10) {
        std::cerr << "usage: syndicate_ca_solver_v3.exe t k v N secs seed out_json [threads] [warm_json_or_dash]\n";
        return 64;
    }
    int t = std::stoi(argv[1]), k = std::stoi(argv[2]), v = std::stoi(argv[3]), N = std::stoi(argv[4]);
    double secs = std::stod(argv[5]);
    uint64_t seed = std::stoull(argv[6]);
    unsigned hw = std::thread::hardware_concurrency();
    int threads = (argc >= 9) ? std::max(1, std::stoi(argv[8])) : (int)std::max(1u, std::min(8u, hw ? hw : 4u));
    std::string warm_path = (argc == 10) ? argv[9] : "-";

    std::vector<std::vector<uint8_t>> warm_rows;
    bool has_warm = load_warm_matrix(warm_path, k, v, warm_rows);

    auto t0 = Clock::now();
    std::atomic<bool> stop_flag{false};
    std::vector<std::unique_ptr<CASolverV3>> workers(threads);
    std::vector<std::thread> pool;
    pool.reserve(threads);
    for (int tid = 0; tid < threads; ++tid) {
        workers[tid] = std::make_unique<CASolverV3>(t, k, v, N, secs, seed + (uint64_t)tid * 1000003ULL, tid);
        pool.emplace_back([&, tid]() {
            workers[tid]->solve(&stop_flag, has_warm ? &warm_rows : nullptr);
        });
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
    winner.write_json(argv[7]);
    std::cout << "CA(" << N << ";" << t << "," << k << "," << v << ") uncovered=" << winner.best_uncov
              << " iters=" << total_iters << " two_cell=" << total_2c
              << " warm=" << (has_warm ? 1 : 0) << " threads=" << threads
              << " sec=" << std::fixed << std::setprecision(3) << winner.elapsed << "\n";
    return winner.best_uncov == 0 ? 0 : 1;
}
