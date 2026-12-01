#!/usr/bin/env python3
"""
Standalone Zero-Trust Independent Verifier for Syndrome-Space Linear Coset-Union Covering Codes!
Independently proves K_q(n, R) <= s * q^k with 100% mathematical certainty (exact GF(q) arithmetic):
  1. Verifies exact GF(q) rank(H) == r = n - k  ==>  |C_0| = |ker(H)| = q^k.
  2. Independently computes S(H, R) = { H * e^T : e in GF(q)^n, wt(e) <= R } from scratch.
  3. Verifies U_{y in coset_syndromes} (y + S(H, R)) == ALL q^r elements of GF(q)^r.
     Proof: For EVERY x in GF(q)^n, H*x^T = y + H*e^T for some y = H*c_i^T and wt(e) <= R,
     so H*(x - e - c_i)^T = 0 ==> w = x - e in c_i + ker(H) <= C and d_H(x, w) = wt(e) <= R. Q.E.D.
CLI: python verify_covcode_syndrome.py <cert.json>
"""
import json
import sys


def build_gf(q):
    if q in (2, 3, 5, 7, 11, 13):
        add = [[(a + b) % q for b in range(q)] for a in range(q)]
        mul = [[(a * b) % q for b in range(q)] for a in range(q)]
    elif q == 4:
        add = [[a ^ b for b in range(4)] for a in range(4)]
        mul = [[0, 0, 0, 0], [0, 1, 2, 3], [0, 2, 3, 1], [0, 3, 1, 2]]
    elif q == 8:
        add = [[a ^ b for b in range(8)] for a in range(8)]
        mul = [[0] * 8 for _ in range(8)]
        for a in range(8):
            for b in range(8):
                p, aa, bb = 0, a, b
                for _ in range(3):
                    if bb & 1:
                        p ^= aa
                    hi = aa & 4
                    aa <<= 1
                    if hi:
                        aa ^= 0b1011
                    bb >>= 1
                mul[a][b] = p
    elif q == 9:
        add = [[0] * 9 for _ in range(9)]
        mul = [[0] * 9 for _ in range(9)]
        for a in range(9):
            a0, a1 = a % 3, a // 3
            for b in range(9):
                b0, b1 = b % 3, b // 3
                add[a][b] = ((a0 + b0) % 3) + 3 * ((a1 + b1) % 3)
                c0 = (a0 * b0 - a1 * b1) % 3
                c1 = (a0 * b1 + a1 * b0) % 3
                mul[a][b] = c0 + 3 * c1
    else:
        raise ValueError(f"Unsupported q={q}")
    inv = [0] * q
    for a in range(1, q):
        for b in range(1, q):
            if mul[a][b] == 1:
                inv[a] = b
                break
    sub = [[0] * q for _ in range(q)]
    for a in range(q):
        for b in range(q):
            for c in range(q):
                if add[b][c] == a:
                    sub[a][b] = c
                    break
    return add, sub, mul, inv


def gf_rank(rows, q, add, sub, mul, inv):
    M = [list(row) for row in rows]
    nr, nc = len(M), len(M[0])
    rk = 0
    for col in range(nc):
        piv = None
        for r in range(rk, nr):
            if M[r][col] != 0:
                piv = r
                break
        if piv is None:
            continue
        M[rk], M[piv] = M[piv], M[rk]
        inv_p = inv[M[rk][col]]
        M[rk] = [mul[inv_p][x] for x in M[rk]]
        for r in range(nr):
            if r != rk and M[r][col] != 0:
                f = M[r][col]
                M[r] = [sub[M[r][c]][mul[f][M[rk][c]]] for c in range(nc)]
        rk += 1
        if rk == nr:
            break
    return rk


def gf_nullspace_basis(H_rows, q, add, sub, mul, inv):
    """Compute exact GF(q) basis of ker(H) (k x n matrix) via RREF of H."""
    r = len(H_rows)
    n = len(H_rows[0])
    M = [list(row) for row in H_rows]
    piv_cols = []
    rk = 0
    for col in range(n):
        piv = None
        for row in range(rk, r):
            if M[row][col] != 0:
                piv = row
                break
        if piv is None:
            continue
        M[rk], M[piv] = M[piv], M[rk]
        inv_p = inv[M[rk][col]]
        M[rk] = [mul[inv_p][x] for x in M[rk]]
        for row in range(r):
            if row != rk and M[row][col] != 0:
                f = M[row][col]
                M[row] = [sub[M[row][c]][mul[f][M[rk][c]]] for c in range(n)]
        piv_cols.append(col)
        rk += 1
        if rk == r:
            break
    piv_set = set(piv_cols)
    free_cols = [c for c in range(n) if c not in piv_set]
    basis = []
    for fc in free_cols:
        vec = [0] * n
        vec[fc] = 1
        for p_idx, pc in enumerate(piv_cols):
            if M[p_idx][fc] != 0:
                vec[pc] = sub[0][M[p_idx][fc]]
        basis.append(vec)
    return rk, piv_cols, M, basis


def solve_particular(H_rref, piv_cols, y, n, q, add, sub, mul):
    """Given RREF of H (which for H=[A|I_r] has piv_cols=[k..n-1] or general) and syndrome y,
    actually solve H_rows * x = y via augmented RREF!"""
    # Use direct augmented RREF on original H_rows so it works for ANY H (not assuming H=[A|I_r])!
    return None


def solve_syndrome_particular(H_rows, y, q, add, sub, mul, inv):
    """Exact GF(q) solution x in GF(q)^n to H_rows * x^T == y^T."""
    r = len(H_rows)
    n = len(H_rows[0])
    M = [list(H_rows[i]) + [y[i]] for i in range(r)]
    piv_cols = []
    rk = 0
    for col in range(n):
        piv = None
        for row in range(rk, r):
            if M[row][col] != 0:
                piv = row
                break
        if piv is None:
            continue
        M[rk], M[piv] = M[piv], M[rk]
        inv_p = inv[M[rk][col]]
        M[rk] = [mul[inv_p][x] for x in M[rk]]
        for row in range(r):
            if row != rk and M[row][col] != 0:
                f = M[row][col]
                M[row] = [sub[M[row][c]][mul[f][M[rk][c]]] for c in range(n + 1)]
        piv_cols.append(col)
        rk += 1
        if rk == r:
            break
    x = [0] * n
    for p_idx, pc in enumerate(piv_cols):
        x[pc] = M[p_idx][n]
    # Double-check H * x^T == y
    for i in range(r):
        s = 0
        for j in range(n):
            if H_rows[i][j] and x[j]:
                s = add[s][mul[H_rows[i][j]][x[j]]]
        assert s == y[i], "Particular solution mismatch!"
    return x


def main():
    if len(sys.argv) < 2:
        print("Usage: verify_covcode_syndrome.py <cert.json>")
        sys.exit(2)
    cert = json.load(open(sys.argv[1], "r", encoding="utf-8"))
    q = int(cert["q"])
    n = int(cert["n"])
    R = int(cert["R"])
    k = int(cert["k"])
    r = int(cert["r"])
    H_rows = cert["H_rows"]
    coset_syns = cert["coset_syndromes"]
    patch_words = cert.get("patch_words", [])

    if r != n - k or len(H_rows) != r or any(len(row) != n for row in H_rows):
        print("FAIL: BAD_DIMENSIONS")
        sys.exit(1)
    if any(not (0 <= x < q) for row in H_rows for x in row):
        print("FAIL: H_ENTRY_OUT_OF_RANGE")
        sys.exit(1)
    if any(len(y) != r or any(not (0 <= x < q) for x in y) for y in coset_syns):
        print("FAIL: SYNDROME_OUT_OF_RANGE")
        sys.exit(1)
    if any(len(w) != n or any(not (0 <= x < q) for x in w) for w in patch_words):
        print("FAIL: PATCH_WORD_OUT_OF_RANGE")
        sys.exit(1)

    add, sub, mul, inv = build_gf(q)
    rk, piv_cols, _, ker_basis = gf_nullspace_basis(H_rows, q, add, sub, mul, inv)
    if rk != r or len(ker_basis) != k:
        print(f"FAIL: RANK_DROP({rk}<{r})")
        sys.exit(1)

    is_xor = q in (2, 4, 8)
    shift = 1 if q == 2 else (2 if q == 4 else 3)
    powq = [q ** i for i in range(r)]
    Q = q ** r

    def enc(vec):
        if is_xor:
            v = 0
            for i, x in enumerate(vec):
                v |= x << (i * shift)
            return v
        return sum(vec[i] * powq[i] for i in range(r))

    def dec(sid):
        if is_xor:
            return [(sid >> (i * shift)) & (q - 1) for i in range(r)]
        d = [0] * r
        t = sid
        for i in range(r):
            d[i] = t % q
            t //= q
        return d

    # Build scaled columns of H independently
    scols = []
    for j in range(n):
        col = [H_rows[i][j] for i in range(r)]
        for v in range(1, q):
            sc = [mul[v][col[i]] for i in range(r)]
            scols.append(enc(sc) if is_xor else sc)

    # Exact BFS of depth R from syndrome 0
    seen = bytearray(Q)
    seen[0] = 1
    frontier = [0]
    if is_xor:
        for _ in range(R):
            nxt = []
            for s in frontier:
                for sc in scols:
                    ns = s ^ sc
                    if not seen[ns]:
                        seen[ns] = 1
                        nxt.append(ns)
            frontier = nxt
            if not frontier:
                break
        ball = [i for i, b in enumerate(seen) if b]
        cov = bytearray(Q)
        for y in coset_syns:
            yid = enc(y)
            for b in ball:
                cov[yid ^ b] = 1
    else:
        digs = [dec(s) for s in range(Q)]
        for _ in range(R):
            nxt = []
            for s in frontier:
                sd = digs[s]
                for sc in scols:
                    ns = 0
                    for i in range(r):
                        ns += add[sd[i]][sc[i]] * powq[i]
                    if not seen[ns]:
                        seen[ns] = 1
                        nxt.append(ns)
            frontier = nxt
            if not frontier:
                break
        ball_digs = [digs[i] for i, b in enumerate(seen) if b]
        cov = bytearray(Q)
        for y in coset_syns:
            tab = [[add[y[i]][d] * powq[i] for d in range(q)] for i in range(r)]
            for bd in ball_digs:
                w = 0
                for i in range(r):
                    w += tab[i][bd[i]]
                cov[w] = 1

    orphan_ids = [s for s in range(Q) if not cov[s]]
    M_base = len(set(tuple(y) for y in coset_syns)) * (q ** k)
    M_total = M_base + len(patch_words)

    if orphan_ids:
        if not patch_words:
            print(f"FAIL: UNCOVERED_SYNDROMES={len(orphan_ids)}/{Q} (no patch_words)")
            sys.exit(1)
        # Independently enumerate ALL q^k codewords of ker(H)
        ker_words = [[0] * n]
        for bvec in ker_basis:
            nxt_kw = []
            for kw in ker_words:
                nxt_kw.append(kw)
                for c in range(1, q):
                    nxt_kw.append([add[kw[j]][mul[c][bvec[j]]] for j in range(n)])
            ker_words = nxt_kw
        assert len(ker_words) == q ** k
        # Independently verify H * c == 0 for every basis vector
        for bvec in ker_basis:
            for i in range(r):
                s = 0
                for j in range(n):
                    if H_rows[i][j] and bvec[j]:
                        s = add[s][mul[H_rows[i][j]][bvec[j]]]
                assert s == 0

        # Check EVERY SINGLE WORD in EVERY SINGLE ORPHAN COSET against patch_words!
        total_orphan_words = len(orphan_ids) * len(ker_words)
        uncov_words = 0
        for oid in orphan_ids:
            y = dec(oid)
            x0 = solve_syndrome_particular(H_rows, y, q, add, sub, mul, inv)
            for kw in ker_words:
                w = [add[x0[j]][kw[j]] for j in range(n)]
                covered = False
                for pw in patch_words:
                    dist = 0
                    for j in range(n):
                        if w[j] != pw[j]:
                            dist += 1
                            if dist > R:
                                break
                    if dist <= R:
                        covered = True
                        break
                if not covered:
                    uncov_words += 1
                    break
            if uncov_words:
                break
        if uncov_words:
            print(f"FAIL: ORPHAN_WORDS_UNCOVERED (orphans={len(orphan_ids)}, checked={total_orphan_words})")
            sys.exit(1)
        print(
            f"PASS: K_{q}({n},{R}) <= {M_total} (exact GF({q}) rank={rk}, base={len(coset_syns)}x{q**k}={M_base} + "
            f"patch={len(patch_words)}, {len(orphan_ids)} orphan syndromes / {total_orphan_words} orphan words 100% covered!)"
        )
        sys.exit(0)

    print(f"PASS: K_{q}({n},{R}) <= {M_total} (exact GF({q}) rank={rk}, s={len(coset_syns)} cosets of [{n},{k}]_{q}, 0/{Q} syndromes uncovered)")
    sys.exit(0)


if __name__ == "__main__":
    main()
