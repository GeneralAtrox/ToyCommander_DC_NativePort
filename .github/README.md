# Toy Commander (Dreamcast): decompilation, native port and GHQ tools

Toy Commander (No Cliché, 1999) taken apart as verified C, produced by
[DecompPipeline](https://github.com/GeneralAtrox/DecompPipeline): small LLM agents write each function, and a machine
judge accepts it only when it behaves exactly like the original SH-4 code on the same tests.

**No game data is in this repository.** You need your own copy of the game: every tool that needs the
executable or assets reads them from your disc image at run time.

## What is here

| Folder | What | Start with |
|--------|------|------------|
| [`decomp/`](../decomp) | the pipeline workspace: 2541 matched functions as raw C (the game's 2229 and 312 of its engine library), every one also as verified readable C; the headers, the names registry, the design briefs and the dated progress log | [decomp/README.md](../decomp/README.md) |
| [`decomp/regress/`](../decomp/regress) | this game's regression fixtures for the pipeline: 88 pass/fail C pairs that DecompPipeline's `tools/regress.py` judges on every checker change (game-derived, so they live here, not in the pipeline) | DecompPipeline's README, "tests/ and tools/regress.py" |
| [`port/`](../port) | phase C, a 32-bit x86 Windows build that boots the game to its main loop: maps the guest RAM at the Dreamcast addresses, loads the boot file from your disc, compiles all the readable C at `/W4 /WX`, and replaces the SDK calls start-up needs with a platform layer: the generic part (the GD-ROM file system over your disc image, heaps, system services, the SHC runtime helpers) is DecompPipeline's Dreamcast port kit (`DecompPipeline/port`), and `port/` keeps Toy Commander's `game.json` and its own pieces (hardware functions, display mode, Kamui 2 scene and status calls with vertical-blank pacing). `--seconds 60` runs about 2,700 to 2,800 main-loop frames with no crash. Rendering (phase D), input, sound and movies (phase E) are still stubs, listed in `port/must_work.txt` | [port/PORT_PLAN.md](../port/PORT_PLAN.md), [port/must_work.txt](../port/must_work.txt), [port/README.md](../port/README.md) |
| [`src/`](../src), [`scripts/`](../scripts), [`tools/`](../tools) | a standalone C++20 reader for the game's GHQ scene archives, and an OBJ/MTL/PNG model exporter | [README.md](../README.md), [MODEL_EXPORT.md](../MODEL_EXPORT.md) |

**How far it is verified** (final audit, 2026-10-16, `decomp/state/final_audit-20261016-201430.txt`): every
function's test harness is current, all 2541 matched functions re-pass, all 2541 readable files pass and compile
at `/W4 /WX`. Call-site coverage is 89.75% (7896 of 8798 calls reached by a valid test vector): the checker only
compares a call's arguments when a vector reaches it, and each of the 902 calls still unreached is listed with the
reason. The verdict is INCOMPLETE on one documented item only: engine function `8c077c30`, a modal loop the oracle cannot test yet,
so it has no matched C ([decomp/ENGINE_BLOCKERS.md](../decomp/ENGINE_BLOCKERS.md)).

## Reusing this for your own Dreamcast game

This is built to be driven by coding agents (Claude Code): an orchestrating agent runs the pipeline, designers
and small-model workers. Point yours at the steps below.

1. Get [DecompPipeline](https://github.com/GeneralAtrox/DecompPipeline) and follow its `docs/NEW_GAME.md`.
2. Use `decomp/` here as the worked example: `project.json`, the reference controls, `oracle/TcInputs.java`,
   the headers and names, the briefs in `decomp/readable/` and the fixtures in `decomp/regress/` show what a
   finished workspace looks like.
3. `port/` shows how to run the result natively with DecompPipeline's port kit (`DecompPipeline/port`): a
   `game.json` and the game's own platform files are all a game adds.

The `.gitignore` here is an allow-list. Copy it to keep disc data, Sega SDK material and machine-local files
out of your own repository.

## Setup

| Variable | Used by | Default |
|----------|---------|---------|
| `DECOMP_PIPELINE` | `launch.bat`, `port/tools/build.py` | a `DecompPipeline` checkout next to this repository (or one level up) |
| `VCVARS32` | the kit's `build.py` (the 32-bit MSVC environment) | `vcvars32.bat` beside DecompPipeline's `config.local.json` `vcvars` |
| `NINJA` | the kit's `build.py` | `ninja` on PATH (`pip install ninja`) |
| `TOY_RENDERER` | `tools/render_model.py` | none (an external software rasterizer) |

## Not included

- The disc image, `1GUTH.BIN` and every extracted asset: bring your own disc.
- Sega Katana SDK material, including the Ghidra exports of the SDK functions the game links. The SDK functions
  are only named (`decomp/readable/names/SDK.json`) and stubbed in the port.
- The per-function packets, harnesses and test vectors: the pipeline regenerates them from your disc.

The code and documentation here are MIT-licensed ([LICENSE](../LICENSE)); that covers
nothing from the game itself. Toy Commander is a trademark of its owners. This is an unofficial research project, not affiliated with or
endorsed by them or by Sega.
