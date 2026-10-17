# Port: where phase D stands (2026-10-17)

## Current state

**D4 done: the front end and the first mission run with input.**

In a bounded run, scripted presses take the game from the title through the VM warning, the main menu and level
select into the Training mission (the kitchen, in game with the HUD).

The command:

    python tools/build.py --engine --run --seconds 120 -- --fixed-clock 1 --input START@900,START@1200,A@1500,A@1800,A@2100,A@2700,A@3300 --dump-every 150

To play it, use `-- --window 1280x960` and no `--input`.

**Input** (DecompPipeline f718b66):

- **The pad.** The kit's `sdk/maple_pad.c` puts a standard controller on port A0, in the console's 0x34-byte record
  with type 1 and caps 0xf06fe. Port A1 is its vibration pack, every other port is empty, and there is no VMU LCD.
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
- **The title-screen boot-ROM reads at 0x0/0x4 are the game's own** (traced with the kit's new rom_read caller log,
  DecompPipeline 95832ba).
  - **The path:** `MeshIter_NextGroup` passes a NULL UV source for a group without `MESH_GROUP_UV` (the original
    sets `r5 = 0`, 8c060d5c). The textured emitter `fn_8c071130` hands it to `g_meshColorFn`, and slot 0 of
    `g_meshColorFns` is `fn_8c075224` ((u+1)/2), which reads it.
  - **On the console** those UVs come from BIOS bytes. In the port they read 0, so UV (0.5, 0.5): the centre texel.
    Nothing to fix.
- **Checked builds** (`build.py --checked`) now log the /RTC message, which names the corrupted local.

## The float-argument checker gap (from D3, still open on the verifier side)

- **The bug:** readable `Xmtrx_Scale(f32 scale, ...)` dropped `scale`, which on the SH-4 stays in fr4 through a tail
  call. Fixed in tooling (DecompPipeline 40930a3: `arg_passthrough.scan(carry=True)` and a context note) and in TC
  8c061af8.
- **Still open:** a verifier-side check, so this class fails a judge, e.g. poisoning fr4..fr11 that no declared
  parameter seeds.

## Known gaps

- No sound, music or FMV (Sound_InitDriver, ac*, Sdk_Movie* are stubs).
- No VMU (bu* stubs): no saves.
- The near-clip spikes.
- Modifier volumes (D6).
- `pvr_read_frame`: frame-buffer read-back.

## Next actions

1. Play the Training mission with real input and fix what breaks. The PLAYTEST READY message has gone to the
   monitor session.
2. VMU saves on the host (bu* in a kit module), so progress is kept.
3. Sound (AICA / ac* layer).
4. The near-clip spike task.
5. The relayed direction to mirror Lodoss's port layout: a C++20 host side, vcpkg x86, desktop and launcher layers.
   Add a "mirrored from Lodoss" section to PHASE_D.md first.
