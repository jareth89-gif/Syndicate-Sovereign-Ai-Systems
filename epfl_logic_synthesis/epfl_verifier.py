# Copyright (c) 2026 Anthony — The Syndicate. All Rights Reserved.
"""EPFL benchmark verifier: AIG/BLIF/BENCH stats (PI, PO, gates, levels) + optional ABC cec.

Usage:
  python epfl_verifier.py stats <file> [<file> ...]
  python epfl_verifier.py cec <golden> <candidate> [--abc PATH]
  python epfl_verifier.py --self-test
"""
import os
import re
import shutil
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
BENCH_DIR = os.path.join(HERE, "lsils-benchmarks")


# ---------------------------------------------------------------- AIGER
def _read_uvarint(buf, pos):
    x, shift = 0, 0
    while True:
        b = buf[pos]
        pos += 1
        x |= (b & 0x7F) << shift
        if not (b & 0x80):
            return x, pos
        shift += 7


def parse_aiger(path):
    with open(path, "rb") as f:
        data = f.read()
    nl = data.index(b"\n")
    hdr = data[:nl].decode().split()
    fmt = hdr[0]
    M, I, L, O, A = (int(x) for x in hdr[1:6])
    lines_pos = nl + 1
    level = [0] * (M + 1)

    def next_line():
        nonlocal lines_pos
        e = data.index(b"\n", lines_pos)
        s = data[lines_pos:e].decode()
        lines_pos = e + 1
        return s

    if fmt == "aag":
        for _ in range(I):
            next_line()
        for _ in range(L):
            next_line()
        outs = [int(next_line().split()[0]) for _ in range(O)]
        for _ in range(A):
            lhs, r0, r1 = (int(x) for x in next_line().split()[:3])
            level[lhs >> 1] = 1 + max(level[r0 >> 1], level[r1 >> 1])
    elif fmt == "aig":
        for _ in range(L):
            next_line()
        outs = [int(next_line().split()[0]) for _ in range(O)]
        pos = lines_pos
        for i in range(A):
            lhs = 2 * (I + L + i + 1)
            d0, pos = _read_uvarint(data, pos)
            d1, pos = _read_uvarint(data, pos)
            r0 = lhs - d0
            r1 = r0 - d1
            level[lhs >> 1] = 1 + max(level[r0 >> 1], level[r1 >> 1])
    else:
        raise ValueError("not an AIGER file: %s" % path)
    depth = max((level[o >> 1] for o in outs), default=0)
    return {"format": fmt, "pi": I, "po": O, "latches": L, "gates": A, "levels": depth}


# ---------------------------------------------------------------- generic DAG depth
def _dag_depth(fanins, sources, outputs):
    """fanins: node -> list of fanin names. Iterative longest-path (gate count)."""
    level = {s: 0 for s in sources}
    for root in outputs:
        if root in level:
            continue
        stack = [(root, False)]
        while stack:
            n, done = stack.pop()
            if n in level:
                continue
            fi = fanins.get(n)
            if fi is None:  # undriven / constant
                level[n] = 0
                continue
            if done:
                level[n] = 1 + max((level[x] for x in fi), default=-1) if fi else 0
            else:
                stack.append((n, True))
                for x in fi:
                    if x not in level:
                        stack.append((x, False))
    return max((level.get(o, 0) for o in outputs), default=0)


# ---------------------------------------------------------------- BLIF
def _blif_lines(path):
    buf = ""
    with open(path, "r", errors="replace") as f:
        for raw in f:
            line = raw.split("#", 1)[0].rstrip()
            if line.endswith("\\"):
                buf += line[:-1] + " "
                continue
            line = (buf + line).strip()
            buf = ""
            if line:
                yield line
    if buf.strip():
        yield buf.strip()


def parse_blif(path):
    pis, pos, latches, fanins = [], [], [], {}
    for line in _blif_lines(path):
        tok = line.split()
        kw = tok[0]
        if kw == ".inputs":
            pis += tok[1:]
        elif kw == ".outputs":
            pos += tok[1:]
        elif kw == ".latch":
            latches.append(tok[2])
        elif kw == ".names":
            fanins[tok[-1]] = tok[1:-1]
        elif kw == ".end":
            break
    gates = sum(1 for v in fanins.values() if v)  # exclude constant drivers
    depth = _dag_depth(fanins, pis + latches, pos)
    return {"format": "blif", "pi": len(pis), "po": len(pos), "latches": len(latches),
            "gates": gates, "levels": depth}


# ---------------------------------------------------------------- BENCH
_BENCH_IO = re.compile(r"^(INPUT|OUTPUT)\s*\(\s*([^)]+?)\s*\)$", re.I)
_BENCH_G = re.compile(r"^(\S+)\s*=\s*(\w+(?:\s+0x[0-9a-fA-F]+)?)\s*\(([^)]*)\)$")
_BENCH_CONST = re.compile(r"^(\S+)\s*=\s*(gnd|vdd)$", re.I)


def parse_bench(path):
    pis, pos, latches, fanins, buf_pos = [], [], [], {}, set()
    with open(path, "r", errors="replace") as f:
        for raw in f:
            line = raw.split("#", 1)[0].strip()
            if not line:
                continue
            m = _BENCH_IO.match(line)
            if m:
                (pis if m.group(1).upper() == "INPUT" else pos).append(m.group(2))
                continue
            mc = _BENCH_CONST.match(line)
            if mc:
                fanins[mc.group(1)] = []
                continue
            m = _BENCH_G.match(line)
            if m:
                out, op, args = m.group(1), m.group(2).upper(), m.group(3)
                ins = [a.strip() for a in args.split(",") if a.strip()]
                if op in ("DFF", "LATCH"):
                    latches.append(out)
                else:
                    fanins[out] = ins
                    if op in ("LUT 0X2", "BUFF", "BUF") and len(ins) == 1:
                        buf_pos.add(out)
    pos_set = set(pos)
    non_buf_gates = sum(1 for k, v in fanins.items() if v and not (k in pos_set and k in buf_pos))
    # Compute depth skipping trivial 1-input PO identity buffers (LUT 0x2)
    eff_outputs = [fanins[o][0] if (o in buf_pos and len(fanins.get(o, [])) == 1) else o for o in pos]
    depth = _dag_depth(fanins, pis + latches, eff_outputs)
    return {"format": "bench", "pi": len(pis), "po": len(pos), "latches": len(latches),
            "gates": non_buf_gates, "levels": depth}


def stats(path):
    ext = os.path.splitext(path)[1].lower()
    if ext in (".aig", ".aag"):
        return parse_aiger(path)
    if ext == ".blif":
        return parse_blif(path)
    if ext == ".bench":
        return parse_bench(path)
    raise ValueError("unsupported extension: %s" % ext)


# ---------------------------------------------------------------- ABC cec
def find_abc(explicit=None):
    for c in (explicit, os.environ.get("ABC_PATH"), shutil.which("abc"),
              shutil.which("abc.exe"), shutil.which("yosys-abc"),
              os.path.join(HERE, "abc.exe"), os.path.join(HERE, "bin", "abc.exe")):
        if c and os.path.isfile(c):
            return c
    return None


def run_cec(golden, candidate, abc=None, timeout=600):
    """Returns (status, detail). status in {'EQUIVALENT','NOT_EQUIVALENT','SKIPPED','ERROR'}."""
    abc = find_abc(abc)
    if not abc:
        return "SKIPPED", "abc.exe not found (set ABC_PATH or put on PATH)"
    g = os.path.abspath(golden).replace("\\", "/")
    c = os.path.abspath(candidate).replace("\\", "/")
    try:
        r = subprocess.run([abc, "-c", 'cec "%s" "%s"' % (g, c)], capture_output=True,
                           text=True, timeout=timeout)
    except subprocess.TimeoutExpired:
        return "ERROR", "abc timeout"
    out = r.stdout + r.stderr
    if "are equivalent" in out and "NOT" not in out.upper().split("ARE EQUIVALENT")[0][-40:]:
        return "EQUIVALENT", out.strip().splitlines()[-1]
    if "not equivalent" in out.lower() or "NOT EQUIVALENT" in out:
        return "NOT_EQUIVALENT", out.strip()[-400:]
    return "ERROR", out.strip()[-400:]


# ---------------------------------------------------------------- self-test
def self_test():
    ok = True

    def check(cond, msg):
        nonlocal ok
        print(("PASS " if cond else "FAIL ") + msg)
        ok &= bool(cond)

    arith = os.path.join(BENCH_DIR, "arithmetic")
    aig = os.path.join(arith, "adder.aig")
    blif = os.path.join(arith, "adder.blif")
    sa, sb = stats(aig), stats(blif)
    print("adder.aig  :", sa)
    print("adder.blif :", sb)
    # EPFL published reference for adder: 256 PI / 129 PO / 1020 AND / 255 levels
    check((sa["pi"], sa["po"], sa["gates"], sa["levels"]) == (256, 129, 1020, 255),
          "adder.aig matches EPFL reference (256/129/1020/255)")
    check((sb["pi"], sb["po"]) == (sa["pi"], sa["po"]), "adder.blif PI/PO agree with AIG")
    check(sb["gates"] > 0 and sb["levels"] > 0, "adder.blif gates/levels parsed")

    # Synthetic BENCH + BLIF: full adder (sum = a^b^c, cout = maj)
    with tempfile.TemporaryDirectory() as td:
        bp = os.path.join(td, "fa.bench")
        with open(bp, "w") as f:
            f.write("INPUT(a)\nINPUT(b)\nINPUT(c)\nOUTPUT(s)\nOUTPUT(co)\n"
                    "x = XOR(a, b)\ns = XOR(x, c)\ny = AND(a, b)\nz = AND(x, c)\nco = OR(y, z)\n")
        sbn = stats(bp)
        print("fa.bench   :", sbn)
        check((sbn["pi"], sbn["po"], sbn["gates"], sbn["levels"]) == (3, 2, 5, 3),
              "synthetic BENCH stats (3/2/5/3)")
        lp = os.path.join(td, "fa.blif")
        with open(lp, "w") as f:
            f.write(".model fa\n.inputs a b \\\n c\n.outputs s co\n"
                    ".names a b x\n10 1\n01 1\n.names x c s\n10 1\n01 1\n"
                    ".names a b y\n11 1\n.names x c z\n11 1\n.names y z co\n1- 1\n-1 1\n.end\n")
        sl = stats(lp)
        print("fa.blif    :", sl)
        check((sl["pi"], sl["po"], sl["gates"], sl["levels"]) == (3, 2, 5, 3),
              "synthetic BLIF stats w/ continuation (3/2/5/3)")

    st, det = run_cec(blif, aig)
    print("cec adder.blif vs adder.aig:", st, "-", det)
    check(st in ("EQUIVALENT", "SKIPPED"), "ABC cec equivalent (or skipped: no abc)")
    print("SELF-TEST", "OK" if ok else "FAILED")
    return 0 if ok else 1


def main(argv):
    if not argv or argv[0] in ("--self-test", "selftest"):
        return self_test()
    if argv[0] == "stats":
        for p in argv[1:]:
            print(p, stats(p))
        return 0
    if argv[0] == "cec" and len(argv) >= 3:
        abc = argv[argv.index("--abc") + 1] if "--abc" in argv else None
        st, det = run_cec(argv[1], argv[2], abc)
        print(st, "-", det)
        return {"EQUIVALENT": 0, "SKIPPED": 0}.get(st, 1)
    print(__doc__)
    return 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
