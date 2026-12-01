// Copyright (c) 2026 Anthony — Syndicate Sovereign AI Systems (S.S.A.). All Rights Reserved.
// Software Track v6.2: Multi-Threaded C++20 Galois-Field CPHF + PAWS Weighting + Near-CPHF Save Engine
// Usage:
//   syndicate_cphf_v62 <t> <k> <q> <m> <affine|proj> <max_sec> <threads> <out_json> [--save-best]
#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <mutex>
#include <random>
#include <string>
#include <thread>
#include <vector>

struct GF {
    int q;
    uint8_t add[5][5]{};
    uint8_t sub[5][5]{};
    uint8_t mul[5][5]{};

    explicit GF(int q_) : q(q_) {
        if (q == 4) {
            const uint8_t m4[4][4] = {
                {0, 0, 0, 0}, {0, 1, 2, 3}, {0, 2, 3, 1}, {0, 3, 1, 2},
            };
            for (int a = 0; a < 4; ++a)
                for (int b = 0; b < 4; ++b) {
                    add[a][b] = static_cast<uint8_t>(a ^ b);
                    sub[a][b] = static_cast<uint8_t>(a ^ b);
                    mul[a][b] = m4[a][b];
                }
        } else {
            for (int a = 0; a < q; ++a)
                for (int b = 0; b < q; ++b) {
                    add[a][b] = static_cast<uint8_t>((a + b) % q);
                    sub[a][b] = static_cast<uint8_t>((a - b + q) % q);
                    mul[a][b] = static_cast<uint8_t>((a * b) % q);
                }
        }
    }
};

struct VecT { uint8_t x[4]{}; };

static std::vector<VecT> build_alphabet(int t, int q, bool affine) {
    std::vector<VecT> alpha;
    if (affine) {
        int total = 1;
        for (int i = 0; i < t - 1; ++i) total *= q;
        alpha.reserve(total);
        for (int id = 0; id < total; ++id) {
            VecT v{}; v.x[0] = 1;
            int tmp = id;
            for (int d = 1; d < t; ++d) { v.x[d] = static_cast<uint8_t>(tmp % q); tmp /= q; }
            alpha.push_back(v);
        }
    } else {
        int total = 1;
        for (int i = 0; i < t; ++i) total *= q;
        for (int id = 1; id < total; ++id) {
            VecT v{}; int tmp = id;
            for (int d = t - 1; d >= 0; --d) { v.x[d] = static_cast<uint8_t>(tmp % q); tmp /= q; }
            int first_nz = -1;
            for (int d = 0; d < t; ++d) if (v.x[d] != 0) { first_nz = d; break; }
            if (first_nz >= 0 && v.x[first_nz] == 1) alpha.push_back(v);
        }
    }
    return alpha;
}

static inline uint8_t det3(const GF& gf,
                           uint8_t a00, uint8_t a01, uint8_t a02,
                           uint8_t a10, uint8_t a11, uint8_t a12,
                           uint8_t a20, uint8_t a21, uint8_t a22) {
    uint8_t c0 = gf.sub[gf.mul[a11][a22]][gf.mul[a12][a21]];
    uint8_t c1 = gf.sub[gf.mul[a10][a22]][gf.mul[a12][a20]];
    uint8_t c2 = gf.sub[gf.mul[a10][a21]][gf.mul[a11][a20]];
    return gf.add[gf.sub[gf.mul[a00][c0]][gf.mul[a01][c1]]][gf.mul[a02][c2]];
}

static inline bool full_rank_3(const GF& gf, const VecT& v0, const VecT& v1, const VecT& v2) {
    return det3(gf, v0.x[0], v1.x[0], v2.x[0], v0.x[1], v1.x[1], v2.x[1], v0.x[2], v1.x[2], v2.x[2]) != 0;
}

static inline bool full_rank_4(const GF& gf, const VecT& v0, const VecT& v1, const VecT& v2, const VecT& v3, bool affine) {
    if (affine) {
        return det3(gf,
                    gf.sub[v1.x[1]][v0.x[1]], gf.sub[v2.x[1]][v0.x[1]], gf.sub[v3.x[1]][v0.x[1]],
                    gf.sub[v1.x[2]][v0.x[2]], gf.sub[v2.x[2]][v0.x[2]], gf.sub[v3.x[2]][v0.x[2]],
                    gf.sub[v1.x[3]][v0.x[3]], gf.sub[v2.x[3]][v0.x[3]], gf.sub[v3.x[3]][v0.x[3]]) != 0;
    }
    uint8_t d0 = det3(gf, v1.x[1], v2.x[1], v3.x[1], v1.x[2], v2.x[2], v3.x[2], v1.x[3], v2.x[3], v3.x[3]);
    uint8_t d1 = det3(gf, v0.x[1], v2.x[1], v3.x[1], v0.x[2], v2.x[2], v3.x[2], v0.x[3], v2.x[3], v3.x[3]);
    uint8_t d2 = det3(gf, v0.x[1], v1.x[1], v3.x[1], v0.x[2], v1.x[2], v3.x[2], v0.x[3], v1.x[3], v3.x[3]);
    uint8_t d3 = det3(gf, v0.x[1], v1.x[1], v2.x[1], v0.x[2], v1.x[2], v2.x[2], v0.x[3], v1.x[3], v2.x[3]);
    return gf.add[gf.sub[gf.mul[v0.x[0]][d0]][gf.mul[v1.x[0]][d1]]][gf.sub[gf.mul[v2.x[0]][d2]][gf.mul[v3.x[0]][d3]]] != 0;
}

static std::vector<std::vector<uint8_t>> expand_cphf(
    const GF& gf, const std::vector<VecT>& alpha,
    const std::vector<std::vector<uint8_t>>& P, int t, int k, bool affine) {
    int q = gf.q, m = static_cast<int>(P.size()), qt = 1;
    for (int i = 0; i < t; ++i) qt *= q;
    std::vector<std::vector<uint8_t>> rows;
    if (affine) {
        rows.reserve(q + m * (qt - q));
        for (int c = 0; c < q; ++c) rows.emplace_back(k, static_cast<uint8_t>(c));
    } else {
        rows.reserve(1 + m * (qt - 1));
        rows.emplace_back(k, 0);
    }
    for (int r = 0; r < m; ++r) {
        for (int b = 0; b < qt; ++b) {
            uint8_t beta[4]{}; int tmp = b;
            for (int d = 0; d < t; ++d) { beta[d] = static_cast<uint8_t>(tmp % q); tmp /= q; }
            if (affine) {
                bool tz = true; for (int d = 1; d < t; ++d) if (beta[d] != 0) tz = false;
                if (tz) continue;
            } else if (b == 0) continue;
            std::vector<uint8_t> row(k);
            for (int col = 0; col < k; ++col) {
                const VecT& h = alpha[P[r][col]];
                uint8_t acc = 0;
                for (int d = 0; d < t; ++d) acc = gf.add[acc][gf.mul[beta[d]][h.x[d]]];
                row[col] = acc;
            }
            rows.push_back(std::move(row));
        }
    }
    return rows;
}

int main(int argc, char** argv) {
    if (argc < 9) {
        std::cerr << "Usage: syndicate_cphf_v62 <t> <k> <q> <m> <affine|proj> <max_sec> <threads> <out_json> [--save-best]\n";
        return 1;
    }
    const int t = std::stoi(argv[1]);
    const int k = std::stoi(argv[2]);
    const int q = std::stoi(argv[3]);
    const int m = std::stoi(argv[4]);
    const bool affine = (std::string(argv[5]) == "affine");
    const double max_sec = std::stod(argv[6]);
    const int threads = std::max(1, std::stoi(argv[7]));
    const std::string out_json = argv[8];
    const bool save_best = (argc >= 10 && std::string(argv[9]) == "--save-best");

    const GF gf(q);
    const auto alpha = build_alphabet(t, q, affine);
    const int A = static_cast<int>(alpha.size());

    std::vector<uint8_t> ok3;
    if (t == 3) {
        ok3.assign(A * A * A, 0);
        for (int a = 0; a < A; ++a)
            for (int b = 0; b < A; ++b)
                for (int c = 0; c < A; ++c)
                    ok3[(a * A + b) * A + c] = full_rank_3(gf, alpha[a], alpha[b], alpha[c]) ? 1 : 0;
    }

    struct Sub3 { uint16_t a, b, c; };
    struct Sub4 { uint16_t a, b, c, d; };
    std::vector<Sub3> subs3;
    std::vector<Sub4> subs4;
    std::vector<std::vector<int>> col_subs(k);

    int num_subs = 0;
    if (t == 3) {
        num_subs = k * (k - 1) * (k - 2) / 6;
        subs3.reserve(num_subs);
        int id = 0;
        for (int a = 0; a < k; ++a)
            for (int b = a + 1; b < k; ++b)
                for (int c = b + 1; c < k; ++c) {
                    subs3.push_back({static_cast<uint16_t>(a), static_cast<uint16_t>(b), static_cast<uint16_t>(c)});
                    col_subs[a].push_back(id); col_subs[b].push_back(id); col_subs[c].push_back(id); ++id;
                }
    } else {
        num_subs = k * (k - 1) * (k - 2) * (k - 3) / 24;
        subs4.reserve(num_subs);
        int id = 0;
        for (int a = 0; a < k; ++a)
            for (int b = a + 1; b < k; ++b)
                for (int c = b + 1; c < k; ++c)
                    for (int d = c + 1; d < k; ++d) {
                        subs4.push_back({static_cast<uint16_t>(a), static_cast<uint16_t>(b),
                                         static_cast<uint16_t>(c), static_cast<uint16_t>(d)});
                        col_subs[a].push_back(id); col_subs[b].push_back(id);
                        col_subs[c].push_back(id); col_subs[d].push_back(id); ++id;
                    }
    }

    auto check_sub = [&](const std::vector<uint8_t>& row, int sid) -> bool {
        if (t == 3) {
            const auto& s = subs3[sid];
            return ok3[(row[s.a] * A + row[s.b]) * A + row[s.c]] != 0;
        }
        const auto& s = subs4[sid];
        return full_rank_4(gf, alpha[row[s.a]], alpha[row[s.b]], alpha[row[s.c]], alpha[row[s.d]], affine);
    };

    auto check_sub_with = [&](const std::vector<uint8_t>& row, int sid, int col, uint8_t nv) -> bool {
        if (t == 3) {
            const auto& s = subs3[sid];
            return ok3[(((s.a == col ? nv : row[s.a]) * A + (s.b == col ? nv : row[s.b])) * A) + (s.c == col ? nv : row[s.c])] != 0;
        }
        const auto& s = subs4[sid];
        return full_rank_4(gf,
            alpha[s.a == col ? nv : row[s.a]], alpha[s.b == col ? nv : row[s.b]],
            alpha[s.c == col ? nv : row[s.c]], alpha[s.d == col ? nv : row[s.d]], affine);
    };

    const auto t_start = std::chrono::steady_clock::now();
    std::atomic<bool> found{false};
    std::atomic<int> global_best_unc{num_subs + 1};
    std::mutex sol_mtx;
    std::vector<std::vector<uint8_t>> best_P;
    int best_worker = -1;

    auto worker = [&](int tid) {
        std::mt19937_64 rng(0x9E3779B97F4A7C15ULL ^ (static_cast<uint64_t>(tid + 1) * 0xBF58476D1CE4E5B9ULL) ^ (k * 257 + m * 31));
        std::vector<std::vector<uint8_t>> P(m, std::vector<uint8_t>(k, 0));
        std::vector<uint8_t> cover_cnt(num_subs, 0);
        std::vector<uint16_t> wgt(num_subs, 1);
        std::vector<int> unc_list; unc_list.reserve(num_subs);
        std::vector<int> unc_pos(num_subs, -1);
        std::vector<uint32_t> tabu(m * k * A, 0);

        auto add_unc = [&](int sid) {
            if (unc_pos[sid] == -1) { unc_pos[sid] = static_cast<int>(unc_list.size()); unc_list.push_back(sid); }
        };
        auto rem_unc = [&](int sid) {
            int p = unc_pos[sid];
            if (p != -1) {
                int last = unc_list.back(); unc_list[p] = last; unc_pos[last] = p;
                unc_list.pop_back(); unc_pos[sid] = -1;
            }
        };

        int restart = 0;
        while (!found.load(std::memory_order_relaxed)) {
            if (std::chrono::duration<double>(std::chrono::steady_clock::now() - t_start).count() >= max_sec) break;
            for (int r = 0; r < m; ++r)
                for (int c = 0; c < k; ++c) P[r][c] = static_cast<uint8_t>(rng() % A);
            if (restart % 2 == 0)
                for (int c = 0; c < k; ++c) P[0][c] = static_cast<uint8_t>((c + tid + restart) % A);

            std::fill(cover_cnt.begin(), cover_cnt.end(), 0);
            std::fill(wgt.begin(), wgt.end(), 1);
            unc_list.clear();
            std::fill(unc_pos.begin(), unc_pos.end(), -1);
            std::fill(tabu.begin(), tabu.end(), 0);

            for (int sid = 0; sid < num_subs; ++sid) {
                uint8_t cnt = 0;
                for (int r = 0; r < m; ++r) if (check_sub(P[r], sid)) ++cnt;
                cover_cnt[sid] = cnt;
                if (cnt == 0) add_unc(sid);
            }

            int best_local = static_cast<int>(unc_list.size());
            if (best_local < global_best_unc.load(std::memory_order_relaxed)) {
                std::lock_guard<std::mutex> lk(sol_mtx);
                if (best_local < global_best_unc.load()) {
                    global_best_unc.store(best_local);
                    best_P = P; best_worker = tid;
                }
            }

            int stale = 0;
            const int max_stale = std::max(3000, m * k * 14);
            const uint32_t tenure_base = std::max<uint32_t>(4, static_cast<uint32_t>(std::min(20, m * k / 10)));
            uint32_t iter = 0;

            while (!found.load(std::memory_order_relaxed) && !unc_list.empty()) {
                if ((iter & 63) == 0 &&
                    std::chrono::duration<double>(std::chrono::steady_clock::now() - t_start).count() >= max_sec) break;
                ++iter;

                int target_sid = unc_list[rng() % unc_list.size()];
                uint16_t cols[4];
                if (t == 3) { cols[0] = subs3[target_sid].a; cols[1] = subs3[target_sid].b; cols[2] = subs3[target_sid].c; }
                else { cols[0] = subs4[target_sid].a; cols[1] = subs4[target_sid].b; cols[2] = subs4[target_sid].c; cols[3] = subs4[target_sid].d; }

                int64_t best_wdelta = (1LL << 60);
                int best_raw_delta = 1e9;
                int best_r = -1, best_c = -1, best_v = -1, tie_cnt = 0;

                for (int r = 0; r < m; ++r) {
                    const auto& row = P[r];
                    for (int ci = 0; ci < t; ++ci) {
                        int col = cols[ci];
                        uint8_t old_v = row[col];
                        const auto& inc = col_subs[col];
                        for (int val = 0; val < A; ++val) {
                            if (val == old_v) continue;
                            if (!check_sub_with(row, target_sid, col, static_cast<uint8_t>(val))) continue;
                            bool is_tabu = (tabu[(r * k + col) * A + val] > iter);
                            int64_t wdelta = 0;
                            int rdelta = 0;
                            for (int sid : inc) {
                                uint8_t cc = cover_cnt[sid];
                                if (cc > 1) continue;
                                bool old_ok = check_sub(row, sid);
                                bool new_ok = check_sub_with(row, sid, col, static_cast<uint8_t>(val));
                                if (cc == 0 && new_ok) { wdelta -= wgt[sid]; --rdelta; }
                                else if (cc == 1 && old_ok && !new_ok) { wdelta += wgt[sid]; ++rdelta; }
                            }
                            int new_unc = static_cast<int>(unc_list.size()) + rdelta;
                            if (is_tabu && new_unc >= best_local) continue;

                            if (wdelta < best_wdelta || (wdelta == best_wdelta && rdelta < best_raw_delta)) {
                                best_wdelta = wdelta; best_raw_delta = rdelta;
                                best_r = r; best_c = col; best_v = val; tie_cnt = 1;
                            } else if (wdelta == best_wdelta && rdelta == best_raw_delta) {
                                ++tie_cnt;
                                if ((rng() % tie_cnt) == 0) { best_r = r; best_c = col; best_v = val; }
                            }
                        }
                    }
                }

                if (best_r == -1) {
                    best_r = static_cast<int>(rng() % m);
                    best_c = cols[rng() % t];
                    best_v = static_cast<int>((P[best_r][best_c] + 1 + (rng() % (A - 1))) % A);
                }

                uint8_t old_v = P[best_r][best_c];
                tabu[(best_r * k + best_c) * A + old_v] = iter + tenure_base + static_cast<uint32_t>(rng() % 7);
                auto& row = P[best_r];
                for (int sid : col_subs[best_c]) {
                    bool old_ok = check_sub(row, sid);
                    bool new_ok = check_sub_with(row, sid, best_c, static_cast<uint8_t>(best_v));
                    if (old_ok != new_ok) {
                        if (new_ok) { if (cover_cnt[sid] == 0) rem_unc(sid); ++cover_cnt[sid]; }
                        else { --cover_cnt[sid]; if (cover_cnt[sid] == 0) add_unc(sid); }
                    }
                }
                row[best_c] = static_cast<uint8_t>(best_v);

                int cur_unc = static_cast<int>(unc_list.size());
                if (cur_unc < best_local) {
                    best_local = cur_unc;
                    stale = 0;
                    if (cur_unc < global_best_unc.load(std::memory_order_relaxed)) {
                        std::lock_guard<std::mutex> lk(sol_mtx);
                        if (cur_unc < global_best_unc.load()) {
                            global_best_unc.store(cur_unc);
                            best_P = P; best_worker = tid;
                        }
                    }
                } else {
                    ++stale;
                    // Capped PAWS weight bump every 128 stale moves
                    if ((stale & 127) == 0 && !unc_list.empty()) {
                        bool halve = false;
                        for (int sid : unc_list) {
                            if (wgt[sid] < 32) ++wgt[sid];
                            if (wgt[sid] >= 32) halve = true;
                        }
                        if (halve) for (auto& w : wgt) w = std::max<uint16_t>(1, w >> 1);
                    }
                    if (stale >= max_stale) break;
                }
            }

            if (unc_list.empty()) {
                bool expected = false;
                if (found.compare_exchange_strong(expected, true)) {
                    std::lock_guard<std::mutex> lk(sol_mtx);
                    global_best_unc.store(0);
                    best_P = P; best_worker = tid;
                }
                break;
            }
            ++restart;
        }
    };

    std::vector<std::thread> pool;
    for (int i = 0; i < threads; ++i) pool.emplace_back(worker, i);
    for (auto& th : pool) th.join();

    double elapsed = std::chrono::duration<double>(std::chrono::steady_clock::now() - t_start).count();
    int gbest = global_best_unc.load();
    if (!found.load() && (!save_best || best_P.empty())) {
        std::cout << "CPHF_MISS t=" << t << " k=" << k << " q=" << q << " m=" << m
                  << " mode=" << (affine ? "affine" : "proj")
                  << " best_unc=" << gbest << "/" << num_subs
                  << " time=" << elapsed << "s\n";
        return 2;
    }

    auto ca = expand_cphf(gf, alpha, best_P, t, k, affine);
    int N = static_cast<int>(ca.size());

    std::ofstream ofs(out_json);
    ofs << "{\n"
        << "  \"t\": " << t << ",\n"
        << "  \"k\": " << k << ",\n"
        << "  \"v\": " << q << ",\n"
        << "  \"N\": " << N << ",\n"
        << "  \"cphf_rows\": " << m << ",\n"
        << "  \"cphf_uncovered_subsets\": " << gbest << ",\n"
        << "  \"mode\": \"" << (affine ? "affine_cphf" : "proj_cphf") << "\",\n"
        << "  \"method\": \"syndicate_cphf_v62_" << (affine ? "affine" : "proj") << "_m" << m << "\",\n"
        << "  \"elapsed_sec\": " << elapsed << ",\n"
        << "  \"rows\": [\n";
    for (int r = 0; r < N; ++r) {
        ofs << "    [";
        for (int c = 0; c < k; ++c) ofs << static_cast<int>(ca[r][c]) << (c + 1 < k ? "," : "");
        ofs << "]" << (r + 1 < N ? "," : "") << "\n";
    }
    ofs << "  ]\n}\n";
    ofs.close();

    if (found.load()) {
        std::cout << "CPHF_SOLVED CA(" << N << "; " << t << ", " << k << ", " << q << ")"
                  << " m=" << m << " mode=" << (affine ? "affine" : "proj")
                  << " worker=" << best_worker << " time=" << elapsed << "s\n";
        return 0;
    } else {
        std::cout << "CPHF_NEAR CA(" << N << "; " << t << ", " << k << ", " << q << ")"
                  << " m=" << m << " mode=" << (affine ? "affine" : "proj")
                  << " best_unc=" << gbest << "/" << num_subs
                  << " worker=" << best_worker << " time=" << elapsed << "s\n";
        return 2;
    }
}
