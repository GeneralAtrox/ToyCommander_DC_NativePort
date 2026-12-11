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

Gamepad, keyboard and mouse are read together; the kit's `port/README.md` (Controls) has the host side. The keyboard
and mouse layout is the game's own (game.json `keys`, the user's layout of 2026-11-11), and each key or mouse input can be
changed in Input > Keyboard and mouse (kept in the settings, apart from the game's save). The game's actions come from its
control presets (`g_inputPresets`, 16 of them; Options, Controls). Preset 0, the default, binds:

| Action | Dreamcast | Gamepad (Xbox) | Keyboard and mouse | In the game |
|---|---|---|---|---|
| Accelerate | R trigger (analog) | RT | W (or Space) | `INPUT_ACTION_ACCEL`: the throttle, 0 to 1 (`Player_ReadPedals`) |
| Brake / reverse | L trigger (analog) | LT | S (or Left Shift) | `INPUT_ACTION_REVERSE` |
| Steer | Analog stick X | Left stick | A / D; in a flying toy also mouse movement | the stick |
| Pitch (flying toys) | Analog stick Y | Left stick | R / F (stick forward / back) | `pitch_input` (kinds 11 and 12); the game's invert option applies |
| Main weapon | A | A | Left click (or Z) | `INPUT_ACTION_MAIN`: held, fires weapon slot 0 (the machine gun); with no weapon, unloads an item |
| Selected weapon | B | B | Right click (or X) | `INPUT_ACTION_SECONDARY`: fires the selected weapon (rockets until another is picked); with no weapon, loads an item |
| Next weapon / item | Y | Y | Mouse wheel, one per notch, either way | `INPUT_ACTION_CYCLE` |
| Switch toy | X | X | Q | `INPUT_ACTION_SWITCH_UNIT`, see below |
| Camera 1 to 4 | D-pad up, down, left, right | D-pad | Arrow keys | `INPUT_ACTION_CAMERA_1..4`: picks the camera class |
| Pause (menu) | Start | Start (Menu) | Enter or Esc | `INPUT_ACTION_PAUSE` |
| Look around | (none) | Right stick (Input > Right stick) | Hold the middle button and move the mouse; middle click centres it | `right_stick.c` |

Menus: the arrow keys move, Enter, Z or a left click confirm, X, Backspace or a right click go back (the same buttons
as a pad's A and B).

**Switch toy** (`Players_UpdateViewportControls`, 8c01ba36) works only while your toy is stopped. It must be upright,
with no throttle, not moving, and with every wheel on the ground. A disabled toy (`ENTITY_STATE_HALTED`) can also be
switched. The button moves you to the next toy in your list that can be controlled, wrapping round
(`Viewport_Update`). With one toy, nothing changes. When your toy is disabled, the game switches by itself after 3.5
s (`PLAYER_HALT_SWITCH_TICKS`).

The game has no map button. Presets 1 to 3 swap A and B, or X and Y. Presets 4 to 7 swap the two triggers. Presets 8
to 15 are digital: A and B accelerate and brake, and the triggers fire.

**Speed: flying toys (fixed, 8e72495).** A flying toy flew at about 1/18 of its original speed (0.033 against 0.60
units/ms at full thrust, checked against Flycast on the attract demo). `Physics_StepEntityKind11` (8c035a0c) stopped
a body whose squared speed was below 1.0; the original's literal (8c035b10) is 1e-6, as in the kind-10 sibling. The
readable C now has `1e-06f`, through the pipeline.

Pressing the trigger halfway gives the same top speed as pressing it fully. That is the original design:
`drive_k11_update_throttle` ramps to a throttle of 1.0 for any trigger above 0. The game's clock runs on the timer in
real time (`Clock_Update`), and the physics takes all of each frame's time in substeps (`World_StepPhysics`), so a toy
moves at the same speed at any frame rate.

**Keyboard and mouse.** A and D reach full steering over 6 reads (game.json `key_ramp`, about 0.1 s), so a tap turns a
little; the game's own stick curve then applies. The game has no previous-weapon action, so both wheel directions pick
the next one. Holding the middle button and moving the mouse turns the camera about the toy as the right stick does
(150 degrees either way, a little up or down), and it stays there until a middle click brings it back behind the toy;
this works with Input > Right stick Off, and only in a played level. In a plane or a helicopter, moving the mouse
steers it through the left stick (the kit's mouse steering, `mouse_steer.c`, contract 1.21.0); R and F
still pitch. It is on only while you fly a played level, not paused; in a ground toy, the menus, the briefing and
movies the mouse does not steer. Flying toys don't reverse: S on a plane slows it
to a quarter throttle (`drive_k11_update_throttle`), and on the ground it starts the landing hold.

## Copy game context

Press F9 or click the copy icon at the right of the menu bar. The port then writes a scene dump to `scene_dumps\` in
the data folder (`build\x86\data\scene_dumps` for a build run) and copies its JSON to the clipboard. Paste it to an
agent with a line saying what is wrong (`problem`). The JSON's `how_to_reach` command replays your session to that
frame. The kit's README (Copy game context) explains the fields.

Toy Commander's map is `scene_dump.json`:

| Field | What it holds | Names from |
|---|---|---|
| scene, scene_wanted, scene_group, scene_number, scene_index | The loaded and requested scene file and its table position (`g_loadedScenePath`, `g_scenePath`, `g_sceneGroup`, `g_sceneNumber`, `g_sceneIndex`) | `sys/s24.h` |
| game_mode | `g_gameMode` | `GAME_MODE_*` (`sys/s21.h`) |
| menu_seq, menu_choice | `g_menuSeqState`, `g_menuChoice` | `MENU_SEQ_*`, `MENU_CHOICE_*` (`sys/s22.h`) |
| front_end_hidden, level_select_last | `g_frontEndHidden`, `g_levelSelectLast` | |
| control_preset, input_preset_kind | `g_controlPreset` (0 to 15), `g_inputPresetKind` (`INPUT_PRESET_ANALOG` and `_SWAP_TRIGGERS` bits) | `sys/s09.h`, `sys/s14.h` |

The player's vehicle speed and throttle are not in the map yet. Their globals are not named in the readable C.

## Releasing for Phangrade

`v0.1.0-preview` predates the launcher contract and starts the game when Phangrade runs setup. Build every release
with DecompPipeline `caabe02` or later and follow the kit README's "Releasing for Phangrade": run
`C:\Projects\Phangrade\scripts\check-port.ps1 -Game toycommander -Executable <port.exe> -Disc <image>` on the build
and again on the downloaded published ZIP before Phangrade's catalogue declares the `port` object.

The SDK in `the local Sega SDK copy` is a read-only reference; nothing from it is copied here or into the kit.
