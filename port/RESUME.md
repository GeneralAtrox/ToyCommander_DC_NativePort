# Port: where phase D stands (2026-10-17)

## Current state

**D4 done: the front end and the first mission run with input. VMU saves work, and sound and music play (D6).
D7 increments 1 to 3 are done: in-between frames with `--present interp`, paced in real time, blended.**

In a bounded run, scripted presses take the game from the title through the memory card select, the save-file
creation and name entry ("AAA"), the main menu and level select into the Training mission (the kitchen, in game with
the HUD).

The command:

    python tools/build.py --engine --run --seconds 200 -- --fixed-clock 1 --input START@900,START@1200,A@1500,A@1800,A@2100,A@2400,A@2700,A@3000,A@3600,A@3900,A@4200,A@4800,A@5400 --dump-every 150

To play it, use `-- --window 1280x960` and no `--input`.

The path reaches the kitchen at frame 7050, vblank 10194, with a blank card (frame 6000 at 8094). The 10166 noted
below came from an earlier run's conditions: the committed kit before and after the host commits, with either
8c0728c8, all give 10194.

**D7 increment 1: in-between frames** (DecompPipeline, this commit; TC `port/src/frame_interp.c`):

- **Use.** `--present interp` draws extra frames while each tick waits for its vblank. `--interp-frames N` sets
  how many per vblank in a `--fixed-clock` run, and `--interp-verify 1` checks that guest RAM goes back.
  `--present tick` is still the default.
- **How.** game.json `wrap` sends the game's calls of `Game_DrawViewports` to `FrameInterp_DrawViewports`, which
  registers the drawing half. `kmRender` dumps the tick's frame at once, and `runtime/frame_extra.c` draws, shows
  and undoes the extra frames. PHASE_D_FRAMERATE.md has the details.
- **Speed.** The kit now puts jump thunks on the boot image's function starts (`--thunks on|off`). Guest-pointer
  calls no longer fault, and runs are about 5.6 times faster (about 20000 vblanks in 45 s).
- **Verified.**
  - Interp and tick dumps are identical at 900, 1500, 2100, 3000, 4500 and 6000 in the standard run.
  - On the playable path, interp and tick are identical at 4000 and 6000.
  - The tick timeline is unchanged.
  - Four concurrent tick runs give identical frames and guest RAM.
  - Kit tests pass; the full pipeline suite has 3 failures that are not from this work (see below).
- **Two determinism fixes on the way.**
  - The OIT resolve broke equal-depth ties by GPU append order. It now sorts by batch, then `SV_PrimitiveID`.
  - 8c0728c8 read host stack garbage as UVs (decomp defects, below).
- **Not done.**
  - The rest of increment 2. Done: the waitable swap chain (a present never blocks; frames the display would not
    take are dropped), real-time pacing with `--fps N`, the exit report, and cheaper in-between frames (10 ms down
    to 5.1, PHASE_D_FRAMERATE.md), and the menu items. Left: the full-screen measurement at 2560x1600 with the user.
  - Blending (increment 3) is done for bodies, projectiles, world objects, their joints and the camera
    (`src/frame_blend.c`, PHASE_D_FRAMERATE.md). Effects (drawn at the blended game clock) and tracers (moved with their owner's body) blend too. So do mesh-list entities (kind 5) and pickups (kind 6). Menu and pause frames get in-between frames too (the menu clock put ahead; PHASE_D_FRAMERATE.md). After PS2's r14 re-lift, recheck the level select's in-between frames (the Hall of Fame marker).
  - Extra frames for group-9 scenes: these are the local multiplayer arenas, which need more than one controller
    first (PHASE_D_FRAMERATE.md, "Group 9").
  - Faster restore (write tracking instead of two 16 MB copies).
- **Not from this work:** `tests/test_batch29.py` and `test_tooling.py` `test_locked_scripts_closed` fail on
  `TcSentinel` (DecompPipeline 9746eee, the oracle sentinel repair).

**Regression set (D5; kit `tools/regress.py`, `tools/frames.py`; TC `port/tests/`):**

- **Run it.** `python tools/build.py --engine --jobs 4 --regress` (or the kit's `tools/regress.py --game .` after a
  build). Each `tests/*.script` runs one at a time: bounded, headless, fixed clock, tick presenting. All five take
  about 2.5 minutes.
- **The scripts.**
  - `boot`: the splash, title and attract demo.
  - `newgame`: card select, save creation, name entry, main menu, level select, the kitchen.
  - `frontend`: Options, the Multiplayer lobby, the VM Menu, and back to the title.
  - `mission1`: drive, fire, pause, abort the mission, back to the level select.
  - `novmu`: `--vmu none`, the "Please insert a VM" prompt, the house map, the briefing, in game.
- **A script fails** on:
  - an exit other than the watchdog's;
  - a log class (TODO, STUB, `ta: list`) not in `tests/baseline/<script>.txt`;
  - a frame not reached, or unlike its golden (`frames.py`: per-pixel error and SSIM, with a side-by-side sheet).
- **Baselines** are today's to-do list (`--accept-log`). Two full runs gave byte-identical frames (35 of 35).
- **No goldens yet.** The candidates are in `build/regress/<script>/frames`. They still show the r14 stray lines, so
  approve them with the user after PS2's r14 re-lift, then `--accept-frames`.
- **No longer reproduces (2026-10-19):** the kitchen HUD that went after about 200 idle frames stays on the current
  build (newgame path to frame 7900, novmu path to frame 3700). The HUD is hidden only while a mission script points
  the view at a camera entity (`ScriptOp_UseCameraEntity`, viewport word 0x94), as in the original's opening fly-by.

**Frame-buffer read-back** (kit `pvr/pvr_read.c`): `Km_ReadSurface` of the frame buffer now returns the last game
frame as 640x480 RGB565, box-filtered from the frame target. It is the pause snapshot (`Snapshot_Take` 8c010948 →
`Snapshot_Capture` 8c010838), drawn behind the pause menu by `Frame_BeginWithSnapshot`, which now shows the frozen
kitchen. With `--present interp` the read takes the kept game frame, not an in-between one: interp and tick pause
frames are identical, and `--interp-verify` is clean through the pause.

**The 30 vs 144 Hz comparison, ready to run** (kit `tools/rate_compare.py`, `port.exe --fast-until N`; DecompPipeline
f1a9b64). The handoff's open item is "run it as soon as the first mission is playable". From `ToyCommander/port`:

    python ../../DecompPipeline/port/tools/rate_compare.py --script mission1 --from 10100 --watch 40

- Each run fast-forwards on the fixed clock through `tests/mission1.script` up to vertical blank 10100, just after
  the kitchen starts. It then turns to real time with sound, shows `--present tick` (the game's 30 Hz), and after
  that `--present interp` at the display's rate (`--fps N` caps it).
- The script's flight inputs then play in both runs (UP from 10250, then fire, then pause at 11000). The watchdog
  ends each run after at least `--watch` seconds; closing the window ends one sooner.
- The tool prints the presented frame rates from each log (`build/rate/<mode>/port.log`).
- Checked headless (2026-10-17): real time starts at vertical blank 10100 in both runs, with about 240 in-between
  frames a second (2.2 ms each) uncapped off-screen.
- Tick frames before the switch are the same as the fixed-clock run. After it, real time drifts a little (the
  mission timer, the animated translucent panels), as play does.
- Not yet watched on the 144 Hz panel: it needs the user at the laptop. The windowed run was not started here, so
  as not to take over the screen.

**VMU saves** (DecompPipeline 19fe8dd):

- **The kit module.** `sdk/bu_vmu.c` is the Shinobi backup library (buInit, buSaveFile, buLoadFile, buFindFirstFile,
  buGetDiskInfo, buStat, ...) under the SDK's names. It works on 128 KB card images in the console's flash layout
  (`sdk/vmu_flash.c`), so `vmu_save_A1.bin` is the same file Flycast keeps. Operations complete from a vertical-blank
  task through the game's callbacks.
- **The renames.** TC's `Bu_*` registry names became the SDK's names (names/SDK.json, each with "was"), and
  `BUS_FILEINFO`/`BUS_DISKINFO` typedefs were added in sys/sdk.h. All synced files verify.
- **Options.** `--save-dir DIR` (default `saves` beside port.exe; a `--fixed-clock` run keeps no saves unless it is
  given) and `--vmu A1,B1,..|none` (default A1). The vibration pack moved to A2.
- **Verified.** Run 1 saved TOY_COMM.___ (settings, 8 blocks) and TOY_COMM.AAA (progress, 2 blocks). Run 2 showed 190
  of 200 blocks free and listed AAA. Run 3 loaded both and reached the main menu.
- **Open: a release fast-fail 0xC0000409 at about frame 290** in one longer `--input` run, before any save. It did not
  come back after a rebuild or under cdb, and the cause is unknown (maybe an uninitialised stack read). If it
  returns, run `--checked` and cdb with `sxd av`.

**Sound and music** (D6 step 2, DecompPipeline 1b4a116):

- **The game's path.** Sound effects use Audio64 (mid-1999's 1.x AC ports). Samples are uploaded into the 2 MB sound
  RAM at 0xa0800000. Music is CD audio (gdFsDaPlay of tracks 4..14 from front-end and mission scripts). Movies stay
  skipped.
- **The kit.**
  - `runtime/aica.c` models the chip's 64 voices: PCM16, PCM8 and Yamaha ADPCM, the octave/FNS rate, linear
    interpolation, 3 dB send-level steps and the CD input. Voices sum at full scale and the mix clamps, as Flycast's
    mixer does.
  - `runtime/cdda.c` plays the image's audio tracks. `runtime/gdi.c` now parses them from .gdi and .cue.
  - `gfx/gfx_audio.c` mixes 735 frames at each vertical blank (so `--fixed-clock` runs repeat exactly) and sends
    them to SDL3 and to `--audio-dump FILE.wav`.
  - `sdk/ac_digi.c` provides the AC ports and the CD level and pan. `sdk/am_sys.c` provides amInit, which loads
    audio64.drv through the game's file callback into the driver area.
  - `sdk/gdfs.c` sends the DA calls to cdda. A play that ends leaves the drive in pause, which is how Cdda_Update sees
    a track end.
- **TC.** `port/src/hw.c` runs Sound_InitDriver (8c04a0f2) as the original does, from its disassembly, and
  SoundRam_Write is a word copy. Two registry fixes: the 8c0686a8 proto (R10's PlayWithParameters without
  directLevel, ending in loop start/end) and acSetMultiPlayMask, renamed acDigiMultiSetMask.
- **Options.** `--audio on|off` (the device is off by default in `--headless` and `--fixed-clock` runs) and
  `--audio-dump FILE.wav`.
- **Verified.** The attract run plays track 14 (intro), then track 13 (attract) with the demo's effects. The playable
  path plays track 14, the menu effects, then track 6 with the mission's effects, and still reaches the kitchen. No
  sound stubs remain (the 8 Sdk_Movie* once listed here are compiled game functions; see Known gaps).
- **Inferred, not checked against the driver:**
  - In PlayWithParameters, a loop end of 0 loops the whole sample, and any other end plays the sample once up to that
    point.
  - Envelopes and effects, since measured against Flycast (DecompPipeline tc-audio, landed 524fa89): over 528
    key-ons, every voice the driver starts has a flat envelope (AR 31, no decay, RR 31), no LFO, an open filter and
    no DSP send (the DSP's return is 0.00 %), so there is nothing more to model there. The kit now uses the chip's pan
    law (Audio64 pan p → DIPAN 16−p, 3 dB per step) and a key-off release (~2.7 ms) instead of a hard cut. Still open:
    the engine loop's update timing (~1.7 dB) and the CD music level (not measured).
  - The main menu (after START) plays no music. Its scripts request none, so this matches the game as far as the
    code shows. Check it in the D8 review.
- **Fixed on the way.** The WAV dump uses Win32 file calls. With CRT streams, the watchdog's suspend of the game thread
  left a stream lock held and the exit hung. Also, gen_port now sees SDK definitions whose parameter lists run over
  several lines.

**Modifier-volume shadows** (DecompPipeline 99a7f19):

- **The game's side.** Entity shadows are modifier volumes: World_DrawShadows → Entity_DrawShadow →
  MeshNode_DrawModVol (Lib_ModVolBegin/EmitPoly/End) into the opaque modifier list. Each volume's last triangles carry
  ISP volume instruction 1 (inclusion). Receiving polygons set PCW bit 7 (shadow).
- **Cheap shadow.** The original Pvr_SetDisplayMode calls kmSetCheapShadowMode(0x80) (8c06cadc, now in the registry)
  after Mouse_SetRect. `port/src/display_hw.c` used to leave it out and now makes it. The kit's
  `sdk/kamui2_misc.c` passes it to `pvr_set_cheap_shadow` (FPU_SHAD_SCALE): shadow pixels inside a volume are scaled by
  128/256.
- **The kit renderer.**
  - The opaque and punch-through draws write stencil bit 0x80 for shadow polygons.
  - `pvr/pvr_modvol.c` flips a parity bit per volume face in front of the surface. At each inclusion end, the parity
    joins an "inside" bit. A full-screen pass then darkens the pixels that have both bits.
  - This is the same scheme as Flycast's renderers (reference only).
  - Translucent modifier volumes: done since (DecompPipeline tc-modvol, landed f6ed85e), per OIT fragment. In Toy
    Commander they show only on the attract demo's soup bowl.
  - Not done, each logged once as a `pvr_todo`: exclusion volumes and the two-parameter mode. Toy Commander uses
    neither in the 10 lockstep recordings.
  - (History, before tc-modvol.) Translucent volumes were low priority. The game sends its shadow volumes to both modifier lists, and Kamui starts
    every list with an off-screen dummy volume. The TODO now fires only when a shadow-bit translucent polygon
    overlaps the on-screen volumes' box (DecompPipeline 00829bc). In game it first fires at vblank 3086 (novmu,
    scene 2447) and vblank 5282 (newgame, scene 4595). In both scenes the overlap is 82–85 pixels of a small round
    translucent object that can't be seen on the table. The streaks and the plane's translucent parts lack the
    shadow bit, so nothing visible changes (checked against `--ta-dump` scenes overlaid on the dumped frames).
- **Verified.** The playable path reaches the kitchen as before, frame 7050 at vblank 10166. The toy plane's shadow
  shows at half intensity on the table, with no stray darkening. Kit tests: 307 passed.

**The host side, after Lodoss (step 1 of PHASE_D.md section 11; DecompPipeline 63dd1bb):**

- **The C++20 host.** The kit has a `host/` folder of C++20 files, built at `/W4 /WX /permissive-`. The guest runtime,
  the renderer and the SDK modules stay C with the judge's flags. `host_main.cpp` owns `main`. It installs the crash
  reporter, then calls `port_main` (runtime/main.c) with one argument list.
- **The argument list.** It starts with the defaults, then the settings, then the command line. A later option wins,
  so `host_arg` now returns the last match.
- **The data folder.** The default is `<exe>\data`, or `PORT_DATA_DIR`. It holds:
  - `settings.txt`: `key=value` lines, each one the option `--key value`;
  - `logs\port.log` and `logs\crash-<time>.dmp`;
  - `saves\`: an old `saves` folder beside the exe moves there once.
- **Scripted runs are unchanged.** A run with `--fixed-clock` (other than 0) or `--headless` reads no settings and
  gets no defaults. `--settings none` does the same for a play run.
- **Verified.**
  - The standard bounded run keeps its timeline: frame 900 at vblank 1793, frame 1500 at 2707. The run was slower in
    wall-clock time while xemu and three Ghidra JVMs ran.
  - A windowed run applied a test settings file, let the command line win, reported a bad line and logged to
    `data\logs`.
  - The kit tests also compile `host/*.cpp` at /W4 /WX, and the game-free and 400-line checks now cover
    .cpp/.hpp/.hlsl.
  - **Not yet exercised:** the crash dump.

**Steps 2 to 4 of section 11** (DecompPipeline f203ebb, 4783c67; TC `port/Start Game.bat`):

- **The window** (`host/host_window.cpp`).
  - Borderless full screen at the desktop mode is the default.
  - `--window` takes `full`, `fit` (the largest whole multiple of 640x480 that fits), `Nx` or `WxH`.
  - Alt+Enter and F11 switch modes, and the choice is saved. Input reads no keyboard buttons while Alt is held.
- **The menu bar** (`host/host_menu.cpp`, a Win32 menu on the SDL window, shown while windowed).
  - Display: full screen, window size, aspect (pillarbox; wide is greyed until D8), VSync and a frame-rate counter
    in the title.
  - Audio: volume (SDL stream gain; the WAV dump is not scaled) and mute when unfocused.
  - Input: rumble and pause when unfocused.
  - Every choice applies at once and is written to `settings.txt` as its option (`window`, `vsync`, `fps-counter`,
    `volume`, `mute-unfocused`, `rumble`, `pause-unfocused`).
  - Alt+letter opens a menu.
  - No dialogs yet: the frame-rate cap comes with D7, the visual options with D8.
- **`Start Game.bat`.** It builds what changed (`--jobs 4`), then runs on game.json's disc with `--seconds 86400`.
  Its arguments pass through to port.exe.
- **Verified.**
  - A 2x window keeps a 1280x960 client area under the menu bar.
  - The keyboard-driven menu set the frame counter, rumble off and 50% volume, and wrote them beside the user's own
    lines.
  - F11 saved `window=full` and Alt+Enter saved `window=2x`, with the output following each switch (2133x1600 frame
    in full screen).
  - `Start Game.bat --seconds 6 --window 1x` built, then ran.
  - The standard bounded run keeps its timeline.
  - **Not yet exercised:** pause and mute on losing focus.

**Input** (DecompPipeline f718b66):

- **The pad.** The kit's `sdk/maple_pad.c` puts a standard controller on port A0, in the console's 0x34-byte record
  with type 1 and caps 0xf06fe. Port A1 is its vibration pack, every other port is empty.
- **The VMU screen** (DecompPipeline tc-vmulcd, landed f6ed85e): the card's LCD is modelled. The game's one image (a
  toy plane) arrives byte for byte as on Flycast. Display > VMU screen shows it beside or over the picture (off by
  default).
- **The host side.** `runtime/input.c` merges the first SDL3 gamepad with the keyboard:
  - Z/X/A/S = A/B/X/Y;
  - Enter = Start;
  - the arrows = the d-pad, and the stick at full deflection;
  - Q/W = the L/R triggers.
- **Scripted presses.** `--input NAME@VBLANK[+N]` scripts presses for automated runs.
- **Headless runs** read only the script.

**Renderer (D3):**

- **Autosort** (OIT) built clean with no changes. Translucency works.
- **The kitchen spikes are game output, not a renderer bug.**
  - **Where they come from:** type-5 near-clipped triangles. The clipped vertex is wrong, e.g. (-163211, -93550,
    1/w 0.1).
  - **How this was shown:** an independent rasterizer of the TA dump reproduces them.
  - **The likely culprit:** the game's clip code (readable `Lib_ClipStripTexEmitNear`, `Lib_ClipStripTexVertex3`
    8c070626, `Lib_ClipStripTexClipped` 8c070540, `Lib_ClipStripTexFlush`, `Lib_ClipStripVertexTex` 8c0707d4).
  - **Status:** proposed as its own task, not started.

## Emulator reference (Flycast as a tool)

`DecompPipeline/port/tools/emu_capture.py` drives `FlycastRedux/build-research-runtime/Release/flycast.exe`. It is
bounded and kills the process tree with taskkill /T. The maple-watch build has no control socket.

- **Modes:**
  - `--frames N,..`: the render generation count;
  - `--watch ADDR --values V,.. --around N`: frames paired by a guest word, e.g. the demo clock g_demoTime at
    8c0d63c4;
  - `--ram --at-pc PC`: 16 MB RAM dumps at a PC checkpoint, e.g. kmRender at 8c06cc48. Needs DynarecObservation,
    which is slow; allow `--seconds 540`.
- **The port's side:** `--dump-watch ADDR,..` logs guest words with each frame dump, and `--dump-ram 1` writes the
  RAM.
- **Input** (DecompPipeline fbe884c): the control socket can't press buttons. Screens past the attract run need a
  pad recording, made by playing once:
  - `--record FILE.fcmr --seconds 900` starts Flycast; close its window to finish.
  - `--replay FILE.fcmr` replays it during a capture.
  - Pair frames with the port's by a game word (`--watch`): the port's scripted input is not the recording's.
  - A 40 s smoke recording writes and replays. Capturing frames during a replay is not confirmed: under the
    2026-10-17 CPU load the replay run stayed at render 3 for 200 s, against 287 renders without one.
  - Next: a quiet machine, then a recording from the user (title → Training → fly → pause).

**Findings:**

- **Port frames are not emulator frames.** The port skips the movies. The demo starts at port frame 1818
  (g_demoTime 16165).
- **The recorded demo desyncs.** The port's host float maths differs from the SH-4's by a few ulps, about 1,177 words
  at demo start. The plane and HUD then go missing and the camera drifts, so frame-for-frame demo comparison cannot
  be exact.
- **Other differences from the console** (the emulator's value first, then the port's):
  - g_videoCable: 0 vs 1;
  - g_screenMargins: 18 vs 4;
  - g_displayModeCode: 0x38 vs 0x31;
  - g_defaultViewXform: 0 vs -4.37e-08. The port uses host cosf(pi/2), the console its FSCA table.

## Decomp defects found by playing (all fixed)

- **The lit strip emitter's UVs were host stack garbage (8c0728c8).**
  - **Effect:** the helicopter hull's env-mapped texture flickered between runs (frame 900 differed run to run).
    Each run had one random word in every strip vertex.
  - **Cause:** in raw.c, g_meshLightTexFn writes F+0x0c and g_meshColorFn writes F+0x24 (+0x18 in the same record),
    and fn_8c0757c8 reads the record whole, taking +24/+28 as the UVs. The readable C kept the colour function's
    output in its own local, so fn_8c0757c8 read past the 24-byte light array. The judge can't see a stack layout.
  - **Found by:** a hardware write watch on the stray word (it came through the store-queue view at 0xe0000000+).
  - **Fix:** redone by refine from the current file plus a note (PASS, 48 vectors): one 0x24-byte `LitVertex`
    record, as raw.c has it. The sibling emitters (8c071130, 8c071c18, 8c0721d8) already use +0x18.

- **Untested literal-pool constants were 0.0f in verified raw C.**
  - **Effect:** 8c02bc74 Menu_DrawVmuSelect laid out its no-VMU message in a 0x0 box and never returned.
  - **Cause:** the judge cannot see it, because no vector reaches that branch.
  - **Fix:** `core/asm_pool.fill_raw` now gives the readable agent the image's value, and 8c02bc74 was redone. One
    constant came back one ulp off (0.97f vs the image's 0x3f7851eb, the panel's depth).
  - **Audit:** only 2 matched files carry such placeholders, and 8c0479bc's readable C is already right. The audit
    covered only the "literal-pool constants (placeholders" block form.
- **Stack lights were 0x74 bytes; Light_Init clears 0x100.**
  - **Effect:** the clear overran stack locals (Menu_DrawBodySequence's body_rot, found by /RTC1). The original
    frames keep 0x100 per stack light.
  - **First fix, wrong:** a89c7c7 made Light itself 0x100. But Light is 0x74 inside 0x100-byte objects (S15's
    Emitter, whose fields follow at 0x74, and S07's LightBlock). LightBlock grew to 0x18c, so `Menu_SetupLight`'s
    `Mem_Zero(sizeof)` wiped `g_levelSelectCtrl`'s anim `out` pointer: the "NULL pose block" boot-ROM reads at
    0x20-0x34 at level select. That was a regression, not the game.
  - **Fix:** Light back to 0x74, with the rule in s19.h/s07.h. The 5 functions with a stack Light (8c02d97c,
    8c02da80, 8c02ed6c, 8c03039c, 8c03054c) were redone by refine with 0x100 storage. All 52 Light users verify,
    and a checked run to the mission has no RTC failure and no level-select ROM read.
- **rom_read.c** also models scalar SSE arithmetic (addss/mulss/...) on boot-ROM reads, as 0 (DecompPipeline 032853a).
- **The title-screen boot-ROM reads at 0x0/0x4 were the port's, not the game's** (corrected 2026-10-27; first traced
  with the kit's rom_read caller log, DecompPipeline 95832ba).
  - **What was seen:** `fn_8c075224` (u = (n.x+1)/2, v = (n.y+1)/2) read its source at 0x0, 0x8, 0x10... about 24000
    times a second in the title and attract scenes, each an access violation. `src/rom_uv.c` (game.json `wrap`
    8c075224) handed it zeros, so every env-mapped strip got UV (0.5, 0.5).
  - **The real cause** (ta-route, `coord\s\cli\ta-route.result.md` finding 2): fn_8c075224 reads its source through
    **r6**, and the game calls it through the guest pointer `g_meshColorFn`. The port's dispatch passed r4, r5, r6 in
    order, so its second parameter got r5 (the UV pointer, null for a group without `MESH_GROUP_UV`). The console
    never reads the boot ROM there.
  - **Fix:** DecompPipeline 2d8c81c (fix B): a dispatch row whose function skips or reorders r4..r7 gets an adapter
    that reads the right registers (30 in Toy Commander). Env-mapped surfaces now reflect as on Flycast, and the
    rom_uv wrap is gone from game.json (lockstep identical without it). `src/rom_uv.c` is no longer built.
- **Checked builds** (`build.py --checked`) now log the /RTC message, which names the corrupted local.
- **A wrong call argument in a branch no vector reaches (8c031de0 Menu_HandleInput).**
  - **Effect:** after name entry, `Save_WriteProgress` overran its 16-byte file name (/RTC: 'fileName' corrupted).
  - **Cause:** the END branch copied `file_name` ("TOY_COMM."+name) into `g_vmuPlayerName`. The original copies
    `g_nameEntryName` (r1 = 0x8c0a61a8 at 8c03156c). The judge passes either way.
  - **Fix:** redone by refine from the current file plus a note (PASS, 73 vectors), not by hand.

## The float-argument checker gap (from D3, still open on the verifier side)

- **The bug:** readable `Xmtrx_Scale(f32 scale, ...)` dropped `scale`, which on the SH-4 stays in fr4 through a tail
  call. Fixed in tooling (DecompPipeline 40930a3: `arg_passthrough.scan(carry=True)` and a context note) and in TC
  8c061af8.
- **Still open:** a verifier-side check, so this class fails a judge, e.g. poisoning fr4..fr11 that no declared
  parameter seeds.

## Known gaps

- FMV: the movies play (DecompPipeline tc-fmv2, landed a546112 on 2026-10-28; `coord\s\cli\tc-fmv2.result.md`).
  The 8 Sdk_Movie* are compiled game functions; the kit's gdFsReqRd32 had returned 0 for "done", so every movie quit
  at once. Picture: 97.8 % of a movie frame's bytes equal Flycast's (SSIM 0.992); the decoder's three copy handlers run
  with FPSCR.SZ=1 (project.json `fpscr_sz_from_caller`; judged on their SZ=0 body only, the user's call 2026-10-27).
  Sound: within 0.1 dB of Flycast (game.json `not_code` keeps the port's thunks off the decoder's table). Only the
  first movie frames are compared with Flycast so far.
- Lockstep on the VGA recordings (`ls_vga`) is blind after the intro movie: on all 10, at the movie -> scene load the
  console runs two frames in one vblank and the port is paired 2 frames late (port frame 2312). The movie fix alone
  does the same (cross-check 2026-10-28), so it is the lockstep frame-building case, not the heap. The TV recordings
  (`ls_ta`) compare in full.
- Sound: the engine loop's update timing and the CD music level (see above). The envelopes and DSP need nothing.
- The near-clip spikes: fixed 2026-10-27 (next action 4).
- Modifier volumes: exclusion and two-parameter volumes (unused by this game in the 10 recordings).

## Next actions

1. Play the Training mission with real input and fix what breaks: done by the user, who played the first few
   missions a few days before 2026-10-28 ("I played the first few missions a Feew days ago so I don't expect that
   to have changed"). Later changes are checked by the lockstep recordings.
2. Sound: done (above). A possible follow-up is to check the Audio64 0xad loop rule against the driver's ARM code.
3. Modifier-volume shadows: done (above).
4. The near-clip spikes: fixed (2026-10-27). The user approved the store-queue callee rule (DP 6ba0d8a) and the
   pipeline redid the 7 functions (TC 396ecd0); after it, all 145 far vertices' x y z u v equal Flycast's and the 10
   recordings show no divergence. The history follows.
   Cause found (2026-10-27, `coord\s\cli\near-clip.result.md`). The clipped corner's position
   matches Flycast, but its u,v and colours are the previous corner's. The helper 8c074f18 (via 8c074e84) writes
   them into the store queue through a pointer argument. The judge's store-queue model (DP TcSq) counts that as no
   store, so every judged C of Lib_ClipStripTexEmitNear (8c0702b0) and Lib_ClipStripColorEmitNear (8c06fd38)
   copies the old block over them. Waits for the user's decision on that judge change; then the pipeline redoes the
   two functions (redo notes in the result).
5. The Lodoss host layout (PHASE_D.md section 11): steps 1 to 4 are done (above). Left for phase E: the release
   launcher (disc picker, `runtime/` layout). The frame-rate cap dialog goes with D7.
6. D7: interpolated rendering at 144 fps+, with the simulation at the original tick.
7. **aire6Boss: no longer hangs (2026-10-27, `coord\s\cli\aire6-hang.result.md`).** On DP 469c64d with TC 4554690
   there were 0 hangs in 9 runs, and 0 in 3 with PORT_STACK_ZERO. The camera loop ran 196 times in the mission, and
   every run of it finished. The likely fix is TC 5632d6e, the 10-20 redo of 8c012a6e. Input:
   `coord\agents\aire6-hang\h6n7.input`. Side finding: `--start-scene G,N` no longer reaches a level, because the
   game selects scene (10,1) at boot. The history follows.
   Was: aire6Boss (house 6, level 7) hangs in Camera_CollideAndAttach (7 runs in 9). Lib_PoseMixerInit copies pose
   joints that the motion leaves unset, so they hold host stack leftovers. Anim_ReadFrame matches the original;
   on the console those joints hold old SH4 stack bytes.
   - DP 64e224b adds PORT_STACK_ZERO (off). With it, every run is the same and lockstep still matches, but zero
     hangs every time.
   - Decided (2026-10-19): the pose bytes are neither a kit init value nor a matched-C fault. A cdb data
     breakpoint shows no reads of the per-run word from boot to the hang. The console's bytes there differ
     between two boots. So the hang's input is a host local, not guest pose data.
   - Next (port only): break in the loop at readable 8c012a6e.c:221, read hit_near and pivot_far, then follow the
     bad one into Grid_Raycast.
   - Flycast now loads the unlocked card (DP r15-phased 747bb26: the kit's VMU root block; 9664945: hw_check
     --vmu). The details are in the monitor's notes, tc-playtest-and-missions.md, "aire6Boss decided".
