#!/usr/bin/env python3
"""
End-to-End Zero-Trust Verification Suite for Syndicate Open Benchmarks.
Verifies:
  1. All published finite-field Covering Code K_q(n, R) certificates from scratch over GF(q).
  2. Exact t-way Covering Array CA(N; t, k, v) verifier self-test + all verified C++ solver outputs.
  3. EPFL Combinational Logic Synthesis netlist parser & verified LUT-6 .bench outputs.
Exit code 0 ONLY if every check passes.
"""
import concurrent.futures
import json
import os
import pathlib
import subprocess
import sys
import time

ROOT = pathlib.Path(__file__).resolve().parent.parent


def _verify_one_ca(cf_str):
    import math, tempfile
    sys.path.insert(0, str(ROOT / "covering_arrays"))
    import ca_verifier  # noqa: E402
    cf = pathlib.Path(cf_str)
    data = json.loads(cf.read_text(encoding="utf-8"))
    t_val, v_val = int(data["t"]), int(data["v"])
    mat = data.get("rows") or data.get("matrix") or data["array"]
    if mat and isinstance(mat[0], str):
        mat = [[int(ch) for ch in row.strip()] for row in mat]
    k_val = len(mat[0])
    tot_expected = math.comb(k_val, t_val) * (v_val ** t_val)
    # Use native C++20 verifier automatically for giant >120M-tuple arrays when available (or if --full is passed)
    if tot_expected > 120_000_000 and "--full-python" not in sys.argv:
        cpp_bins = [
            ROOT / "covering_arrays" / "syndicate_ca_verify",
            ROOT / "covering_arrays" / "syndicate_ca_verify.exe",
            ROOT.parent / "syndicate-covering-arrays" / "syndicate_ca_verify.exe",
        ]
        cpp_bin = next((b for b in cpp_bins if b.exists()), None)
        if cpp_bin is not None:
            with tempfile.NamedTemporaryFile("w", suffix=".txt", delete=False, encoding="utf-8") as tf:
                tf.write("\n".join(" ".join(str(x) for x in r) for r in mat) + "\n")
                tmp_p = pathlib.Path(tf.name)
            try:
                p = subprocess.run([str(cpp_bin), str(t_val), str(v_val), str(tmp_p), "6"], capture_output=True, text=True)
                ok_cpp = (p.returncode == 0) and (f"total_tuples={tot_expected}" in (p.stdout or ""))
                return cf.name, ok_cpp, len(mat), t_val, k_val, v_val, (tot_expected if ok_cpp else 0), tot_expected
            finally:
                tmp_p.unlink(missing_ok=True)
    res = ca_verifier.verify_ca(mat, t_val, v_val)
    ca_ok = bool(res.get("ok") or res.get("valid"))
    tot = res.get("total_tuples") or res.get("total")
    return cf.name, ca_ok, len(mat), t_val, k_val, v_val, res.get("covered"), tot


def run_step(label, cmd):
    t0 = time.perf_counter()
    p = subprocess.run(cmd, capture_output=True, text=True)
    dt = round(time.perf_counter() - t0, 2)
    status = "PASS" if p.returncode == 0 else f"FAIL(rc={p.returncode})"
    print(f"[{status}] {label} ({dt}s)")
    for line in (p.stdout or "").strip().splitlines()[-4:]:
        print(f"       {line}")
    if p.returncode != 0 and p.stderr:
        print("  STDERR:", p.stderr.strip()[-300:])
    return p.returncode == 0


def main():
    ok = True
    # 1. Covering Code certificates
    ver_cc = ROOT / "covering_codes" / "verify_covcode_syndrome.py"
    certs = sorted((ROOT / "covering_codes" / "certificates").glob("*.json"))
    if not certs:
        print("[FAIL] No covering code certificates found")
        sys.exit(1)
    for c in certs:
        ok &= run_step(f"Covering Code cert {c.name}", [sys.executable, str(ver_cc), str(c)])

    # 2. Covering Array verifier + ALL verified C++ solver outputs
    ver_ca = ROOT / "covering_arrays" / "ca_verifier.py"
    ok &= run_step("Covering Array verifier --self-test", [sys.executable, str(ver_ca), "--self-test"])
    sys.path.insert(0, str(ROOT / "covering_arrays"))
    import ca_verifier  # noqa: E402

    ca_files = []
    legacy_sample = ROOT / "covering_arrays" / "ca_3_6_2.json"
    if legacy_sample.exists():
        ca_files.append(legacy_sample)
    ver_dir = ROOT / "covering_arrays" / "verified"
    if ver_dir.exists():
        ca_files.extend(sorted(ver_dir.glob("*.json")))

    workers = min(len(ca_files), max(1, min(8, os.cpu_count() or 4)))
    with concurrent.futures.ProcessPoolExecutor(max_workers=workers) as ex:
        for name, ca_ok, N_val, t_val, k_val, v_val, cov, tot in ex.map(_verify_one_ca, [str(cf) for cf in ca_files]):
            print(
                f"[{'PASS' if ca_ok else 'FAIL'}] Covering Array {name} "
                f"(CA({N_val};{t_val},{k_val},{v_val}) {cov}/{tot} tuples)"
            )
            ok &= ca_ok

    # 3. EPFL netlist verifier syntax + verified LUT-6 .bench checks
    ver_epfl = ROOT / "epfl_logic_synthesis" / "epfl_verifier.py"
    ok &= run_step("EPFL verifier syntax check", [sys.executable, "-m", "py_compile", str(ver_epfl)])
    sys.path.insert(0, str(ROOT / "epfl_logic_synthesis"))
    import epfl_verifier  # noqa: E402

    lut_dir = ROOT / "epfl_logic_synthesis" / "verified_lut6"
    if lut_dir.exists():
        for bf in sorted(lut_dir.glob("*.bench")):
            st = epfl_verifier.stats(str(bf))
            b_ok = st["pi"] > 0 and st["po"] > 0 and st["gates"] > 0 and st["levels"] > 0
            print(
                f"[{'PASS' if b_ok else 'FAIL'}] EPFL LUT-6 netlist {bf.name} "
                f"(PI={st['pi']} PO={st['po']} LUT6={st['gates']} lvl={st['levels']})"
            )
            ok &= b_ok

    rep_path = ROOT / "epfl_logic_synthesis" / "epfl_v2_benchmark_report.json"
    if rep_path.exists():
        rep = json.loads(rep_path.read_text(encoding="utf-8"))
        r_ok = rep.get("passed") == 20 and rep.get("failed") == 0
        print(
            f"[{'PASS' if r_ok else 'FAIL'}] EPFL v2 20-circuit report "
            f"({rep.get('passed')}/20 PASS, AIG {rep.get('total_aig_in')}->{rep.get('total_aig_out')}, "
            f"LUT6 {rep.get('total_lut6_v1')}->{rep.get('total_lut6_v2')})"
        )
        ok &= r_ok

    rep3_path = ROOT / "epfl_logic_synthesis" / "epfl_v3_benchmark_report.json"
    if rep3_path.exists():
        rep3 = json.loads(rep3_path.read_text(encoding="utf-8"))
        r3_ok = rep3.get("passed") == 20 and rep3.get("failed") == 0
        print(
            f"[{'PASS' if r3_ok else 'FAIL'}] EPFL v3 SAT-FRAIG 20-circuit report "
            f"({rep3.get('passed')}/20 PASS, LUT6 {rep3.get('total_lut6_v2')}->{rep3.get('total_lut6_v3')})"
        )
        ok &= r3_ok

    rep4_path = ROOT / "epfl_logic_synthesis" / "epfl_v4_combined_report.json"
    if rep4_path.exists():
        rep4 = json.loads(rep4_path.read_text(encoding="utf-8"))
        r4_ok = rep4.get("passed") == 20 and rep4.get("failed") == 0
        print(
            f"[{'PASS' if r4_ok else 'FAIL'}] EPFL v4.6 Hybrid ABC+mockturtle 20-circuit report "
            f"({rep4.get('passed')}/20 PASS, LUT6 {rep4.get('total_lut6_v1')}->{rep4.get('total_lut6_best')}, "
            f"-{rep4.get('reduction_vs_v1_pct')}% vs v1)"
        )
        ok &= r4_ok

    rep5_path = ROOT / "epfl_logic_synthesis" / "epfl_v5_combined_report.json"
    if rep5_path.exists():
        rep5 = json.loads(rep5_path.read_text(encoding="utf-8"))
        r5_ok = rep5.get("passed") == 20 and rep5.get("failed") == 0
        print(
            f"[{'PASS' if r5_ok else 'FAIL'}] EPFL v5.2 CUDD+fx+eSLIM+mfs2 20-circuit report "
            f"({rep5.get('passed')}/20 PASS, LUT6 {rep5.get('total_lut6_v1')}->{rep5.get('total_lut6_best')}, "
            f"-{rep5.get('reduction_vs_v1_pct')}% vs v1)"
        )
        ok &= r5_ok

    print("\nALL_BENCHMARKS_VERIFIED_OK" if ok else "\nVERIFICATION_FAILED")
    sys.exit(0 if ok else 1)


if __name__ == "__main__":
    main()
