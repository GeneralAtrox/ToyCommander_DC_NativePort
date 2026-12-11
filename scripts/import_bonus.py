"""import_bonus.py: copy Toy Commander's bonus levels from your own Dream On demo disc images into the port's bonus folder.

    py -3.12 -I scripts/import_bonus.py [--to <folder>] [image.gdi|image.cue|folder ...]

Search the sibling DemoDiscDreamOn directory when no image path is given. Default folder:
"Toy Commander/Bonus" beside the disc in this repo (git-ignored: bonus data never goes into git or a release). The port
reads that folder when it is beside the disc it runs (port/src/bonus_levels.c); with no files there the game is as before.

What it writes (repeatable; files are overwritten, nothing else in the folder is touched):
  SCENE/NOEL2.GHQ     Christmas mission (Dream On 16, else Dream On 4)
  SCENE/GPSUMMER.GHQ  Summer Grand Prix (Dream On 16)
  SCENE/BEACHBOY.GHQ  Sea, trash and sun (Dream On 16)
  <LEVEL>_<LANG>.TXT  for LANG in ENG FR DEU ESP: only the text lines that level shows in the demo, in the game's own
                      text format (latin-1, "\xa3NNN:text" lines). The port lays them over the retail text while that
                      bonus level is chosen or running, and puts the retail lines back afterwards.

Each level is rewritten for the retail shared bank. A demo level names shared textures and materials (ids with bit
0x40000000) by their place in its own disc's menu bank (MenuChristmas.ghq / MenuSummer.ghq), and those places differ from
retail MENU.GHQ's: retail's texture 101 is a khaki panel where the demo's is Santa's face. So each shared id in the level's
meshes is pointed at the byte-identical retail item, and an item retail lacks is copied into the level's own texture or
material table. Retail MENU.GHQ comes from the retail disc (--retail; default the .cue beside the bonus folder).
Rewritten sections are stored unpacked (GHQ type 0, which the game reads as is). The level's other shared ids (unit
meter and radar textures 11-15, sound 6, effect 1) name items the demo menus and retail hold alike.

Reads the images only (gdrom.py from DecompPipeline). Prints one line per file written.
"""
import argparse
import importlib.util
import os
import struct
import pathlib
import re
import sys

HERE = pathlib.Path(__file__).resolve().parent
GAME = HERE.parent
DEMOS = GAME.parent / "DemoDiscDreamOn"
LANGS = ("ENG", "FR", "DEU", "ESP")

# Per level: the text ids the demo disc changed for it (found by comparing each demo's GUTH_ENG.TXT with retail's;
# Dream On 4 holds only the Christmas level, so its differences are that level's). Ids 99/105/108/110/191 differ only by
# trailing spaces and 195 (a juke box track name) is not level text; both are left out.
#   name of the level's slot = 29 + slot, briefing = 99 + slot; 85/95/96 are the Christmas level's end messages (empty in
#   retail); 76/84 are the speaker names area 7's briefing and messages use; 330/331/396 the beach level's messages.
LEVELS = {
    "NOEL2": [30, 85, 95, 96, 100],
    "GPSUMMER": [],
    "BEACHBOY": [76, 79, 84, 149, 330, 331, 396],
}


def load_gdrom():
    roots = [parent / "DecompPipeline" for parent in GAME.parents[:2]]
    roots.append(GAME.parent.parent.parent / "Tools" / "DecompPipeline")
    if os.environ.get("DECOMP_PIPELINE"):
        roots.insert(0, pathlib.Path(os.environ["DECOMP_PIPELINE"]))
    for root in roots:
        gdrom = root / "targets" / "dreamcast_sh4" / "tools" / "gdrom.py"
        if gdrom.is_file():
            break
    else:
        raise SystemExit("Set DECOMP_PIPELINE to a kit checkout containing gdrom.py")
    spec = importlib.util.spec_from_file_location("gdrom", gdrom)
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return mod


# ---- GHQ: sections, banks, rewrite ----
U32 = struct.Struct("<I")
SHARED = 0x40000000
HDR_TEXTURE_COUNT = 0x7C  # scene header word: the level's texture table size (the loader ignores section 1's count)
MESH_SECTION, TEXTURE_SECTION, MATERIAL_SECTION = 4, 1, 3
MATERIAL_SIZE = 52


def lz_decode(inp, n, t):
    if t == 0:
        return bytes(inp[:n])
    out = bytearray()
    i = 0
    while len(out) < n:
        fl = inp[i]
        i += 1
        for b in range(8):
            if len(out) >= n:
                break
            lo = inp[i]
            i += 1
            if fl >> b & 1:
                out.append(lo)
                continue
            tok = lo | inp[i] << 8
            i += 1
            d, ln = (tok >> 4) + 1, (tok & 15) + t + 1
            for _ in range(ln):
                out.append(out[-d])
    return bytes(out)


def ghq_sections(data):
    """first offset, the offset table (its last entry is the end of the file), {slot: [decoded, raw chunk]}."""
    first = U32.unpack_from(data, 0)[0]
    offs = [U32.unpack_from(data, 4 * k)[0] for k in range((first - 2) // 4)]
    secs = {}
    for s, o in enumerate(offs[:-1]):
        if o:
            dsz, psz = U32.unpack_from(data, o)[0], U32.unpack_from(data, o + 4)[0]
            t = struct.unpack_from("<H", data, o + 8)[0]
            secs[s] = [lz_decode(data[o + 10:o + 10 + psz], dsz, t), data[o:o + 10 + psz]]
    return first, offs, secs


def ghq_build(data, first, offs, secs, changed):
    """The archive again: sections in `changed` stored unpacked (type 0), the rest copied as they were."""
    out = bytearray(data[:first])
    new = []
    for s in range(len(offs) - 1):
        if not offs[s]:
            new.append(0)
            continue
        new.append(len(out))
        dec, raw = secs[s]
        out += struct.pack("<IIH", len(dec), len(dec), 0) + dec if s in changed else raw
        following = min(o for o in offs[s + 1:] if o)
        out += data[offs[s] + len(raw):following]  # bytes between sections (the archive ends with 2), kept
    new.append(len(out))
    for k, o in enumerate(new):
        U32.pack_into(out, 4 * k, o)
    return bytes(out)


def bank_items(sec):
    n = U32.unpack_from(sec, 0)[0]
    o = [U32.unpack_from(sec, 4 + 4 * i)[0] for i in range(n)] + [len(sec)]
    return [sec[o[i]:o[i + 1]] for i in range(n)]


def bank_build(items, old):
    """An indexed bank (count, offsets, items); the items start at the old start's alignment mod 32, each padded to 32."""
    start = U32.unpack_from(old, 4)[0]
    table = 4 + 4 * len(items)
    pad = (start - table) % 32
    out = bytearray(U32.pack(len(items)) + bytes(4 * len(items) + pad))
    for i, it in enumerate(items):
        U32.pack_into(out, 4 + 4 * i, len(out))
        out += it + bytes(-len(it) % 32)
    return bytes(out)


def mesh_groups(m):
    """Offsets of each polygon group (material word, texture word) in a format-5 object record (src/model_read.cpp)."""
    cur, rem = U32.unpack_from(m, 52)[0], U32.unpack_from(m, 48)[0]
    while rem:
        fl, tr, qd, st = struct.unpack_from("<HHHH", m, cur + 8)
        yield cur
        rem -= tr + qd + st
        cur += 20
        size = 12 if fl & 1 else 4
        cur += (tr * 3 + qd * 4) * size
        for _ in range(st):
            cur += 4 + struct.unpack_from("<H", m, cur)[0] * size


def retarget(level, demo_menu, retail_menu):
    """The level with its meshes' shared texture/material ids pointed at retail MENU.GHQ; returns (bytes, counts)."""
    first, offs, secs = ghq_sections(level)
    dm, rm = ghq_sections(demo_menu)[2], ghq_sections(retail_menu)[2]

    def mats(m):
        b = m[MATERIAL_SECTION][0]
        return [b[i:i + MATERIAL_SIZE] for i in range(0, len(b), MATERIAL_SIZE)]

    banks = {"tex": (bank_items(dm[TEXTURE_SECTION][0]), bank_items(rm[TEXTURE_SECTION][0])),
             "mat": (mats(dm), mats(rm))}
    textures = bank_items(secs[TEXTURE_SECTION][0])
    if U32.unpack_from(secs[0][0], HDR_TEXTURE_COUNT)[0] != len(textures):
        raise ValueError("the header's texture count differs from section 1's")
    materials = bytearray(secs[MATERIAL_SECTION][0])
    mapped, counts = {}, {"same": 0, "moved": 0, "copied": 0}

    def resolve(kind, v):
        if v in (0, 0xFFFFFFFF, 0xFFFFFFFE) or not (v - 1) & SHARED:
            return v
        if (kind, v) not in mapped:
            k = (v - 1) & ~SHARED
            demo, retail = banks[kind]
            if k >= len(demo):
                raise ValueError(f"shared {kind} {k + 1} is not in the demo's menu bank")
            if k < len(retail) and retail[k] == demo[k]:
                mapped[kind, v], how = v, "same"
            elif demo[k] in retail:
                mapped[kind, v], how = SHARED + retail.index(demo[k]) + 1, "moved"
            elif kind == "tex":
                textures.append(demo[k])
                mapped[kind, v], how = len(textures), "copied"
            else:
                materials.extend(demo[k])
                mapped[kind, v], how = len(materials) // MATERIAL_SIZE, "copied"
            counts[how] += 1
        return mapped[kind, v]

    meshes = bytearray(secs[MESH_SECTION][0])
    n = U32.unpack_from(meshes, 0)[0]
    starts = [U32.unpack_from(meshes, 4 + 4 * i)[0] for i in range(n)] + [len(meshes)]
    for i in range(n):
        rec = bytes(meshes[starts[i]:starts[i + 1]])
        if struct.unpack_from("<H", rec, 0)[0] != 5:
            continue
        for g in mesh_groups(rec):
            at = starts[i] + g
            U32.pack_into(meshes, at, resolve("mat", U32.unpack_from(meshes, at)[0]))
            U32.pack_into(meshes, at + 4, resolve("tex", U32.unpack_from(meshes, at + 4)[0]))
    secs[MESH_SECTION][0] = bytes(meshes)
    secs[MATERIAL_SECTION][0] = bytes(materials)
    secs[TEXTURE_SECTION][0] = bank_build(textures, secs[TEXTURE_SECTION][0])
    hdr = bytearray(secs[0][0])
    U32.pack_into(hdr, HDR_TEXTURE_COUNT, len(textures))
    secs[0][0] = bytes(hdr)
    return ghq_build(level, first, offs, secs, {0, TEXTURE_SECTION, MATERIAL_SECTION, MESH_SECTION}), counts


def texts(data):
    return {int(m.group(1)): m.group(2) for m in re.finditer(rb"\xa3(\d{3}):([^\r\n]*)", data)}


def images(args):
    out = []
    for a in args or [DEMOS]:
        p = pathlib.Path(a)
        if p.is_dir():
            for f in sorted(p.rglob("*")):
                if f.suffix.lower() == ".gdi" or (f.suffix.lower() == ".cue" and not f.with_suffix(".gdi").exists()):
                    out.append(f)
        else:
            out.append(p)
    return out


def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("--to", default=str(GAME / "Toy Commander" / "Bonus"))
    ap.add_argument("--retail", help="retail disc image (.cue/.gdi); default the one beside the bonus folder")
    ap.add_argument("images", nargs="*")
    a = ap.parse_args(argv)
    g = load_gdrom()
    found = {}  # level -> (disc, index, files)
    for img in images(a.images):
        try:
            d = g.Disc(img)
            files = {p.upper(): (l, s) for p, l, s in d.walk()}
        except Exception as e:  # not a readable Dreamcast image
            print(f"skip {img.name}: {e}")
            continue
        for lvl in LEVELS:
            key = f"TOY_COMMANDER/SCENE/{lvl}.GHQ"
            if key in files:
                rank = len([k for k in files if k.startswith("TOY_COMMANDER/SCENE/")])  # the later disc has more levels
                if lvl not in found or rank > found[lvl][1]:
                    found[lvl] = (d, rank, files, img)
    if not found:
        print("no Toy Commander bonus level found on the images given")
        return 1
    dest = pathlib.Path(a.to)
    retail_img = pathlib.Path(a.retail) if a.retail else next(iter(sorted(dest.parent.glob("*.cue"))), None)
    if retail_img is None:
        print("no retail disc image beside the bonus folder: give --retail")
        return 1
    rd = g.Disc(retail_img)
    retail_menu = rd.read(*{p.upper(): (l, s) for p, l, s in rd.walk()}["MENU.GHQ"])
    dest.mkdir(parents=True, exist_ok=True)  # the port reads it as game.json loose_dir
    for lvl, ids in LEVELS.items():
        if lvl not in found:
            print(f"{lvl}: not on these discs")
            continue
        d, _, files, img = found[lvl]
        data = d.read(*files[f"TOY_COMMANDER/SCENE/{lvl}.GHQ"])
        menu = next(k for k in sorted(files) if re.fullmatch(r"TOY_COMMANDER/MENU\w+\.GHQ", k))  # the demo's own bank
        data, counts = retarget(data, d.read(*files[menu]), retail_menu)
        (dest / "SCENE").mkdir(exist_ok=True)
        (dest / "SCENE" / f"{lvl}.GHQ").write_bytes(data)
        print(f"SCENE/{lvl}.GHQ  {len(data)} bytes from {img.name}; shared ids against {menu.split('/')[-1]}: "
              f"{counts['same']} as retail, {counts['moved']} moved to retail's place, {counts['copied']} copied in")
        for lang in LANGS:
            t = texts(d.read(*files[f"TOY_COMMANDER/GUTH_{lang}.TXT"]))
            lines = [b"\xa3%03d:%s\r\n" % (i, t[i].rstrip()) for i in ids if i in t]
            if len(lines) != len(ids):
                print(f"{lvl}_{lang}.TXT: ids missing on the disc: {[i for i in ids if i not in t]}")
            if lines:  # a level the demo gives no text of its own keeps retail's
                (dest / f"{lvl}_{lang}.TXT").write_bytes(b"".join(lines))
        print(f"{lvl}_<lang>.TXT  {len(ids)} lines each")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
