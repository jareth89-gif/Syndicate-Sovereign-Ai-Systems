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

try:
    import numpy as _np
except ImportError:
    _np = None


def _verify_ca_stdlib(rows, t, v):
    N = len(rows)
    k = len(rows[0])
    cols = list(zip(*rows))
    full = v ** t
    total = covered = 0
    first_missing = None
    for combo in itertools.combinations(range(k), t):
        cs = [cols[c] for c in combo]
        seen = set(zip(*cs))
        total += full
        covered += len(seen)
        if len(seen) < full and first_missing is None:
            for vals in itertools.product(range(v), repeat=t):
                if vals not in seen:
                    first_missing = {"columns": combo, "values": vals}
                    break
    return {"ok": covered == total, "N": N, "k": k, "v": v, "t": t,
            "total_tuples": total, "covered": covered, "missing": total - covered,
            "coverage": 100.0 * covered / total, "first_missing": first_missing}


def _verify_ca_numpy(rows, t, v):
    arr = _np.asarray(rows, dtype=_np.uint32)
    N, k = arr.shape
    full = v ** t
    cols = [_np.ascontiguousarray(arr[:, c]) for c in range(k)]
    powers = [v ** (t - 1 - p) for p in range(t)]
    total = covered = 0
    first_missing = None
    seen = _np.empty(full, dtype=_np.bool_)

    def _record_missing(combo):
        nonlocal covered, first_missing
        cnt = int(seen.sum())
        covered += cnt
        if first_missing is None:
            idx = int(_np.flatnonzero(~seen)[0])
            vals = []
            rem = idx
            for p in powers:
                vals.append(rem // p)
                rem %= p
            first_missing = {"columns": combo, "values": tuple(vals)}

    if t == 2:
        for i in range(k - 1):
            a0 = cols[i] * v
            for j in range(i + 1, k):
                seen[:] = False
                seen[a0 + cols[j]] = True
                total += full
                if seen.all():
                    covered += full
                else:
                    _record_missing((i, j))
    elif t == 3:
        for i in range(k - 2):
            a0 = cols[i] * v
            for j in range(i + 1, k - 1):
                p2 = (a0 + cols[j]) * v
                for l in range(j + 1, k):
                    seen[:] = False
                    seen[p2 + cols[l]] = True
                    total += full
                    if seen.all():
                        covered += full
                    else:
                        _record_missing((i, j, l))
    elif t == 4:
        for i in range(k - 3):
            a0 = cols[i] * v
            for j in range(i + 1, k - 2):
                p2 = (a0 + cols[j]) * v
                for l in range(j + 1, k - 1):
                    p3 = (p2 + cols[l]) * v
                    for m in range(l + 1, k):
                        seen[:] = False
                        seen[p3 + cols[m]] = True
                        total += full
                        if seen.all():
                            covered += full
                        else:
                            _record_missing((i, j, l, m))
    elif t == 5:
        for i in range(k - 4):
            a0 = cols[i] * v
            for j in range(i + 1, k - 3):
                p2 = (a0 + cols[j]) * v
                for l in range(j + 1, k - 2):
                    p3 = (p2 + cols[l]) * v
                    for m in range(l + 1, k - 1):
                        p4 = (p3 + cols[m]) * v
                        for q in range(m + 1, k):
                            seen[:] = False
                            seen[p4 + cols[q]] = True
                            total += full
                            if seen.all():
                                covered += full
                            else:
                                _record_missing((i, j, l, m, q))
    else:
        for combo in itertools.combinations(range(k), t):
            code = cols[combo[0]] * v
            for p in range(1, t - 1):
                code = (code + cols[combo[p]]) * v
            code = code + cols[combo[-1]]
            seen[:] = False
            seen[code] = True
            total += full
            if seen.all():
                covered += full
            else:
                _record_missing(combo)

    return {"ok": covered == total, "N": int(N), "k": int(k), "v": int(v), "t": int(t),
            "total_tuples": int(total), "covered": int(covered), "missing": int(total - covered),
            "coverage": 100.0 * covered / total, "first_missing": first_missing}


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

    if _np is not None and (v ** t) <= 1_000_000:
        return _verify_ca_numpy(rows, t, v)
    return _verify_ca_stdlib(rows, t, v)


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

    # cross-check stdlib and numpy backends if numpy is available
    if _np is not None:
        check(_verify_ca_stdlib(ev5, 4, 2) == _verify_ca_numpy(ev5, 4, 2), "stdlib == numpy on valid CA(16;4,5,2)")
        check(_verify_ca_stdlib(bad, 2, 3) == _verify_ca_numpy(bad, 2, 3), "stdlib == numpy on corrupted CA(9;2,4,3)")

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
