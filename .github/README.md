# Toy Commander (Dreamcast): decompilation, port skeleton and GHQ tools

Toy Commander (No Cliché, 1999) taken apart as verified C, produced by
[DecompPipeline](https://github.com/GeneralAtrox/DecompPipeline): small LLM agents write each function, and a machine
judge accepts it only when it behaves exactly like the original SH-4 code on the same tests.

**No game data is in this repository.** You need your own copy of the game: every tool that needs the
executable or assets reads them from your disc image at run time.

## What is here

| Folder | What | Start with |
|--------|------|------------|
| [`decomp/`](../decomp) | the pipeline workspace: 2538 matched functions as raw C, 2245 of them as readable C, the headers, the names registry, the design briefs and the dated progress log | [decomp/README.md](../decomp/README.md) |
| [`port/`](../port) | phase B, a 32-bit x86 Windows skeleton: maps the guest RAM at the Dreamcast addresses, loads the boot file from your disc, compiles the readable C at `/W4 /WX`, and stubs every SDK and engine function | [port/README.md](../port/README.md), [port/PORT_PLAN.md](../port/PORT_PLAN.md) |
| [`src/`](../src), [`scripts/`](../scripts), [`tools/`](../tools) | a standalone C++20 reader for the game's GHQ scene archives, and an OBJ/MTL/PNG model exporter | [README.md](../README.md), [MODEL_EXPORT.md](../MODEL_EXPORT.md) |

## Reusing this for your own Dreamcast game

This is built to be driven by coding agents (Claude Code): an orchestrating agent runs the pipeline, designers
and small-model workers. Point yours at the steps below.

1. Get [DecompPipeline](https://github.com/GeneralAtrox/DecompPipeline) and follow its `docs/NEW_GAME.md`.
2. Use `decomp/` here as the worked example: `project.json`, the reference controls, `oracle/TcInputs.java`,
   the headers and names, and the briefs in `decomp/readable/` show what a finished workspace looks like.
3. `port/` shows how to run the result natively: its platform layer and generator (`port/tools/gen_port.py`)
   are written against the pipeline's registry, not against Toy Commander.

The `.gitignore` here is an allow-list. Copy it to keep disc data, Sega SDK material and machine-local files
out of your own repository.

## Setup

| Variable | Used by | Default |
|----------|---------|---------|
| `DECOMP_PIPELINE` | `launch.bat`, `port/tools/gen_port.py` | a `DecompPipeline` checkout next to this repository (or one level up) |
| `VCVARS32` | `port/tools/build.py` (the 32-bit MSVC environment) | Visual Studio 2022 Community's `vcvars32.bat` |
| `NINJA` | `port/tools/build.py` | `ninja` on PATH (`pip install ninja`) |
| `TOY_RENDERER` | `tools/render_model.py` | none (an external software rasterizer) |

## Not included

- The disc image, `1GUTH.BIN` and every extracted asset: bring your own disc.
- Sega Katana SDK material, including the Ghidra exports of the SDK functions the game links. The SDK functions
  are only named (`decomp/readable/names/SDK.json`) and stubbed in the port.
- The per-function packets, harnesses and test vectors: the pipeline regenerates them from your disc.

The code and documentation here are MIT-licensed ([LICENSE](../LICENSE)); that covers
nothing from the game itself. Toy Commander is a trademark of its owners. This is an unofficial research project, not affiliated with or
endorsed by them or by Sega.
