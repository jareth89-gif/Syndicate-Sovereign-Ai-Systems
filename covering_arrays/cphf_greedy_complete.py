#!/usr/bin/env python3
"""
Portable 3-Stage CPHF Greedy Missing-Tuple Completion Engine (Software Track v6.2+).
Given a near-CPHF JSON (covering 99.9%+ of all t-tuples), computes the exact set of uncovered
t-tuples and greedily appends completion rows maximizing newly covered missing tuples, then
verifies 100% coverage via ca_verifier.py.

Usage:
  python cphf_greedy_complete.py <in_seed.json> <out_ca.json> [--trials 20] [--seed 42]
"""
import argparse
import itertools
import json
import pathlib
import random
import sys
import time

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import ca_verifier  # noqa: E402


def find_missing_tuples(rows, t, v):
    k = len(rows[0])
    vt = v ** t
    missing = []
    cols_data = [[r[c] for r in rows] for c in range(k)]
    N = len(rows)
    for combo in itertools.combinations(range(k), t):
        seen = bytearray(vt)
        if t == 3:
            a, b, c = cols_data[combo[0]], cols_data[combo[1]], cols_data[combo[2]]
            v2 = v * v
            for i in range(N):
                seen[a[i] * v2 + b[i] * v + c[i]] = 1
        else:
            a, b, c, d = cols_data[combo[0]], cols_data[combo[1]], cols_data[combo[2]], cols_data[combo[3]]
            v2 = v * v
            v3 = v2 * v
            for i in range(N):
                seen[a[i] * v3 + b[i] * v2 + c[i] * v + d[i]] = 1
        if sum(seen) < vt:
            for code in range(vt):
                if not seen[code]:
                    tup = []
                    tmp = code
                    for _ in range(t):
                        tup.append(tmp % v)
                        tmp //= v
                    tup.reverse()
                    missing.append((combo, tuple(tup)))
    return missing


def greedy_complete_rows(missing, k, v, trials=20, seed=42):
    rng = random.Random(seed)
    best_extra = None
    for tr in range(trials):
        rem = list(missing)
        extra = []
        while rem:
            seed_item = rem[0] if tr == 0 else rem[rng.randrange(len(rem))]
            row = [-1] * k
            for col, val in zip(seed_item[0], seed_item[1]):
                row[col] = val
            active_cols = sorted({c for combo, _ in rem for c in combo if row[c] == -1})
            if tr > 0:
                rng.shuffle(active_cols)
            compat = [it for it in rem if all(row[c] == -1 or row[c] == val for c, val in zip(it[0], it[1]))]
            for col in active_cols:
                best_val, best_score = 0, -1
                for val in range(v):
                    comp_hits, still_compat = 0, 0
                    for combo, tup in compat:
                        ok = True
                        unassigned = 0
                        for cc, vv in zip(combo, tup):
                            rv = val if cc == col else row[cc]
                            if rv == -1:
                                unassigned += 1
                            elif rv != vv:
                                ok = False
                                break
                        if ok:
                            still_compat += 1
                            if unassigned == 0:
                                comp_hits += 1
                    sc = comp_hits * 1000 + still_compat
                    if sc > best_score:
                        best_score = sc
                        best_val = val
                row[col] = best_val
                compat = [it for it in compat if all(row[c] == -1 or row[c] == val for c, val in zip(it[0], it[1]))]
            row = [0 if x == -1 else x for x in row]
            extra.append(row)
            rem = [it for it in rem if not all(row[c] == val for c, val in zip(it[0], it[1]))]
            if best_extra is not None and len(extra) >= len(best_extra):
                break
        if best_extra is None or len(extra) < len(best_extra):
            best_extra = extra
    return best_extra


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("in_json")
    ap.add_argument("out_json")
    ap.add_argument("--trials", type=int, default=20)
    ap.add_argument("--seed", type=int, default=42)
    args = ap.parse_args()

    d = json.loads(pathlib.Path(args.in_json).read_text(encoding="utf-8"))
    t, k, v = int(d["t"]), int(d["k"]), int(d["v"])
    rows = d.get("rows") or d.get("matrix") or d["array"]
    t0 = time.time()
    missing = find_missing_tuples(rows, t, v)
    extra = greedy_complete_rows(missing, k, v, trials=args.trials, seed=args.seed) if missing else []
    full_rows = rows + extra
    ver = ca_verifier.verify_ca(full_rows, t, v)
    if not ver["ok"]:
        print("VERIFICATION_FAILED:", ver)
        sys.exit(1)
    out = {
        "t": t, "k": k, "v": v, "N": len(full_rows),
        "method": f"cphf_3stage_greedy_N{len(rows)}_plus{len(extra)}",
        "rows": full_rows,
    }
    pathlib.Path(args.out_json).write_text(json.dumps(out), encoding="utf-8")
    print(f"GREEDY_COMPLETE_PASS CA({len(full_rows)};{t},{k},{v}) miss={len(missing)} +{len(extra)} ({ver['covered']}/{ver['total_tuples']}) {time.time()-t0:.2f}s")


if __name__ == "__main__":
    main()
