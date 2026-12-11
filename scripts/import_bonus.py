"""import_bonus.py: copy Toy Commander's bonus levels from your own Dream On demo disc images into the port's bonus folder.

    py -3.12 -I scripts/import_bonus.py [--to <folder>] [image.gdi|image.cue|folder ...]

Default images: every .gdi/.cue under C:/Projects/Phangrade/Integrations/DreamCast/DemoDiscDreamOn. Default folder:
"Toy Commander/Bonus" beside the disc in this repo (git-ignored: bonus data never goes into git or a release). The port
reads that folder when it is beside the disc it runs (port/src/bonus_levels.c); with no files there the game is as before.

What it writes (repeatable; files are overwritten, nothing else in the folder is touched):
  SCENE/NOEL2.GHQ     Christmas mission (Dream On 16, else Dream On 4)
  SCENE/GPSUMMER.GHQ  Summer Grand Prix (Dream On 16)
  SCENE/BEACHBOY.GHQ  Sea, trash and sun (Dream On 16)
  <LEVEL>_<LANG>.TXT  for LANG in ENG FR DEU ESP: only the text lines that level shows in the demo, in the game's own
                      text format (latin-1, "\xa3NNN:text" lines). The port lays them over the retail text while that
                      bonus level is chosen or running, and puts the retail lines back afterwards.

Reads the images only (gdrom.py from DecompPipeline). Prints one line per file written.
"""
import argparse
import importlib.util
import pathlib
import re
import sys

HERE = pathlib.Path(__file__).resolve().parent
GAME = HERE.parent
GDROM = pathlib.Path("C:/Projects/Phangrade/Tools/DecompPipeline/targets/dreamcast_sh4/tools/gdrom.py")
DEMOS = pathlib.Path("C:/Projects/Phangrade/Integrations/DreamCast/DemoDiscDreamOn")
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
    spec = importlib.util.spec_from_file_location("gdrom", GDROM)
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return mod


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
    dest.mkdir(parents=True, exist_ok=True)  # the port reads it as game.json loose_dir
    for lvl, ids in LEVELS.items():
        if lvl not in found:
            print(f"{lvl}: not on these discs")
            continue
        d, _, files, img = found[lvl]
        data = d.read(*files[f"TOY_COMMANDER/SCENE/{lvl}.GHQ"])
        (dest / "SCENE").mkdir(exist_ok=True)
        (dest / "SCENE" / f"{lvl}.GHQ").write_bytes(data)
        print(f"SCENE/{lvl}.GHQ  {len(data)} bytes from {img.name}")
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
