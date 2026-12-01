// Copyright (c) 2026 Anthony — The Syndicate. All Rights Reserved.

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <numeric>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

using Clock = std::chrono::steady_clock;

struct Solver {
    int t, k, v, n;
    double seconds;
    uint64_t seed;
    std::mt19937_64 rng;
    std::vector<std::vector<int>> combos;
    std::vector<std::vector<int>> containing;
    std::vector<int> offset, count;
    std::vector<std::vector<int>> a, best_a;
    std::vector<std::vector<uint64_t>> tabu_until;
    int uncovered = 0, best_uncovered = std::numeric_limits<int>::max();
    uint64_t iterations = 0;

    Solver(int tt, int kk, int vv, int nn, double ss, uint64_t sd)
        : t(tt), k(kk), v(vv), n(nn), seconds(ss), seed(sd), rng(sd), containing(kk) {
        build_combos();
        uint64_t tuples = 1;
        for (int i = 0; i < t; ++i) {
            if (tuples > 50000000ULL / static_cast<uint64_t>(v))
                throw std::runtime_error("tuple space too large");
            tuples *= static_cast<uint64_t>(v);
        }
        offset.resize(combos.size());
        for (size_t i = 0; i < combos.size(); ++i) offset[i] = static_cast<int>(i * tuples);
        count.assign(combos.size() * tuples, 0);
        a.assign(n, std::vector<int>(k));
        best_a = a;
        tabu_until.assign(n, std::vector<uint64_t>(k, 0));
    }

    void build_combos() {
        std::vector<int> cur;
        auto rec = [&](auto&& self, int next) -> void {
            if (static_cast<int>(cur.size()) == t) {
                int id = static_cast<int>(combos.size());
                combos.push_back(cur);
                for (int c : cur) containing[c].push_back(id);
                return;
            }
            for (int c = next; c <= k - (t - static_cast<int>(cur.size())); ++c) {
                cur.push_back(c); self(self, c + 1); cur.pop_back();
            }
        };
        rec(rec, 0);
    }

    int tuple_id(int row, int ci) const {
        int code = 0;
        for (int c : combos[ci]) code = code * v + a[row][c];
        return offset[ci] + code;
    }

    void initialize() {
        std::uniform_int_distribution<int> val(0, v - 1);
        for (int r = 0; r < n; ++r)
            for (int c = 0; c < k; ++c) a[r][c] = val(rng);
        std::fill(count.begin(), count.end(), 0);
        for (int r = 0; r < n; ++r)
            for (size_t ci = 0; ci < combos.size(); ++ci) ++count[tuple_id(r, static_cast<int>(ci))];
        uncovered = static_cast<int>(std::count(count.begin(), count.end(), 0));
        remember_best();
    }

    void remember_best() {
        if (uncovered < best_uncovered) { best_uncovered = uncovered; best_a = a; }
    }

    void set_cell(int r, int c, int nv) {
        int ov = a[r][c];
        if (ov == nv) return;
        for (int ci : containing[c]) {
            int id = tuple_id(r, ci);
            if (count[id]-- == 1) ++uncovered;
        }
        a[r][c] = nv;
        for (int ci : containing[c]) {
            int id = tuple_id(r, ci);
            if (count[id]++ == 0) --uncovered;
        }
    }

    int random_missing() {
        std::uniform_int_distribution<int> start(0, static_cast<int>(count.size()) - 1);
        int p = start(rng);
        for (size_t z = 0; z < count.size(); ++z) {
            int q = (p + static_cast<int>(z)) % static_cast<int>(count.size());
            if (count[q] == 0) return q;
        }
        return -1;
    }

    std::vector<int> decode_values(int missing_id, int& ci) const {
        int tuple_count = static_cast<int>(count.size() / combos.size());
        ci = missing_id / tuple_count;
        int code = missing_id % tuple_count;
        std::vector<int> vals(t);
        for (int p = t - 1; p >= 0; --p) { vals[p] = code % v; code /= v; }
        return vals;
    }

    struct Move { int row = -1, ci = -1, score = std::numeric_limits<int>::max(); std::vector<int> vals; bool tabu = false; };

    Move choose_move() {
        int miss = random_missing(), ci = 0;
        auto vals = decode_values(miss, ci);
        Move best;
        std::vector<int> rows(n); std::iota(rows.begin(), rows.end(), 0);
        std::shuffle(rows.begin(), rows.end(), rng);
        for (int r : rows) {
            std::vector<int> old(t);
            bool is_tabu = false;
            for (int p = 0; p < t; ++p) {
                int c = combos[ci][p]; old[p] = a[r][c];
                if (old[p] != vals[p] && tabu_until[r][c] > iterations) is_tabu = true;
                set_cell(r, c, vals[p]);
            }
            int score = uncovered;
            for (int p = t - 1; p >= 0; --p) set_cell(r, combos[ci][p], old[p]);
            bool aspiration = score < best_uncovered;
            if ((!is_tabu || aspiration) && (score < best.score || (score == best.score && (rng() & 1))))
                best = {r, ci, score, vals, is_tabu};
        }
        return best;
    }

    void solve() {
        initialize();
        auto begin = Clock::now();
        auto deadline = begin + std::chrono::duration_cast<Clock::duration>(std::chrono::duration<double>(seconds));
        std::uniform_real_distribution<double> unit(0.0, 1.0);
        uint64_t stale = 0;
        while (Clock::now() < deadline && best_uncovered > 0) {
            ++iterations;
            int before = uncovered;
            Move m = choose_move();
            if (m.row < 0) break;
            std::vector<int> old(t);
            for (int p = 0; p < t; ++p) old[p] = a[m.row][combos[m.ci][p]];

            double elapsed = std::chrono::duration<double>(Clock::now() - begin).count();
            double temp = std::max(0.08, 2.5 * (1.0 - elapsed / seconds));
            bool accept = m.score <= before || unit(rng) < std::exp((before - m.score) / temp);
            if (accept) {
                for (int p = 0; p < t; ++p) {
                    int c = combos[m.ci][p];
                    if (old[p] != m.vals[p]) {
                        set_cell(m.row, c, m.vals[p]);
                        tabu_until[m.row][c] = iterations + 5 + (rng() % 13);
                    }
                }
                int prior_best = best_uncovered;
                remember_best();
                stale = best_uncovered < prior_best ? 0 : stale + 1;
            } else ++stale;

            if (stale > static_cast<uint64_t>(2000 + 20 * n * k)) {
                a = best_a;
                std::fill(count.begin(), count.end(), 0);
                for (int r = 0; r < n; ++r)
                    for (size_t x = 0; x < combos.size(); ++x) ++count[tuple_id(r, static_cast<int>(x))];
                uncovered = static_cast<int>(std::count(count.begin(), count.end(), 0));
                std::uniform_int_distribution<int> rr(0, n - 1), cc(0, k - 1), vv(0, v - 1);
                for (int z = 0; z < std::max(1, n * k / 12); ++z) set_cell(rr(rng), cc(rng), vv(rng));
                stale = 0;
            }
        }
        a = best_a;
        uncovered = best_uncovered;
    }

    void write_json(const std::string& path, double elapsed) const {
        std::ofstream out(path, std::ios::binary);
        if (!out) throw std::runtime_error("cannot open output JSON");
        out << "{\n  \"t\": " << t << ", \"k\": " << k << ", \"v\": " << v
            << ", \"N\": " << n << ",\n  \"seed\": " << seed
            << ", \"elapsed_seconds\": " << std::fixed << std::setprecision(6) << elapsed
            << ", \"iterations\": " << iterations << ",\n  \"uncovered\": " << best_uncovered
            << ", \"verified\": " << (best_uncovered == 0 ? "true" : "false") << ",\n  \"array\": [\n";
        for (int r = 0; r < n; ++r) {
            out << "    [";
            for (int c = 0; c < k; ++c) { if (c) out << ", "; out << best_a[r][c]; }
            out << "]" << (r + 1 == n ? "\n" : ",\n");
        }
        out << "  ]\n}\n";
    }
};

int main(int argc, char** argv) {
#ifdef _WIN32
    SetPriorityClass(GetCurrentProcess(), BELOW_NORMAL_PRIORITY_CLASS);
#endif
    if (argc != 8) {
        std::cerr << "usage: syndicate_ca_solver.exe t k v N secs seed out_json\n";
        return 64;
    }
    try {
        int t = std::stoi(argv[1]), k = std::stoi(argv[2]), v = std::stoi(argv[3]), n = std::stoi(argv[4]);
        double secs = std::stod(argv[5]); uint64_t seed = std::stoull(argv[6]);
        if (t < 1 || k < t || v < 2 || n < 1 || secs <= 0) throw std::runtime_error("invalid parameters");
        Solver solver(t, k, v, n, secs, seed);
        auto start = Clock::now(); solver.solve();
        double elapsed = std::chrono::duration<double>(Clock::now() - start).count();
        solver.write_json(argv[7], elapsed);
        std::cout << "uncovered=" << solver.best_uncovered << " iterations=" << solver.iterations
                  << " elapsed=" << std::fixed << std::setprecision(3) << elapsed << "s\n";
        return solver.best_uncovered == 0 ? 0 : 2;
    } catch (const std::exception& e) {
        std::cerr << "error: " << e.what() << '\n'; return 1;
    }
}
