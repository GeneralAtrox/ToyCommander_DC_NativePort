"""The co-op campaign on every mission of port/coop_missions.json: one headless fixed-clock run per mission and player
count, through the menu's own path (the new game, the level select, Y on the briefing, each extra pad joining and
readying on the join screen, player 1 starting), with --start-scene G,N playing the mission in place of the first
and --coop-mission G,N giving the join screen its vehicles. Every pad then drives and fires for a while.

A run passes when its game log says the session began on that mission with the expected players (a pick mission
takes no more than it has vehicles), every player follows a different unit, the log has no fault, and the run reached
its stop. One frame from inside the level is kept per run (the split views, to check by eye); the rest is deleted.

    py -3.12 port/proofs/coop_missions.py PORT_EXE DISC WORK OUT_JSON [--players 2,4] [--jobs 3] [--only 1,1;4,2]

Nearest existing: port/tests/*.script through the kit's regress.py checks fixed frames of one path against goldens;
it has no per-mission sweep and no game-log checks, and 100 co-op runs do not belong in every build's regression."""
import argparse
import concurrent.futures
import json
import os
import pathlib
import re
import shutil
import subprocess

HERE = pathlib.Path(__file__).resolve().parent
MISSIONS = json.loads((HERE.parent / "coop_missions.json").read_text())["missions"]
MENU = "START@900,START@1200,A@1500,A@1800,A@2100,A@2400,A@2700,A@3000,A@3600,A@3900,A@4200"
STOP = 12000        # vertical blanks: the level is in play from about 10200
FRAME = 7400        # presented frame kept, inside the level (12000 blanks present about 7900)
FAULT = re.compile(r"fatal|crash|exception|halt|assert|FAULT", re.I)


def inputs(players):
    keys = [MENU, "Y@4500"]
    at = 4530
    for p in range(2, players + 1):            # each extra pad joins, then readies
        keys += [f"P{p}.A@{at}", f"P{p}.A@{at + 30}"]
        at += 60
    keys += [f"A@{at}", f"A@{at + 30}", "A@5400"]  # player 1 joins, readies: all ready, so it starts
    for p in range(1, players + 1):            # everyone drives and fires
        pre = "" if p == 1 else f"P{p}."
        keys += [f"{pre}UP@10250+900", f"{pre}A@10400+5", f"{pre}A@10700+5"]
    return ",".join(keys)


def expected(m, players):
    return min(players, len([v for v in m["vehicles"] if v["driveable"]])) if m["mode"] == "pick" else players


def one(exe, disc, work, m, players):
    g, n = m["group"], m["number"]
    name = f"{g}_{n}_p{players}"
    d = work / name
    shutil.rmtree(d, ignore_errors=True)
    (d / "save").mkdir(parents=True)
    (d / "frames").mkdir()
    args = [exe, "--disc", disc, "--headless", "--fixed-clock", "1", "--seconds", "300", "--stop-at", str(STOP),
            "--input", inputs(players), "--start-scene", f"{g},{n}", "--coop-mission", f"{g},{n}",
            "--log", str(d / "port.log"), "--save-dir", str(d / "save"), "--data-directory", str(d / "data"),
            "--settings", "none", "--record", "off", "--game-log", "on", "--dump-dir", str(d / "frames"),
            "--dump-frames", str(FRAME)]
    try:
        rc = subprocess.run(args, cwd=d, timeout=420, stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL,
                            stderr=subprocess.DEVNULL).returncode
    except subprocess.TimeoutExpired:
        rc = "timeout"
    coop, faults, exits = [], [], []
    for log in d.rglob("*.log"):
        for ln in log.read_text(encoding="latin-1").splitlines():
            if "coop:" in ln:
                coop.append(ln[ln.index("coop:"):][:200])
            elif FAULT.search(ln):
                faults.append(ln[:200])
            if ln.startswith("EXIT"):
                exits.append(ln[:120])
    began = [ln for ln in coop if ln.startswith(f"coop: mission {g},{n} with ")]
    follows = [int(x) for x in re.findall(r"coop: player \d+ on pad \d+ follows unit (\d+)", "\n".join(coop))]
    want = expected(m, players)
    problems = []
    if not began:
        problems.append("no session on the mission")
    elif f"with {want} players" not in began[-1]:
        problems.append(f"expected {want} players: {began[-1]}")
    if len(follows) != want or 0 in follows or len(set(follows)) != len(follows):
        problems.append(f"follows {follows}")
    if faults:
        problems.append(f"faults: {faults[:3]}")
    if rc == "timeout":
        problems.append("timed out")
    kept = sorted((d / "frames").glob("*.png"))
    for p in d.iterdir():
        if p.name != "frames":
            shutil.rmtree(p) if p.is_dir() else p.unlink()
    return {"run": name, "group": g, "number": n, "players": players, "mode": m["mode"], "exit": rc, "exits": exits,
            "coop": coop, "follows": follows, "frames": [str(p) for p in kept], "problems": problems}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("exe")
    ap.add_argument("disc")
    ap.add_argument("work")
    ap.add_argument("out")
    ap.add_argument("--players", default="2,4")
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--only", default="")
    a = ap.parse_args()
    work = pathlib.Path(a.work)
    work.mkdir(parents=True, exist_ok=True)
    only = {tuple(int(x) for x in s.split(",")) for s in a.only.split(";") if s}
    runs = [(m, p) for m in MISSIONS for p in (int(x) for x in a.players.split(","))
            if not only or (m["group"], m["number"]) in only]
    with concurrent.futures.ThreadPoolExecutor(a.jobs) as ex:
        res = list(ex.map(lambda r: one(a.exe, a.disc, work, *r), runs))
    pathlib.Path(a.out).write_text(json.dumps(res, indent=1), newline="\n")
    bad = [r for r in res if r["problems"]]
    for r in bad:
        print(r["run"], "; ".join(r["problems"]))
    print(f"{len(res)} runs, {len(res) - len(bad)} pass, {len(bad)} fail")
    return 1 if bad else 0


if __name__ == "__main__":
    raise SystemExit(main())
