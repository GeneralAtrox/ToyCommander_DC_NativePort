# Toy Commander: decomp workspace

The DecompPipeline project workspace for Toy Commander (Dreamcast, `1GUTH.BIN`, target `dreamcast_sh4`). The
pipeline is a separate repository ([DecompPipeline](https://github.com/GeneralAtrox/DecompPipeline)); this folder holds only this game's settings, references, oracle inputs and
results. See the pipeline's README, and its `docs/NEW_GAME.md` for doing the same with another game.

Toy Commander was built with Hitachi SHC, which we do not have, so compiler byte matching is impossible: the
judge is behavioural and byte-exact instead.

## What is here

| Path | What |
|------|------|
| `matched/ADDR.c` | raw C for each matched function, verified against the original machine code |
| `readable/src/ADDR.c` | the same functions as readable C (typed pointers, structs, names), verified on the same tests |
| `readable/include/` | the headers: `types.h`, one `sys/sNN.h` per system |
| `readable/names/` | the names registry: functions, globals and read-only strings, one file per system |
| `readable/requests/`, `readable/*BRIEF*.md` | the design notes and the briefs the designers worked from |
| `reference/` | the hand-written control functions (and one deliberately broken copy) |
| `oracle/` | the test-vector generator inputs (`TcInputs.java`, hints) |
| `state/` | the function catalog, call graph, systems and the SDK/engine classification |
| `PROGRESS.md`, `PROGRESS_ARCHIVE.md` | the dated log of how it was done |
| `ENGINE_BLOCKERS.md`, `HARDWARE_FUNCTIONS.md` | functions that were not matched, and why |

Not here, because it comes from the disc or from Sega: the boot file, the Ghidra projects, the per-function packets,
harnesses and test vectors, and every Sega SDK export. The pipeline regenerates them from your own disc.

## Rebuilding the working files

1. Extract `1GUTH.BIN` from your own disc image with the pipeline's `targets/dreamcast_sh4/tools/gdrom.py
   extract`, and put it where `project.json`'s `binary` says (`../artifacts/icon-source/1GUTH.BIN`). Its SHA-256
   must equal `binary_sha256`.
2. `python <pipeline>/decomp.py --project <this folder> setup` builds the Ghidra project and the catalog.
3. `decomp.py prepare ADDR` exports one function's packet, vectors and harness; `decomp.py check ADDR --work
   matched/ADDR.c` then judges it.

```
python <pipeline>/decomp.py --project <this folder> serve   # monitor UI at http://127.0.0.1:8765
```

`launch.bat` in the repository root does the same, with the pipeline at `%DECOMP_PIPELINE%`.

## Controls (re-run after any harness change)

```
decomp.py check 8c04cb24 --work reference/8c04cb24.c         # PASS 96/96
decomp.py check 8c04cb24 --work reference/8c04cb24.broken.c  # must FAIL
decomp.py check 8c051f30 --work reference/8c051f30.c         # PASS 96/96
decomp.py check 8c062174 --work reference/8c062174.c         # PASS 96/96
```

Mutation tests of the hard reference (a sign flip, a dropped register carry) fail as they should.

(`decomp.py` = `python <pipeline>/decomp.py --project <this folder>`.)

## Notes

- Functions touching hardware registers or system instructions (13) are excluded from matching; their intent is
  recorded in HARDWARE_FUNCTIONS.md for the port to replace.
- `game_end` 0x8c068000 separates game code from the SDK linked after it. The studio's own engine library code
  beyond it is listed in `project.json` `extra_functions` (313 functions, systems S34..S60).
