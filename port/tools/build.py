"""Generate, configure and build the port (32-bit x86, MSVC, Ninja); optionally run it. Every step is time-bounded
and a step that times out is killed with its whole process tree.

    python tools/build.py [--engine | --no-gen] [--jobs N] [--run [--seconds N]]

Writes build/gen (tools/gen_port.py), build/x86 (CMake + Ninja) and, with --run, build/run/port.log.
"""
import argparse
import json
import os
import pathlib
import shutil
import subprocess
import sys

PORT = pathlib.Path(__file__).resolve().parents[1]
# Overridable: VCVARS32 (the 32-bit MSVC environment script), NINJA (else the ninja on PATH, e.g. pip install ninja).
VCVARS32 = os.environ.get("VCVARS32", "C:/Program Files/Microsoft Visual Studio/2022/Community/VC/Auxiliary/Build/"
                          "vcvars32.bat")
NINJA = os.environ.get("NINJA") or shutil.which("ninja") or "ninja"
DISC = PORT.parent / "Toy Commander" / "Toy Commander (Europe) (En,Fr,De,Es).cue"
ENV_CACHE = PORT / "build" / "msvc_env_x86.json"


def run(cmd, timeout, env=None, cwd=None, log=None):
    """Runs cmd; returns (exit code, output). On timeout the process tree is killed and the code is -1."""
    p = subprocess.Popen(cmd, cwd=cwd, env=env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True,
                         errors="replace")
    try:
        out, _ = p.communicate(timeout=timeout)
    except subprocess.TimeoutExpired:
        subprocess.run(["taskkill", "/PID", str(p.pid), "/T", "/F"], capture_output=True, timeout=60)
        out, _ = p.communicate(timeout=60)
        out += f"\nTIMEOUT after {timeout} s: process tree killed\n"
        p.returncode = -1
    if log:
        pathlib.Path(log).write_text(out, encoding="utf-8")
    return p.returncode, out


def msvc_env():
    if ENV_CACHE.exists():
        return json.loads(ENV_CACHE.read_text(encoding="utf-8"))
    vc = VCVARS32.replace("/", "\\")
    rc, out = run(f'cmd /d /s /c ""{vc}" >nul 2>&1 && set"', 180)
    if rc != 0:
        raise SystemExit("could not load the 32-bit Visual Studio environment (vcvars32.bat)")
    env = dict(line.split("=", 1) for line in out.splitlines() if "=" in line)
    ENV_CACHE.parent.mkdir(parents=True, exist_ok=True)
    ENV_CACHE.write_text(json.dumps(env), encoding="utf-8")
    return env


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--no-gen", action="store_true")
    ap.add_argument("--engine", action="store_true", help="compile the engine's readable files too (gen_port.py --engine)")
    ap.add_argument("--jobs", type=int, default=8)
    ap.add_argument("--run", action="store_true")
    ap.add_argument("--checked", action="store_true", help="unoptimised /RTC1 build in build/x86chk")
    ap.add_argument("--seconds", type=int, default=20)
    ap.add_argument("--disc", default=str(DISC))
    ap.add_argument("--must-work", default=str(PORT / "must_work.txt"), help="stop at the first listed stub ('' off)")
    a = ap.parse_args()
    if not a.no_gen:
        rc, out = run([sys.executable, str(PORT / "tools" / "gen_port.py")] + (["--engine"] if a.engine else []), 600)
        print(out, end="")
        if rc:
            raise SystemExit(f"gen_port.py failed ({rc})")
    env = msvc_env()
    bdir = PORT / "build" / ("x86chk" if a.checked else "x86")
    if not (bdir / "build.ninja").exists():
        rc, out = run(["cmake", "-G", "Ninja", f"-DCMAKE_MAKE_PROGRAM={NINJA}", "-DCMAKE_BUILD_TYPE=Release",
                       "-DCMAKE_C_FLAGS_RELEASE=/DNDEBUG",
                       f"-DPORT_CHECKED={'ON' if a.checked else 'OFF'}", "-S", str(PORT), "-B", str(bdir)],
                      600, env=env)
        print(out[-3000:], end="")
        if rc:
            raise SystemExit(f"cmake configure failed ({rc})")
    rc, out = run(["cmake", "--build", str(bdir), "--", "-k", "0", f"-j{a.jobs}"], 3000, env=env,
                  log=PORT / "build" / "build.log")
    lines = out.splitlines()
    diags = [ln for ln in lines if " error " in ln or " warning " in ln or ": error" in ln or ": warning" in ln]
    print(f"build: exit {rc}; {len(diags)} diagnostic line(s); full log build/build.log")
    for ln in diags[:60]:
        print("  " + ln[:300])
    if rc:
        print("\n".join(lines[-15:]))
        raise SystemExit(1)
    if a.run:
        rdir = PORT / "build" / "run"
        rdir.mkdir(parents=True, exist_ok=True)
        exe = bdir / "port.exe"
        fsca = PORT.parent / "decomp" / "state" / "fsca_table.bin"
        cmd = [str(exe), "--disc", a.disc, "--seconds", str(a.seconds), "--log", str(rdir / "port.log"),
               "--check-fsca", str(fsca), "--dump-boot", str(rdir / "boot.bin")]
        if a.must_work:
            cmd += ["--must-work", a.must_work]
        rc, _ = run(cmd, a.seconds + 60, cwd=rdir)
        shutil.copyfile(bdir / "port.map", rdir / "port.map")
        _, sym = run([sys.executable, str(PORT / "tools" / "symbolize.py"), str(rdir / "port.map"),
                      str(rdir / "port.log")], 120, log=rdir / "port_sym.log")
        print(sym[-6000:])
        print(f"run: exit {rc}; log build/run/port_sym.log")


if __name__ == "__main__":
    main()
