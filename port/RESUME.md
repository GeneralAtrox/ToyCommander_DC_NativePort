# Port: where phase D stopped (2026-10-17, account switch)

## Current step

**D3, TA parser and renderer.** The autosort (OIT) work was in progress when the session stopped.

- **Working and verified** (DecompPipeline bda077a, and the parser/renderer part of 3ad262f, built and run before
  the OIT edits):
  - the intro text, title, "Press START" and the demo HUD draw;
  - since the Xmtrx_Scale fix, the **3D attract demo** draws too: the kitchen, textured and fogged, and the intro
    saucer.
- **Not built:** autosort, committed as WIP in 3ad262f. It is:
  - `pvr/pvr_oit.c` and `pvr/pvr_oit.hlsl` (gather and resolve);
  - the `shade()` split in `pvr/pvr.hlsl`;
  - the three fxc rules in `CMakeLists.txt`;
  - `draw_translucent`/`bind_pipeline` in `pvr/pvr_draw.c`.

  The first build may hit fxc /WX warnings in the resolve loops (dynamic indexing of `list[]`).
- **Known artifact:** long grey/red spikes in the kitchen demo, starting off the left edge. The TA dump at frame 2100
  shows legitimately near-clipped vertices (x about -9000 px, 1/w = 0.1). It is not yet known whether the spikes are
  real game output or a renderer bug; a Flycast reference frame decides it.
- **Logged, still open:**
  - modifier volumes from frame 13 (D6 work);
  - `TODO pvr: a vertex with 1/w <= 0` (frame 79);
  - `pvr_read_frame` (frame-buffer read-back).

## The float-argument checker gap

- **Bug:** readable `Xmtrx_Scale(f32 scale, ...)` discarded `scale`. On the SH-4 it stays in fr4 through the tail
  call to `Xmtrx_MulLoaded`, and the loader `Xmtrx_LoadScale` reads fr4. The port passes arguments in C only, so
  every posed mesh's scale was garbage and meshes collapsed to a point: no 3D at all.
- **Why the verifier passed it:** each function is checked alone, with fr4 seeded from the trace.
- **Fixed so far:**
  - **Tooling** (DecompPipeline 40930a3): `core/arg_passthrough.scan(carry=True)` flags a float argument register
    left unwritten into a call whose callee does not take it, and context.md tells the agent to write
    `sh4_set_fr(N, param)` first.
  - **TC:** `8c061af8` redone through `refine.py run --redo` with that note. The output is `sh4_set_fr(4, scale);`,
    and all 48 dev vectors pass. Committed in TC with this note.
- **Audited:**
  - 32 carried float registers in TC. Only Xmtrx_Scale's value is read downstream; the rest are `pass_*`
    placeholders their callees ignore.
  - 17 readable read-before-write sites of fr4..fr11. All forward leftovers into ignored parameters, except
    `Xmtrx_LoadScale` (fed by the fix) and `Vec3_ProjectToScreen` (entry fr4/fr5 times 0, harmless unless inf or
    NaN).
- **Still open:**
  - a verifier-side check, so the class fails a judge instead of relying on the context note. For example, poison
    fr4..fr11 that no declared parameter seeds;
  - a whole-catalog `--redo` is not needed for TC.
- **Also found:** the boot ROM read (a NULL UV pointer in textured groups without UVs), which the kit's
  `runtime/rom_read.c` now handles.

## Next three actions

1. **Build the WIP autosort.** Run `cd port && python tools/build.py --engine --run --seconds 45 -- --fixed-clock 1
   --dump-frames 900,1500,2100`. Fix any fxc or /W4 warnings at the cause, check the translucent HUD and attract
   frames, then commit (drop "WIP").
2. **Get emulator reference frames.** Write `DecompPipeline/port/tools/emu_capture.py` (Flycast as a tool only,
   bounded, taskkill /T). It drives `C:/Projects/FlycastRedux/build-maple-watch-runtime/Release/flycast.exe` through
   its workbench: control socket, `pvr-present` recorder, `framebuffer_bytes`, `DreamcastRtcSeed`; see
   `FlycastRedux/docs/workbench/Workbench.md`. An agent was started on it and stopped before writing anything.
   Compare frames 300/900/1500/2100 and settle the spike question.
3. **D4: input.** Write the Maple module (`sdk/maple_*.c`) and SDL3 input, so the menus can be driven.

**Also pending:** the relayed direction to mirror Lodoss's port layout (C++20 host side, vcpkg x86, desktop and
launcher layers). Update PHASE_D.md with a "mirrored from Lodoss" section before going further.

## Playtest estimate

- **Today:** the port boots through the intro, the title and the 3D attract demo, but takes **no input** (Maple is
  still stubs: pdGetPeripheral etc.).
- **"Boots to the main menu and takes input":** after D4, about one working session (a few hours) once autosort
  builds.
