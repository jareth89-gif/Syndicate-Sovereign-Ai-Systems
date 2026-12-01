# Copyright (c) 2026 Anthony — The Syndicate. All Rights Reserved.
"""Covering array verifier: checks CA(N; t, k, v) for 100% t-way tuple coverage (t=2..6).

Matrix file: one row per line, symbols as ints 0..v-1 separated by spaces/commas/tabs
(or a single run of digits per row when v<=10). Lines starting with '#' are ignored.

Usage:
  python ca_verifier.py <matrix_file> -t T [-v V]
  python ca_verifier.py --self-test
Exit code 0 iff coverage is 100% and the matrix is well-formed.
"""
import itertools
import re
import sys


def load_matrix(path):
    rows = []
    with open(path, "r") as f:
        for line in f:
            s = line.strip()
            if not s or s.startswith("#"):
                continue
            toks = [x for x in re.split(r"[\s,;]+", s) if x]
            if len(toks) == 1 and toks[0].isdigit() and len(toks[0]) > 1:
                toks = list(toks[0])
            rows.append([int(x) for x in toks])
    return rows


def verify_ca(rows, t, v=None):
    """Returns dict: ok, N, k, v, t, total_tuples, covered, missing, coverage, first_missing."""
    if not 2 <= t <= 6:
        raise ValueError("t must be in 2..6")
    N = len(rows)
    if N == 0:
        raise ValueError("empty matrix")
    k = len(rows[0])
    if any(len(r) != k for r in rows):
        raise ValueError("ragged matrix (rows differ in length)")
    if k < t:
        raise ValueError("k=%d < t=%d" % (k, t))
    maxsym = max(max(r) for r in rows)
    if v is None:
        v = maxsym + 1
    if min(min(r) for r in rows) < 0 or maxsym >= v:
        raise ValueError("symbol out of range 0..%d" % (v - 1))

    cols = list(zip(*rows))
    full = v ** t
    weights = [v ** i for i in range(t)]
    total = covered = 0
    first_missing = None
    for combo in itertools.combinations(range(k), t):
        cs = [cols[c] for c in combo]
        seen = set()
        for r in range(N):
            code = 0
            for w, c in zip(weights, cs):
                code += w * c[r]
            seen.add(code)
            if len(seen) == full:
                break
        total += full
        covered += len(seen)
        if len(seen) < full and first_missing is None:
            for code in range(full):
                if code not in seen:
                    vals = tuple((code // w) % v for w in weights)
                    first_missing = {"columns": combo, "values": vals}
                    break
    return {"ok": covered == total, "N": N, "k": k, "v": v, "t": t,
            "total_tuples": total, "covered": covered, "missing": total - covered,
            "coverage": 100.0 * covered / total, "first_missing": first_missing}


def fmt(res):
    s = "CA(%d; %d, %d, %d): %d/%d t-tuples covered (%.4f%%) -> %s" % (
        res["N"], res["t"], res["k"], res["v"], res["covered"], res["total_tuples"],
        res["coverage"], "VALID" if res["ok"] else "INVALID")
    if res["first_missing"]:
        s += "  first missing: cols=%s vals=%s" % (res["first_missing"]["columns"],
                                                   res["first_missing"]["values"])
    return s


def self_test():
    ok = True

    def check(cond, msg):
        nonlocal ok
        print(("PASS " if cond else "FAIL ") + msg)
        ok &= bool(cond)

    # CA(4; 2, 3, 2)
    ca4 = [[0, 0, 0], [0, 1, 1], [1, 0, 1], [1, 1, 0]]
    check(verify_ca(ca4, 2)["ok"], "CA(4;2,3,2) valid")
    check(not verify_ca(ca4[:3], 2)["ok"], "CA(3;2,3,2) (row removed) rejected")

    # CA(9; 2, 4, 3) from OA: (a, b, a+b, a+2b) mod 3
    oa9 = [[a, b, (a + b) % 3, (a + 2 * b) % 3] for a in range(3) for b in range(3)]
    r = verify_ca(oa9, 2, 3)
    print(fmt(r))
    check(r["ok"], "CA(9;2,4,3) orthogonal array valid")
    check(not verify_ca(oa9, 3, 3)["ok"], "same matrix fails t=3")
    bad = [row[:] for row in oa9]
    bad[4][3] = (bad[4][3] + 1) % 3
    rb = verify_ca(bad, 2, 3)
    print(fmt(rb))
    check(not rb["ok"] and rb["missing"] > 0, "corrupted CA(9;2,4,3) rejected")

    # CA(8; 3, 4, 2): even-weight 4-bit vectors
    ev = [list(p) for p in itertools.product((0, 1), repeat=4) if sum(p) % 2 == 0]
    r3 = verify_ca(ev, 3, 2)
    print(fmt(r3))
    check(r3["ok"] and r3["N"] == 8, "CA(8;3,4,2) valid")

    # CA(16; 4, 5, 2): even-weight 5-bit vectors (OA of strength 4)
    ev5 = [list(p) for p in itertools.product((0, 1), repeat=5) if sum(p) % 2 == 0]
    r4 = verify_ca(ev5, 4, 2)
    print(fmt(r4))
    check(r4["ok"] and r4["N"] == 16, "CA(16;4,5,2) valid")
    check(not verify_ca(ev5[:-1], 4, 2)["ok"], "CA(15;4,5,2) rejected")

    # malformed input handling
    try:
        verify_ca([[0, 1], [1]], 2)
        check(False, "ragged matrix rejected")
    except ValueError:
        check(True, "ragged matrix rejected")
    try:
        verify_ca([[0, 3], [1, 0]], 2, v=2)
        check(False, "out-of-range symbol rejected")
    except ValueError:
        check(True, "out-of-range symbol rejected")

    print("SELF-TEST", "OK" if ok else "FAILED")
    return 0 if ok else 1


def main(argv):
    if not argv or argv[0] in ("--self-test", "selftest"):
        return self_test()
    path = argv[0]
    t = int(argv[argv.index("-t") + 1]) if "-t" in argv else 2
    v = int(argv[argv.index("-v") + 1]) if "-v" in argv else None
    try:
        res = verify_ca(load_matrix(path), t, v)
    except ValueError as e:
        print("ERROR:", e)
        return 2
    print(fmt(res))
    return 0 if res["ok"] else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
