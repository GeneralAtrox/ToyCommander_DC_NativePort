# Toy Commander native port

The plan is in PORT_PLAN.md and the current goal in GOAL.md. The port is built by the Dreamcast port kit in
DecompPipeline (`DecompPipeline/port`, its README explains the kit and every `game.json` key). The kit compiles the
game's verified, readable C (`../decomp/readable/src`, read in place) with its generic runtime and SDK
replacements, and runs the game's own start-up from your disc image. This folder holds only what is Toy
Commander's:

| Path | Role |
|------|------|
| `game.json` | The kit's per-game config: the workspace, `Game_Main` (8c02796a) as the entry, the image base, the disc, the kit SDK modules used, TC's own sources, its hardware functions and the console (European, English, PAL) |
| `src/hw.c` | TC's game-range hardware functions (decomp/HARDWARE_FUNCTIONS.md): the memory helpers, `Sys_Init` in the original's order, the sound ones as stubs |
| `src/display_hw.c` | `Display_InitHardware` and `Pvr_SetDisplayMode`, written from the original's disassembly |
| `src/km_scene.c`, `src/km_status.c` | Kamui 2's scene, pass, status and vertical-blank calls, bound to TC's own display code (its vertex lists and Kamui globals) |
| `must_work.txt` | The stubs start-up cannot get past, and how each one reached so far was resolved |
| `tools/build.py` | Finds the kit (`DECOMP_PIPELINE`, else a DecompPipeline checkout next to this repository or one level up) and runs its build for this folder |

## Build and run

```bash
python tools/build.py --engine --run --seconds 60
```

Bound it (`python <DecompPipeline>/tools/bounded.py 1500 python tools/build.py ...`). The kit's `build.py`:
- runs its `gen_port.py`, which writes `build/gen` (game.h, stubs, the dispatch table and the files from game.json);
- configures CMake + Ninja under the 32-bit MSVC environment into `build/x86`;
- builds at `/W4 /WX`;
- with `--run`, runs `port.exe` against the European disc image (game.json `disc`; `--disc` takes any `.cue` or
  `.gdi`).

The run stops at the first call of a stub listed in `must_work.txt`, with exit code 3; `--must-work ''` turns the
stop off. Without `--engine` only game-range readable files are compiled (`game_end` in project.json) and the
engine's (`extra_functions`) stay stubs.

The log goes to `build/run/port.log`; `build/run/port_sym.log` is the same log with host addresses named from the
linker map. Phase C (2026-10-16): `--seconds 60` runs about 2,700 to 2,800 main-loop frames with no crash.

Ghidra exports of SDK, engine or hardware functions, for reading while writing a replacement, go to `build/ref`:
`python <DecompPipeline>/port/tools/sdk_ref.py --game . NAME...` (at most 5 names per Ghidra run).

## Controls

Gamepad and keyboard are read together; the full table is in the kit's `port/README.md` (Controls). In Toy Commander's
default control preset:

| Action | Gamepad | Keyboard |
|---|---|---|
| Accelerate | RT | W or Space |
| Brake / reverse | LT | Q or Left Shift |
| Steer | Left stick | Arrow keys |
| Main weapon / second weapon | A / B | Z / X |
| Pause | Start | Enter |

RT is analog: a partial press gives a partial throttle. Half the game's control presets (8 of 16) put accelerate and
brake on A and B instead.

## Releasing for Phangrade

`v0.1.0-preview` predates the launcher contract and starts the game when Phangrade runs setup. Build every release
with DecompPipeline `caabe02` or later and follow the kit README's "Releasing for Phangrade": run
`C:\Projects\Phangrade\scripts\check-port.ps1 -Game toycommander -Executable <port.exe> -Disc <image>` on the build
and again on the downloaded published ZIP before Phangrade's catalogue declares the `port` object.

The SDK in `the local Sega SDK copy` is a read-only reference; nothing from it is copied here or into the kit.
