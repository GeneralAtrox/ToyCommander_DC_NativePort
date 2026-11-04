"""The co-op campaign's per-mission table: for each single-player mission, the vehicles the player can drive, the
script's end and player ops, the boss, and the co-op mode (docs/IDEA_VAULT.md, "Co-op campaign").

Nearest existing: src/ghq_archive.cpp (dist/toy_ghq.exe) - it unpacks an archive's sections but knows nothing of
what is in them; this reads section 0, the scene header (decomp/readable/include/sys/s02.h SceneHeader), as
Scene_ApplyHeader (8c0265a0) and SpawnEntity (8c0269d2) do. Disc data is read from a folder of .GHQ files and
never written anywhere but the caller's scratch folder, which is emptied archive by archive.

    py -3.12 -I tools/coop_table.py GHQ_DIR GUTH.LST GUTH_ENG.TXT SCRATCH --out-md MD --out-json JSON
    py -3.12 -I tools/coop_table.py --static-json JSON --probe PROBE.json --out-md MD --out-json JSON

The second form takes an earlier table instead of the disc, and the co-op probe's log lines per mission (the probe
build's --coop-probe 1 runs, one per mission with --start-scene G,N, kept as [{"group", "number", "lines"}]). The
probe is what decides the vehicles and the boss: the units in the player's viewport list once Level_Begin has run,
and the other units of kinds 10..12 with their health.

What it reads, per mission (GUTH.LST entries, groups 1..7 numbers 1..7, and group 8):
- Vehicles: entities of kind 10..12 whose kind data has meter_shown > 0 (UnitExt +0x144), as Entity_InitKinds
  (8c034ae0) adds them to g_playerUnitMask. A unit's kind data is its layers' data templates one after another
  (SpawnLayers), so the spawn values are read without running the game. A start script can still change them; the
  co-op probe (port/src/coop.c) logs the units the game really spawns, and the two are compared.
- Script ops, found by opcode with constant operands, so a match is an op and not data:
  EndScene (stmt 126) with a constant success flag and text id, named from GUTH_ENG.TXT;
  ViewportFollowed (int 0xe3), ViewportHasInput (int 0x104), StampTime118/11C (stmt 102/103) with a constant
  player number: the ops that ask for "the player's vehicle" through Viewport_ForPlayer;
  GetHealth / SetHealth (int 0xce, stmt 60) of a constant entity id: how a boss fight is judged.
- Boss (number 7 and group 8 number 1): the unit, not a player's, whose health the script reads, and failing
  that the non-player unit with the most health.
"""
import argparse
import json
import os
import re
import shutil
import struct
import subprocess
import sys

IMAGE_BASE = 0x8c010000
STMT_OPS, STMT_COUNT = 0x8c0a57d4, 162
INT_OPS, INT_COUNT, INT_BASE = 0x8c0a5614, 100, 0xa3

STMT_END_SCENE, STMT_SET_HEALTH, STMT_STAMP_118, STMT_STAMP_11C = 126, 60, 102, 103
INT_FOLLOWED, INT_HAS_INPUT, INT_GET_HEALTH = 0xe3, 0x104, 0xce
INT_ZERO, INT_ZERO2, INT_ONE, INT_MINUS_ONE = 0xa3, 0xa4, 0xa5, 0xa6
INT_S8, INT_S16, INT_S32 = 0xc2, 0xc3, 0xc4

UNIT_KINDS = {10: "car", 11: "plane", 12: "helicopter"}  # 6,1 is the helicopter race; 4,1 and 7,1 plane races
RACE_NAMES = {"wild_race", "gp", "planeracing", "gravity_racing", "helico_race", "racing_aero", "aire09race"}


def u32(d, o):
    return struct.unpack_from("<I", d, o)[0]


def s32(d, o):
    return struct.unpack_from("<i", d, o)[0]


def const_at(d, o):
    """(value, next offset) when an int expression at o (2-byte aligned) is a constant, else None."""
    o = (o + 1) & ~1
    if o + 2 > len(d):
        return None
    op = struct.unpack_from("<H", d, o)[0]
    if op in (INT_ZERO, INT_ZERO2):
        return 0, o + 2
    if op == INT_ONE:
        return 1, o + 2
    if op == INT_MINUS_ONE:
        return -1, o + 2
    if op == INT_S8 and o + 3 <= len(d):
        return struct.unpack_from("<b", d, o + 2)[0], o + 3
    if op == INT_S16:
        p = (o + 2 + 1) & ~1
        return (struct.unpack_from("<h", d, p)[0], p + 2) if p + 2 <= len(d) else None
    if op == INT_S32:
        p = (o + 2 + 3) & ~3
        return (s32(d, p), p + 4) if p + 4 <= len(d) else None
    return None


def scan_ops(d, start, end):
    """Ops with constant operands in d[start:end], each as (name, operands)."""
    found = []
    for o in range(start & ~1, end - 1, 2):
        op = struct.unpack_from("<H", d, o)[0]
        if op == STMT_END_SCENE:
            a = const_at(d, o + 2)
            b = a and const_at(d, a[1])
            if a and b and a[0] in (0, 1) and 0 <= b[0] < 2000:
                found.append(("end", (a[0], b[0])))
        elif op in (INT_FOLLOWED, INT_HAS_INPUT, STMT_STAMP_118, STMT_STAMP_11C):
            a = const_at(d, o + 2)
            if a and 0 <= a[0] <= 3:
                found.append(({INT_FOLLOWED: "followed", INT_HAS_INPUT: "has_input",
                               STMT_STAMP_118: "stamp118", STMT_STAMP_11C: "stamp11c"}[op], (a[0],)))
        elif op in (INT_GET_HEALTH, STMT_SET_HEALTH):
            a = const_at(d, o + 2)
            if a and 0 < a[0] < 4096:
                found.append(("get_health" if op == INT_GET_HEALTH else "set_health", (a[0],)))
    return found


def read_scene(d):
    """Units and script op matches from a scene header (section 0)."""
    if s32(d, 0) != 149:
        raise ValueError(f"scene version {s32(d, 0)}")
    ld_n, ld = s32(d, 0x38), u32(d, 0x3c)
    ent_n, ent = s32(d, 0x48), u32(d, 0x4c)
    layer_defs = [ld + u32(d, ld + 4 * i) for i in range(ld_n)]
    units = []
    for i in range(ent_n):
        e = ent + u32(d, ent + 4 * i)
        kind, ext_size, _, layer_count = struct.unpack_from("<iIIi", d, e)
        if kind < 9:
            continue
        ids = [s32(d, e + 0x1c + 4 * k) for k in range(layer_count)]
        ext = b"".join(d[L + u32(d, L + 0x14):L + u32(d, L + 0x14) + u32(d, L + 0x18)]
                       for L in (layer_defs[j - 1] for j in ids))
        if len(ext) < 0x150:
            continue
        units.append({"id": i + 1, "kind": kind, "layers": ids,
                      "player": s32(ext, 0x144) > 0, "player_index": s32(ext, 0x138),
                      "max_health": s32(ext, 0xfc), "team": s32(ext, 0x124),
                      "fuel_max": s32(ext, 0x220) if len(ext) > 0x224 else 0})
    # Scripts are everything after the tables the header points at; scanning the whole block is safe because
    # matches need constant operands, and the unit templates hold no such byte patterns in practice (checked by
    # the co-op probe's runtime log).
    ops = scan_ops(d, 0x88, len(d))
    return units, ops


def load_texts(path):
    texts = {}
    for line in open(path, encoding="latin-1"):
        m = re.match(r"\W?(\d+):(.*)", line.rstrip("\r\n"))
        if m:
            texts[int(m.group(1))] = m.group(2)
    return texts


def load_missions(path):
    """(group, number, name) for groups 1..8 from GUTH.LST: index (group - 1) * 8 + number."""
    out = []
    for line in open(path, encoding="latin-1"):
        m = re.match(r"\W?(\d+):.*\\([^\\]+)\.scc", line.strip(), re.I)
        if not m:
            continue
        idx = int(m.group(1))
        group, number = (idx - 1) // 8 + 1, (idx - 1) % 8 + 1
        if 1 <= group <= 7 and number <= 7 or group == 8 and number == 1:
            out.append((group, number, m.group(2)))
    return out


def coop_mode(m):
    vehicles = [u for u in m["units"] if u["player"]]
    if m["race"]:
        return "race-copies"
    if len(vehicles) >= 2:
        return "shared-list"
    return "copies"


PROBE_UNIT = re.compile(r"coop-probe: (player\*|player|other) id=(\d+) kind=(\d+) v148=(-?\d+) v150=(\d+) "
                        r"pidx=(-?\d+) health=(-?\d+)/(-?\d+) fuel=(-?\d+)/(-?\d+) team=(-?\d+) halted=(\d)")


def read_probe(path):
    """{(group, number): (player units, other units)} from the probe runs' log lines."""
    out = {}
    for run in json.load(open(path)):
        players, others = [], []
        for line in run["lines"]:
            m = PROBE_UNIT.search(line)
            if not m:
                continue
            what, uid, kind, _, v150, _, _, max_health, _, fuel_max, team, _ = m.groups()
            unit = {"id": int(uid), "kind": int(kind), "max_health": int(max_health), "fuel_max": int(fuel_max),
                    "team": int(team)}
            if what == "other":
                others.append(unit)
            else:
                unit["start"] = what == "player*"
                unit["driveable"] = v150 != "0"
                players.append(unit)
        out[(run["group"], run["number"])] = (players, others)
    return out


def apply_probe(table, probe):
    """The vehicles, mode and boss from the probe: vehicles are the player's viewport list (a locked one is unlocked
    later by the script, Entity_SetValue150); with two or more driveable at the start players pick among them, and a
    player beyond them gets a copy of player 1's; with one, every player gets a copy; a race always gives copies.
    The boss is the other unit with the most health in a boss mission (number 7, and 8,1)."""
    for m in table:
        players, others = probe[(m["group"], m["number"])]
        m["vehicles"] = players
        driveable = [u for u in players if u["driveable"]]
        m["mode"] = "race-copies" if m["race"] else "pick" if len(driveable) >= 2 else "copies"
        m["enemy_units"] = len(others)
        m["boss"] = m["boss_max_health"] = None
        m["boss_from"] = ""
        if m["number"] == 7 or (m["group"], m["number"]) == (8, 1):
            if others:
                top = max(u["max_health"] for u in others)
                ids = [u["id"] for u in others if u["max_health"] == top]
                m["boss"], m["boss_max_health"] = ids, top
                m["boss_from"] = "the only other unit" if len(others) == 1 else "the most health"
            else:
                m["boss_from"] = "not a unit of kinds 10..12: still to find"


def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("ghq_dir", nargs="?")
    ap.add_argument("guth_lst", nargs="?")
    ap.add_argument("texts", nargs="?")
    ap.add_argument("scratch", nargs="?")
    ap.add_argument("--static-json")
    ap.add_argument("--probe")
    ap.add_argument("--toy-ghq", default=os.path.join(os.path.dirname(__file__), "..", "dist", "toy_ghq.exe"))
    ap.add_argument("--out-md")
    ap.add_argument("--out-json")
    ap.add_argument("--out-c")
    a = ap.parse_args(argv)

    if a.static_json:
        table = json.load(open(a.static_json))["missions"]
        if a.probe:
            apply_probe(table, read_probe(a.probe))
        return write(a, table)
    texts = load_texts(a.texts)
    missions = []
    for group, number, name in load_missions(a.guth_lst):
        ghq = os.path.join(a.ghq_dir, name.upper() + ".GHQ")
        out = os.path.join(a.scratch, name)
        shutil.rmtree(out, ignore_errors=True)
        subprocess.run([a.toy_ghq, "extract", ghq, out], check=True, timeout=300, stdout=subprocess.DEVNULL)
        with open(os.path.join(out, "section-00.bin"), "rb") as f:
            d = f.read()
        shutil.rmtree(out)
        units, ops = read_scene(d)
        missions.append({"group": group, "number": number, "name": name, "race": name.lower() in RACE_NAMES,
                         "boss_mission": number == 7 or (group, number) == (8, 1), "units": units, "ops": ops})

    for m in missions:
        players = {u["id"] for u in m["units"] if u["player"]}
        health_reads = [o[1][0] for o in m["ops"] if o[0] == "get_health" and o[1][0] not in players]
        others = [u for u in m["units"] if not u["player"]]
        boss = None
        if m["boss_mission"]:
            read = [u for u in others if u["id"] in health_reads]
            pick = read or others
            if pick:
                boss = max(pick, key=lambda u: u["max_health"])["id"]
        m["boss"] = boss
        m["boss_from"] = "script reads its health" if boss in health_reads else ("most health" if boss else "")
        m["mode"] = coop_mode(m)
        ends = sorted(set(o[1] for o in m["ops"] if o[0] == "end"))
        m["ends"] = [{"success": s, "text_id": t, "text": texts.get(t, "")} for s, t in ends]
        m["player_ops"] = sorted(set(f"{o[0]}({o[1][0]})" for o in m["ops"]
                                     if o[0] in ("followed", "has_input", "stamp118", "stamp11c")))

    table = [{"group": m["group"], "number": m["number"], "name": m["name"], "mode": m["mode"], "race": m["race"],
              "vehicles": [{"id": u["id"], "kind": u["kind"], "max_health": u["max_health"],
                            "fuel_max": u["fuel_max"], "player_index": u["player_index"]}
                           for u in m["units"] if u["player"]],
              "boss": m["boss"], "boss_max_health": next((u["max_health"] for u in m["units"]
                                                          if u["id"] == m["boss"]), None),
              "boss_from": m["boss_from"], "ends": m["ends"], "player_ops": m["player_ops"],
              "enemy_units": sum(1 for u in m["units"] if not u["player"])} for m in missions]
    return write(a, table)


def write(a, table):
    if a.out_json:
        with open(a.out_json, "w", newline="\n") as f:
            json.dump({"source": "tools/coop_table.py" + (" --probe" if a.probe else ""), "missions": table}, f,
                      indent=1)
            f.write("\n")
    if a.out_md:
        with open(a.out_md, "w", encoding="utf-8", newline="\n") as f:
            f.write(render_md(table))
    if a.out_c:
        with open(a.out_c, "w", newline="\n") as f:
            f.write(render_c(table))
    print(f"{len(table)} missions")
    return 0


C_MODES = {"copies": "COOP_COPIES", "pick": "COOP_PICK", "race-copies": "COOP_RACE"}


def render_c(table):
    """port/src/coop_missions.h: what port/src/coop.c needs before a level is loaded, for the join screen (the
    vehicles players choose among, by kind, in the order of the player's unit list), and once it has begun (the
    boss)."""
    out = ["/* Generated by tools/coop_table.py --out-c from port/coop_missions.json (port/COOP_MISSIONS.md): do not "
           "edit.",
           " * vehicles: the join screen's choices, the kinds of the units driveable at the start in the player's unit",
           " * list order (in a copies or race mission, the start vehicle alone); start: the start vehicle's entity id;",
           " * boss: entity ids, 0 = none. */",
           "#define COOP_COPIES 0", "#define COOP_PICK 1", "#define COOP_RACE 2", "#define COOP_VEHICLES_MAX 4", "",
           "typedef struct CoopMission {", "    u8 group, number, mode, vehicle_count;",
           "    u8 vehicles[COOP_VEHICLES_MAX];", "    u16 start;", "    u16 boss[2];", "} CoopMission;", "",
           "static const CoopMission g_coopMissions[] = {"]
    for m in table:
        start = [v for v in m["vehicles"] if v.get("start")] or m["vehicles"][:1]
        if m["mode"] == "pick":
            kinds = [v["kind"] for v in m["vehicles"] if v.get("driveable", True)][:4]
        else:
            kinds = [start[0]["kind"]]
        boss = (m["boss"] or [])[:2] + [0, 0]
        out.append(f"    {{{m['group']}, {m['number']}, {C_MODES[m['mode']]}, {len(kinds)}, "
                   f"{{{', '.join(map(str, kinds))}}}, {start[0]['id']}, {{{boss[0]}, {boss[1]}}}}}, /* {m['name']} */")
    out += ["};", ""]
    return "\n".join(out)


def render_md(table):
    lines = ["| Mission | Scene | Mode | Vehicles (entity: kind; * the start one, locked: the script unlocks it) | "
             "Boss (health) | Player ops | Ends (success: text) |",
             "|---|---|---|---|---|---|---|"]
    for m in table:
        veh = ", ".join(f"{v['id']}: {UNIT_KINDS.get(v['kind'], v['kind'])}{'*' if v.get('start') else ''}"
                        f"{'' if v.get('driveable', True) else ' locked'}" for v in m["vehicles"]) or "none"
        boss = (f"{', '.join(map(str, m['boss']))} ({m['boss_max_health']}, {m['boss_from']})" if m["boss"]
                else m["boss_from"])
        ends = "; ".join(f"{e['success']}: {e['text'] or e['text_id']}" for e in m["ends"])
        lines.append(f"| {m['group']},{m['number']} | {m['name']} | {m['mode']} | {veh} | {boss} | "
                     f"{', '.join(m['player_ops'])} | {ends} |")
    return "\n".join(lines) + "\n"


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
