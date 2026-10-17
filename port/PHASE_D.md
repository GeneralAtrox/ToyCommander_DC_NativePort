# Toy Commander native port: phase D design (graphics, plus input pulled forward from phase E)

Written 2026-10-16 before building; RESUME.md has the current state. Section 9 lists the user's decisions.

**Objective:** the complete front end, then the first mission playable. Sound and movies stay silent and skipped.

**User's goals (2026-10-16):**
- Render at the desktop's resolution and refresh rate (2560x1600 at 144 Hz here), not 640x480.
- Improvements such as volumetric lighting and real-time shadows are allowed, but the user reviews the look first.
- Build each system once, at the SDK and hardware boundary, so later screens and missions need no rework.

The measured call inventory behind this design is PHASE_D_INVENTORY.md (a read-only scan of the readable C).

## 1. What the front end and first mission reach

### 1.1 How Toy Commander draws

- **The game never uses Kamui's strip or vertex API.** Its engine writes PowerVR TA parameter words (polygon
  headers, vertices, modifier volumes, user-clip blocks) straight into Kamui's vertex buffer in RAM.
  - r14 is the write pointer of the current list.
  - `Lib_VtxListSelect*` saves and switches it per list (`g_listPtrs`, `g_curListPtr`).
  - `Pvr_EndPass` stores each list's end back.
- **Kamui only frames the work:** `kmBeginScene`, `kmBeginPass`, `kmEndPass`, `kmRender` and `kmEndScene`, plus
  textures, fog, clip and the background plane.
- **So the renderer reads the TA stream itself,** between each list's start and end, at `kmRender`. That is the
  hardware's format: Kamui 1, Kamui 2, Ninja and direct-PVR games all end in it.

### 1.2 What the stream contains

**Parameters the game writes**

| Parameter | Writers | Notes |
|---|---|---|
| Polygon header (pcw, isp, tsp, tcw) | `Lib_PolyHeaderEmit`, `Lib_ModVolBegin/End` | tcw and the tsp size bits are built once per texture in `Texture_CreateSurface` |
| Vertex type 0 (packed colour, untextured) | `PvrVertex_WriteColor`, `Draw_PutLineVertex` | HUD, flat rectangles, lines |
| Vertex type 1 (float colour, untextured) | `Lib_VtxEmitColorF/AF` | lit meshes, clipped strips |
| Vertex type 3 (packed colour, textured, 32-bit UV) | `PvrVertex_WriteTex(Attr)`, sprites, text | the offset colour is used (PCW bit 2) |
| Vertex type 5 (0x40-byte float colour, textured, 32-bit UV) | `Lib_VtxEmitTexF` | clipped 3D strips |
| Modifier volume triangles | `Pvr_EmitModifierTriangle` | from `MeshNode_DrawModVol`; the mod lists are sized 0 (off) in the default config |
| User tile clip (PCW type 1) | `Pvr_EmitListClip` | one per list, with a dummy triangle before it; stale words stay in the 32-byte slots |

Not seen: intensity vertices, sprite parameters, 16-bit UVs or palettes. Palette RAM is never written. Some
`game.h` macro names are wrong:
- `KM_TEXTYPE_TWIDDLED` 0x900 is Kamui's RECTANGLE (linear) type;
- 0xb00 is STRIDE;
- `PVR_PCW_UV16` 0x4 is the Offset bit.

**Textures.** The formats are ARGB1555, RGB565 and ARGB4444, in rectangle (linear) or stride layout. Twiddled and VQ
data arrive only through a .pvr file's PVRT header word, which passes through as the Kamui texture type. Texture
memory is a 4 MB area that Kamui manages.

**Translucency.** Toy Commander's single pass has `dwRegionArrayFlag` 0 = **autosort**: the PowerVR sorts
translucent polygons per pixel. Submission order is not good enough for a faithful image.

### 1.3 Kamui 2 calls reached (16.3.0)

| Group | Calls |
|---|---|
| Device and display | `Km_InitDevice`, `Km_SetCallback11` (line-mode callback), `kmSetDisplayMode`, `kmSetBorderColor`, `Km_GetVersionInfo` (non-zero only), `Km_AdjustDisplayPosition`, `Km_SetCallback` (slot 8: the game's vblank callback) |
| Scene | the five above; `Km_SetClipRect` (2,762 calls a minute); `Km_GetQueueStatus`, `Km_GetTextureStatus`, `Km_GetFrameCounter`, `Km_WaitVSync`. Frame pacing goes through the game's own `Gfx_SetVsyncInterval`, which writes `g_kmDriverState.vsync_wait`: 2 (30 Hz) while a scene runs, 1 (60 Hz) when paused and in menus |
| Textures | `kmCreateTextureSurface` (705), `Km_SetFlag8Value` (stride width), `kmLoadTexture` (705), `kmFreeTexture`, `Km_ReadSurface` (texture readback and screenshots), `Km_GetFrameBufferSurface` |
| Fog | `kmSetFogTable` (128-entry density table built with powf), `kmSetFogTableColor`, `kmSetFogDensity` |
| Background | `Km_StripContextPrepare/Commit`, `Km_SetBackgroundPlane` (one ARGB colour) |
| Dead in this build | `Km_RenderToTexture` (its wrapper has no callers) |

### 1.4 Peripherals

- **Called:**
  - `pdExecPeripheralServer` once per poll;
  - `pdGetPeripheral` for ports 0, 6, 12 and 18;
  - `pdVibMxIsReady/Start/Stop` (rumble packs);
  - `pdVmsLcdIsReady/GetDirection/Write`;
  - the `bu*` backup calls (VMU saves).
- **Not called:** keyboard, mouse or light gun (the on-screen cursor is pad-driven).
- **Fields of the peripheral record the game reads:**
  - +0x04 capabilities;
  - +0x08 buttons held (press and release are derived in game code);
  - +0x18 and +0x1a, the R and L triggers (0-255);
  - +0x1c and +0x1e, the stick (signed);
  - **+0x24 a name pointer and +0x30 a type pointer.** This is not the public `sg_pad.h` layout (old@0x24,
    info@0x28). The kit module must take the layout of the Shinobi version linked, read from the library code,
    not from the header.

### 1.5 Timing

- **The game runs on a variable timestep, not on the vblank count.**
  - `Clock_Update` reads the 781,250 Hz TMU counter (`Sy_TimerGetCount`), giving integer milliseconds:
    `g_frameTicks`, `g_timeStep` and `g_gameTime`.
  - `World_StepPhysics` cuts a frame into 8 ms substeps, keeping the remainder, or 3 substeps above 24 ms.
- **Demos replay recorded timesteps.** Attract mode is therefore deterministic whatever the frame rate, which the
  automation (section 7) relies on.

### 1.6 Screen size

- **The engine reads its screen size from globals.** `g_screenWidth` and `g_screenHeight` (floats, written only by
  `Display_Init`, default 640x480) have about 100 readers.
- **3D projection.** `Projection_SetPerspective` takes a vertical FOV (49.4°), and `scale_x` follows width/height.
- **HUD.** `Viewport_Layout` and `g_screenMargins` place the HUD as insets from the viewport.
- **Hard-coded 640/480 or 320/240 literals** appear in about 24 functions: front-end layout, `Movie_DrawFrame`, and
  the clip in `Pvr_BeginPass`.

### 1.7 Missing engine code: a pipeline gap, not a port job

**17 engine functions have no readable C,** so the port stubs them. Without them no mesh is drawn: they are 72% of
all stub calls in a 60 s run.
- **The 10 mesh polygon emitters** in `g_meshEmitSets` (8c0a7758): 8c070bbe, 8c071130, 8c071742, 8c071c18, 8c0721d8,
  8c07270c, 8c0728c8, 8c072ae8, 8c072c24, 8c072df4.
- **Their 5 helpers:** 8c070b30, 8c0710a0, 8c0716b4, 8c071b88, 8c072148.
- **The vertex leaf 8c0757c8.**
- **`Lib_VtxRepeatPrevTex` 8c075850.**

They are reached only through a data table (catalog callers = 0), so `extra_functions` never listed them. The fix
belongs in the pipeline, for the whole class:
1. a catalog/closure check for engine-range code reached only through function-pointer tables, to find every such
   function, not just these;
2. add the tables to `catalog_overrides` `entry_tables`;
3. run the usual prepare, Haiku match, designers and readable rounds.

A hand-written stand-in would be unverified game behaviour, which the rules exclude.

## 2. Where each piece lives

The rule: if any other Dreamcast game could use it unchanged, it goes in the kit. Toy Commander keeps only
game-range hardware functions and config.

| Piece | Where | Why |
|---|---|---|
| Window, D3D11 device, swap chain, present pacing, frame capture | kit `runtime/gfx/` | host-only, no SDK knowledge |
| TA parser, PowerVR state to D3D11 (ISP/TSP/TCW), lists, autosort translucency, modifier volumes, fog table, background plane, tile clip | kit `pvr/` (new) | defined by the hardware; every DC game ends here |
| Texture memory (8 MB VRAM, 32/64-bit areas) and texture decode (twiddle, VQ, pal4/pal8, 1555/565/4444/YUV422/bump, stride, mips) | kit `pvr/` | hardware formats; TC uses three, Spawn and later games the rest |
| Kamui 2 API (scene, pass, render, status, textures, fog, clip, background, display mode, system configuration) | kit `sdk/kamui2_*.c` | **now**, not "when a second Kamui 2 game exists": Kamui 2 is an SDK at a version, and writing it TC-bound first means writing it twice |
| Kamui 1 (Spawn) | kit `sdk/kamui1_*.c`, later | feeds the same TA parser through its strip/vertex calls |
| Maple: pd* pads, rumble, VMU LCD, plus host input and the script player | kit `sdk/maple_*.c` + `runtime/input/` | Shinobi API; layout by library version (1.4) |
| `hw.c`, `display_hw.c` | TC `port/src` | game-range hardware functions |
| Front-end scripts, golden frames, watched globals, the aspect policy | TC `port/` (game.json, `tests/`) | game data and choices |

**What moves to the kit:**
- **`km_scene.c` and `km_status.c` move, rewritten against the SDK's own semantics.**
  - Kamui 2's structures (`KMSYSTEMCONFIGSTRUCT`, `KMPASSINFO`, `KMVERTEXBUFFDESC`, `KMSURFACEDESC`) get kit-local
    declarations, written from the documented layout. They don't use TC's designer field names. The kit module then
    needs only the registry's function names, plus `g_kmDriverState` for the vsync wait the game writes.
- **List starts come from the pass's buffer percentages, as Kamui computes them,** not from TC's `g_listSizes`.
- **`display_hw.c` then calls the kit's system-configuration call where the original called Kamui (8c06cd34),**
  instead of leaving it out. That is closer to the original, and it removes the TC binding.

**The store-queue XOR goes into the kit's memory map.**
- The game turns a list start into a store-queue address (`^ 0x4c000000` → 0xe0xxxxxx). `Lib_VtxRepeatPrevTex`
  reads back through `^ 0x6c000000`.
- Today `km_scene.c` picks starts so that the XOR lands in cached RAM, and the read-back would then miss.
- The generic fix is a third RAM mirror at 0xe0000000, the store-queue window with QACR = area 3, next to the
  existing P0/P2 mirrors. The 32-bit large-address-aware process has that range free; to confirm at build.
- Kamui then returns its true P2 addresses, and both XORs work unchanged.

## 3. The D3D11 backend (32-bit)

**Language.** C with `COBJMACROS`, like the rest of the kit, at /W4 /WX. The shaders are HLSL, compiled at build
time by the Windows SDK's `fxc` into headers. No runtime compiler, no new dependency: d3d11, dxgi, WIC and XInput
are all in the Windows SDK.

**Frame flow, at `kmRender`:**
1. Parse the five lists of the bank just closed into draw batches: one batch per polygon header.
   - Vertices are already projected to 640x480 screen space: x and y in pixels, z = 1/w.
   - Strips become triangle lists.
2. Upload them into one dynamic vertex buffer, about 2 MB per bank, and reuse it each frame.
3. Draw, in the PowerVR's order:
   1. background plane;
   2. opaque;
   3. opaque modifier volumes (stencil);
   4. punch-through (alpha test at the PT reference value);
   5. translucent, then translucent modifier volumes.
4. Present, paced by section 6.

**Coordinates.**
- Screen x and y map to the output through one transform: 640x480 to the 4:3 rectangle, or wider (section 5).
- Depth is 1/w, as the PowerVR compares it:
  - a 32-bit float depth buffer;
  - the ISP compare modes mapped to D3D comparisons (the PVR's "greater" convention on 1/w);
  - per-pixel 1/w for perspective-correct UV and colour.

**Texturing.**
- TSP: the filter (point, bilinear), U/V clamp, flip, the 4 shading instructions (decal, modulate, decal alpha,
  modulate alpha), the source and destination blend factors (the 8 PVR factors), and alpha use.
- The offset (specular) colour comes from PCW bit 2.
- One pixel shader with a constant block of state per batch. Pipeline state objects are cached by state hash.

**Translucency, faithful.**
- **Autosort:** per-pixel linked lists (an order-independent transparency UAV pass, then sort and resolve). This
  approach is adapted from Lodoss's `render_d3d_transparency*` (MIT, the user's own).
- **Presort passes:** drawn in submission order, for games that choose presort.

**Modifier volumes.** PowerVR inclusion/exclusion volumes through the stencil buffer. The "cheap shadow" mode
switches the affected pixels to the polygon's second parameter set (or the shadow intensity). Toy Commander's
default config sizes the mod lists at 0, so these are built when the stream first reports one (section 7).
Built (`pvr/pvr_modvol.c`): opaque inclusion volumes in cheap shadow mode. Toy Commander sets the intensity to 0x80
and draws entity shadows this way. Exclusion, translucent and two-parameter volumes are logged as to-dos.

**Fog.** The 128-entry table indexed by the PowerVR's 1/w exponent and mantissa, the fog colour, and the density
register. The game's own table goes to a 1D texture, so it matches without a formula.

**Clip.** User tile clip blocks become scissor rectangles (inside or outside, per the PCW). `Km_SetClipRect` sets
the global one.

**Texture conversion (`pvr/pvr_tex.c`, `pvr/pvr_vram.c`).**
- `kmCreateTextureSurface` allocates in an emulated 8 MB VRAM (first fit, Kamui's 4 MB budget enforced as the game
  configured it). It fills `KMSURFACEDESC` with the VRAM address, as Kamui does, so the game's own tcw build is
  unchanged.
- `kmLoadTexture` copies the data as stored and bumps that range's generation number.
- At draw time a tcw plus the tsp size bits look up a cache entry keyed by (address, format, size, layout,
  generation).
- Decode to RGBA8:
  - twiddled via a Morton table;
  - VQ (codebook of 256 x 2x2, twiddled indices);
  - pal4/pal8 from palette RAM (kept, with its format register);
  - 1555/565/4444, YUV422, bump; stride and rectangle; mip chains.
- The decode is adapted from Lodoss `setup/pvr.cpp` (MIT, the user's own; notice kept).
- `Km_ReadSurface` re-encodes from VRAM for a texture, or from the last frame for the frame buffer, so the game's
  readback paths (screenshots, `Texture_ReadPixels`) work.

**Native resolution.**
- The swap chain is created at the window's client size. Full screen is borderless, at the desktop mode queried
  from DXGI, so 2560x1600 here with no hard-coded size.
- Everything is drawn directly at that size. The PowerVR's sub-pixel float coordinates make that crisp, with no
  upscaling pass.
- Faithful: bilinear when the TSP asks for it, point otherwise; no MSAA, no anisotropy. Both are options for the look
  review.

**Files (each ≤ 400 lines):** `runtime/gfx/gfx_{device,present,capture}.c`; `pvr/ta_{parse,batch}.c`,
`pvr/pvr_{state,draw,oit,modvol,fog,tex,twiddle,vram}.c`, `pvr.hlsl`, `pvr_oit.hlsl`; `sdk/kamui2_{scene,tex,misc}.c`.

## 4. Input

**The pad.** The kit's Maple module fills the game's peripheral record for each port in the library version's
layout (1.4). It reports a standard controller in port A, and a rumble pack once rumble is wired up.

**Default mapping.** The Dreamcast face buttons sit where the Xbox ones do.

| Dreamcast | XInput pad | Keyboard |
|---|---|---|
| A / B / X / Y | A / B / X / Y | Z / X / A / S |
| Start | Menu (Start) | Enter |
| D-pad | D-pad | arrow keys |
| Analog stick | left stick (deadzone handled by the game's own 2/3 digital threshold) | arrows also drive the stick at full deflection |
| L / R triggers (0-255) | LT / RT | Q / W |

- **Remapping:** `input.ini` beside the exe. **Rumble:** `pdVibMx*` drives XInput motors: power to strength, frequency ignored at first.
- **VMU LCD.** `pdVmsLcdIsReady` reports no LCD. An optional on-screen LCD comes later.
- **Saves.** Done early, in D6 (the monitor's order): the kit's `sdk/bu_vmu.c` gives the Shinobi `bu*` API a memory
  card in A1 on a host card image (`vmu_save_A1.bin` in `--save-dir`, the console's flash layout), and the vibration
  pack moves to A2. `--vmu none` keeps the no-VMU path for its scripts (risk in section 10).
- **Sound and music.** Also pulled into D6, which changes the objective's "silent" (the monitor's order).
  - Audio64's AC/AM calls run on a kit AICA voice model, and CD audio plays from the image's audio tracks.
  - Everything is mixed at each vertical blank to SDL3, with `--audio on|off` and `--audio-dump FILE.wav`.
  - RESUME.md has the details and what is inferred.

**Backend.** XInput plus Win32 keyboard messages, as briefed: no dependency.
- PORT_PLAN decided SDL3 for window, input and audio, and SDL3 would also cover non-Xbox pads and hot-plugging.
- Section 9 asks which to use. The Maple module talks to a small `host_input` interface, so either backend plugs in
  without changing it.

## 5. 4:3 content on a 16:10 display

**Faithful default: pillarbox.** The 640x480 frame is scaled to the full height, 2133x1600, centred, with black
bars. It is exactly what the game draws, and it is the reference for every regression image.

**Hor+ for 3D, with the HUD anchored: let the game lay itself out wider.**
- **The mechanism.** The kit's display mode tells the engine its screen is 768x480 (16:10) through `cfg.width`, the
  same field the engine's PC heritage reads. Then:
  - `Projection_SetPerspective` keeps the vertical FOV and widens the horizontal one: hor+, with the culling and
    frustum widened by the game itself;
  - `Viewport_Layout` spans the wider screen, so split-screen widens too;
  - the HUD rectangle is inset from the viewport edges, so the HUD anchors to the real corners;
  - the menus that centre on `g_screenWidth` stay centred.
- **What breaks.** The ~24 functions with literal 640/480 or 320/240 coordinates would sit 64 px left of centre
  (PHASE_D_INVENTORY.md section 7). Fixing them would mean changing verified game code, which the rules
  forbid.
- **Why the TA stream can't separate them.** The renderer cannot tell 2D from 3D reliably at that level: both are
  screen-space, and "no depth test" also marks skies and effects.
- **Proposal:**
  1. ship the pillarbox;
  2. run the wide mode as an automated experiment: every scripted screen captured at 768x480, and the off-centre
     ones listed;
  3. decide with the user from that list: accept small offsets, keep 4:3 for some screens through a documented
     config rule (not per-screen code), or stay 4:3.

The game's own anamorphic 16:9 option (`Display_ApplyWidescreen`) is not the route: it squeezes 3D into 640 and
leaves the HUD unscaled, which needs a stretch.

## 6. Frame rate: the original tick, rendered at 144 Hz or more (user decision, 2026-10-17)

**The decision.** The simulation keeps the console's tick: 30 Hz in play, 60 Hz in menus (`vsync_wait` 2 or 1).
Rendering runs at the display's rate, 144 Hz or more at 2560x1600, interpolating transforms and the camera between
the last two simulation states. Game timing is not rescaled, and verified C is not changed. This replaces the
"faithful 30/60, native rate as an experiment" plan. The TA stream can't be interpolated (projected vertices, no
identity), so the interpolation happens one step earlier, in guest state, around the game's own drawing code.

**Two modes, one simulation.**

| Mode | Presents | Use |
|---|---|---|
| `--present tick` | each game frame once, as the console does | goldens, Flycast comparisons, `--regress` (the default with `--fixed-clock`) |
| `--present interp` | at the display's rate, interpolated | play (the default otherwise) |

- **The guest clock is virtual in both modes.** Each game frame advances the TMU, vblank count and RTC by its own
  `vsync_wait` interval, as `--fixed-clock` does. Play is the fixed-clock simulation paced to real time.

**How (PHASE_D_FRAMERATE.md has the design):**
- **The wrapper (built 2026-10-17, increment 1).** A game.json `wrap` on `Game_DrawViewports` (8c01937c) registers
  the game's drawing half. The tick runs unchanged; while its `kmRender` waits for the vblank, the kit draws extra
  frames through that half (`g_frameBeginFn`, `Game_DrawViewports`, `g_frameEndFn`), then puts guest RAM and the
  registered host state back. Blending S(n−1)→S(n) is increment 3. `--interp-verify` checks the restore, and the
  tick dumps match `--present tick`.
- **Present.** Uncapped or VRR (`ALLOW_TEARING` plus a limiter; `--fps N`), with no 30/60/144 constant. Rates come
  from `vsync_wait`, the guest vblank and the display mode.
- **What changes in the kit.** `kmRender`'s 60 Hz host-grid wait (`kamui2_scene.c`) and `gfx_present`'s sync
  interval 1.

## 7. Automation: each screen verified without hand testing

**Deterministic runs.** New port.exe flags:

| Flag | Effect |
|---|---|
| `--fixed-clock` | The TMU counter, the vblank count and the RTC become virtual: each `kmRender` advances time by (`vsync_wait`+1)/60 s, and nothing sleeps. A run is bit-reproducible and faster than real time |
| `--script FILE` | Input timeline keyed to vblanks: `120 press START`, `200 hold A 30`, `stick -1 0 from 300 to 420`, `wait-until global g_x == 3 timeout 600` |
| `--dump-frames LIST`, `--dump-every N` | PNG frames (WIC) at the output size and at a 640x480 reference size |
| `--headless` | Renders off-screen. `--warp` uses the WARP software rasterizer for GPU-independent images |

The watchdog and `--seconds` stay as the hard bound.

**Logs: the automated to-do list.** Every run appends, beside the stub log:

| Log | Content |
|---|---|
| `ta_stats` | Per-frame counts per list and parameter type. Unsupported or unknown PCW types, unseen texture formats or layouts, modifier volumes, list overflows: each class once, with the first frame |
| `kamui_todo` | Kamui calls reached with arguments the module does not yet handle |
| Watched globals | Logged when they change, from game.json `watch` (e.g. game mode, menu state), so every dump is labelled with the screen it shows. The names are config, so the kit stays game-free |

`must_work.txt` keeps its role. New stubs reached by a script are the next work items, so a new screen shows up as
log lines, not as a hand test.

**Regression set (TC `port/tests/`):**
- **Scripts:**
  - `boot.script` (splash, title, attract);
  - `frontend.script` (every main-menu branch: options, level select, VMU-less save prompt, back);
  - `mission1.script` (start mission 1, drive, fire, pause, quit).
- **Attract demos:** they replay recorded timesteps, so they cover mission rendering deterministically with no
  input.
- **Goldens:** PNGs approved once by the user, then compared each run. `tools/frames.py` reports the per-pixel error
  and a structural score, and makes a side-by-side and a diff image for each failure.
- **Faithfulness reference:** emulator captures (Flycast, used as a tool only) at the same scripted points, compared
  at 640x480 with a looser threshold, so "matches the console" is measured, not eyeballed.
- **The kit's test:** `tools/build.py --game ... --regress` runs all scripts, bounded, with `--fixed-clock
  --headless`, and fails on a new stub, an unknown TA class, a crash or a golden mismatch.

## 8. Order of work

| Step | What | Done when |
|---|---|---|
| D0 | Pipeline: the indirect-only engine functions (1.7). Kit: the store-queue RAM mirror, `--fixed-clock` | the class audit lists every such function; all have verified readable C; boot to the main loop unchanged |
| D1 | Window, D3D11 device, flip swap chain at the desktop mode, background plane colour, frame dump, `--headless` | splash frame dumps as a solid background colour; zero warnings |
| D2 | Kamui 2 kit module (scene, system config, textures into VRAM, fog, clip, background, status); `display_hw.c` calls it; `km_scene.c` and `km_status.c` deleted | boot unchanged; `kamui_todo` empty for the attract run |
| D3 | TA parser and renderer: opaque, punch-through, textured, fog, clip; then autosort translucency | splash, title and attract frames match the emulator captures |
| D4 | Maple module and host input; script player | `frontend.script` reaches every menu |
| D5 | Front end complete: every scripted screen gets a golden; fix each class the logs report | `--regress` green over the front end |
| D6 | First mission: modifier volumes if reported, mission scripts | mission 1 playable by hand and by script, goldens approved |
| D7 | Frame-rate decoupling (section 6): kit pacer, uncapped/VRR present, `--present tick/interp`; TC wrapper, `interpolate` config, idempotence gate | `--interp-verify` clean over the front end and mission 1; 144 fps+ at 2560x1600; `tick` goldens unchanged |
| D8 | Look review (section 9.5); wide-mode experiment | the user decides |

D5 and D6 keep `tick` presenting, which stays the reference for goldens and Flycast comparisons. New kit code adds
no fixed-rate assumption: rates come from `vsync_wait`, the guest vblank or the display.

D7 progress: increment 1 is done (2026-10-17): the `wrap` hook, extra frames inside the vblank wait with the full
restore, `--interp-verify`, and the jump thunks. Increment 2 is in progress: the waitable swap chain, real-time
pacing, `--fps N`, cheaper in-between frames and the menu items are done. Increment 3 blends bodies, projectiles,
objects, their joints and the camera (TC `src/frame_blend.c`). PHASE_D_FRAMERATE.md has the details.
The 30 vs 144 Hz comparison is ready to run (`tools/rate_compare.py`, RESUME.md): mission 1 shown at the tick,
then interpolated, from the same scene. It waits for the user to watch it on the panel.

D5 progress (2026-10-17): the regression run exists (kit `tools/regress.py`, `build.py --regress`) with five
scripts in `tests/` (boot, newgame, frontend, mission1, novmu), log baselines and candidate goldens. The goldens wait
for PS2's r14 re-lift and the user's approval (RESUME.md). Frame-buffer read-back works (the pause snapshot).

D8 preparation (2026-10-17): the kit has two look prototypes, both off by default (tick frames 900/1500/2100 stay
byte-identical):
- `--ssaa 2|4` draws at 2 or 4 times the frame per axis and box-filters it down (the draw target's mips). The
  autosort fragment pool grows with it; at the fixed size it dropped most of the title logo's layers.
- `--aniso N` makes bilinear and trilinear textures anisotropic; point-sampled ones stay point.

Captures: `--headless --size 2560x1600 --fixed-clock 1 --present tick`, frames 1500 (title) and 2100 (attract,
kitchen), with 1:1 crop sheets of faithful, ssaa2, ssaa4 and aniso16 in `build/look` (not tracked). What they show:
- At 2133x1600 the faithful frame's stair-steps are already small. ssaa2 smooths polygon edges and thin wires (mean
  difference 1.8 on frame 2100); ssaa4 adds little more (1.85) for 4 times the cost (an 8532x6400 target and a
  2.7 GB fragment pool). If anti-aliasing is wanted, ssaa2 is enough.
- aniso16 sharpens oblique floor textures a little (1.1) and leaves 2D screens untouched.
- MSAA was not prototyped: autosort and the modifier-volume stencil would need per-sample variants, and SSAA shows
  the same result for the review.
- Shadow maps, per-pixel lighting and volumetric fog were not prototyped. They replace the game's own vertex lighting
  and fog, so the recommendation stays "anti-aliasing only" (ssaa2, perhaps with aniso).
- The wide-mode experiment has not started: the kit's 640x480 screen transform (`pvr.hlsl`, the scissor) has to take
  `cfg.width` first.

## 9. Decisions for the user

1. **Placement:** the generic graphics, Kamui 2 and Maple layers go into the kit now, and TC keeps only its hardware
   functions and config (section 2). Recommended.
2. **Backend for window and input:** XInput plus Win32 (no dependency, as briefed), or SDL3 (decided in PORT_PLAN;
   it also covers other pads and serves audio in phase E). Recommended: SDL3, to keep one decision, if a vcpkg x86
   dependency in the kit is acceptable; otherwise XInput plus Win32 now, behind `host_input`.
3. **Widescreen:** pillarbox first, then the automated 768x480 wide-mode experiment to decide hor+ (section 5).
4. **Frame rate (decided 2026-10-17):**
   - the simulation stays at the original 30/60 tick;
   - rendering is interpolated at 144 fps or more at 2560x1600, uncapped or VRR;
   - `--present tick` stays the faithful reference (section 6, step D7).
5. **Look review (D8):** side-by-side captures of the same scripted frames, faithful versus prototypes:
   - MSAA or supersampling;
   - anisotropic filtering;
   - real-time shadow maps replacing or adding to the modifier-volume shadows;
   - per-pixel lighting from the game's light directions;
   - volumetric or height fog.

   Toy Commander is stylised and already lit through its own vertex colours, so the expected answer may be
   "anti-aliasing only". Nothing ships without the user's OK.
6. **The pipeline batch in D0:** about 17 functions (plus whatever the class audit finds), through Haiku within the
   usual caps.

## 10. Risks

- **The emitters are FPU-heavy** (screen-space clipping, `fsrra`, colour unpacking). They may need hints or
  designers, like the long tail in TC.
- **Rendering order.** The modifier-volume stencil and per-pixel translucency are where ports usually look wrong. The
  emulator captures are the referee.
- **Stale words.** The game leaves stale words in 32-byte slots (`Pvr_EmitListClip`, `PvrVertex_WriteColor`). The
  parser must read only the words each parameter type defines.
- **The VMU-less front end may reach `Lib_MsgBoxRun` (8c077c30),** the one function the final audit could not
  verify (a modal loop). If the scripts reach it, it is the first must-work item; its open question in PROGRESS.md
  then becomes blocking.
- **The 0xe0000000 mirror** depends on that address range being free in the 32-bit large-address-aware process.
  The fallback is the current XOR choice plus a kit-level fix for the read-back form.
- **Movies are skipped** (`Movie_DrawFrame` draws a 640x480 quad from a decoded frame). With the Sofdec stubs
  returning "done", the front end must not wait on one. The scripts will show it.

## 11. The host side, mirrored from Lodoss (relayed direction, 2026-10-17)

Lodoss (MIT, the user's own) is the parity bar for the desktop experience. Its host layout is mirrored here. Its code
is adapted where it fits, with the notice kept. Survey: a read-only pass over `Lodoss/port` on 2026-10-17.

**What Lodoss does.**
- **Language and build.** C++20, one CMake tree, vcpkg (sdl3, zlib, sdl3-image, ffmpeg), x64, /W4 /permissive- (no
  /WX), 400-line files.
- **Entry.** `main.cpp` installs the crash reporter and calls `run_application`. `desktop_options` parses the command
  line and `desktop_application` sequences the start-up.
- **Window.** `desktop_host` owns SDL and one resizable window that every screen reuses. `desktop_fullscreen` adds
  Alt+Enter and a menu item. `desktop_window_fit` sizes the window to 4:3 or 16:9.
- **Options.** A native Win32 menu bar on the SDL window (`desktop_stage_menu`, `SetMenu` plus a subclassed
  WndProc), with in-memory dialog templates: frame-rate cap, visual (FOV, FXAA/SMAA), audio categories.
  - The menu covers widescreen, VSync, the frame-rate cap and counter, pause when unfocused, shadows, smooth textures,
    button icons and full screen.
  - Settings persist as `data/settings.txt`, in `key=value` lines. The display toggles are not saved.
- **Frame pacing.** `desktop_frame_rate`: `FramePacer` sleeps on a high-resolution waitable timer, then spins for
  the last 0.5 ms. The cap ranges from 30 to 144 (snaps at 30/60/120/144).
  - The world loop runs a fixed 30 Hz tick from an accumulator clamped to 0.25 s, then draws with
    alpha = accumulator / tick.
  - Present is `Present(1, 0)` with VSync on, else `Present(0, ALLOW_TEARING)`, on a 2-buffer flip chain with
    maximum frame latency 1.
- **Data.** Saves, logs and settings sit beside the executable under `data/` (portable, not AppData).
  - `crash_report` writes a minidump plus a context line to `data/logs/` and shows a message box.
- **Launchers.**
  - Development: `Start Game.bat` does an incremental build, then runs the game on the extracted assets.
  - Release: a Win32 launcher exe picks the disc, checks the runtime files and starts `runtime/<game>.exe` with its
    output sent to a log, and turns a failure into an error dialog.

**What the kit takes, and where.** Everything here is game-free, so it goes in the kit (section 2's rule). Game
choices come from game.json.

| Lodoss piece | Kit (DecompPipeline `port/`) | Notes |
|---|---|---|
| C++20 host, one CMake tree, vcpkg | new `host/` folder, C++20, `/W4 /WX /permissive- /utf-8` | the kit keeps /WX; vcpkg stays **x86-windows** (guest pointers are host pointers) |
| `main.cpp` + `desktop_options` + `desktop_application` | `host/host_main.cpp`, `host_options.cpp`, `host_app.cpp` | the current `--flags` keep their names; scripted runs are unchanged |
| `desktop_host`, fullscreen, window fit | `host/host_window.cpp` | Alt+Enter, borderless full screen at the desktop mode, 4:3 fit |
| Win32 menu bar + dialogs | `host/host_menu.cpp`, `host_dialogs.cpp` | off with `--headless` or `--fixed-clock`; see the items below |
| `data/settings.txt` | `host/host_settings.cpp`, `<exe>/data/settings.txt` | unlike Lodoss, the display settings persist too; the command line overrides the file |
| `FramePacer`, VSync/tearing present | `host/host_pacer.cpp` + `gfx_present` | section 6 / D7; the cap's range has no 144 ceiling |
| `crash_report` | `host/host_crash.cpp` | beside the kit's watchdog, which stays the hang bound |
| `data/saves`, `data/logs` | `--save-dir` and the log default under `<exe>/data/` | VMU files keep their own format (sdk/vmu_flash.c) |
| `Start Game.bat` | TC `port/Start Game.bat` (build + run on the user's .gdi) | the release launcher waits for phase E |

**Menu items.**
- **Display:** full screen, window size (1x to 4x of 640x480, or fit), aspect (pillarbox now; wide after the section
  5 experiment), and a frame-rate counter.
- **Frame rate:** `--present tick` or `interp` (D7), VSync, and a cap.
- **Audio:** master volume, CD-audio and effect levels, and mute when unfocused.
- **Input:** pause when unfocused, plus rumble on or off.
- **Visual:** the D8 look options, each off by default and added only after the user's review.

**What is not mirrored.**
- **x64.** The kit is 32-bit until guest pointers stop being host pointers.
- **FFmpeg, ENet, the SDL renderer for menus.** Every picture goes through the PVR renderer.
- **Lodoss's game-side frame loop.** Here the tick is the game's own `Game_RunFrame`, with D7's wrapper.
- **Missing /WX and 100-column clang-format.** The kit keeps /WX and its own style.

**What stays C.** The PVR renderer (`pvr/`), the SDK modules (`sdk/`) and the guest runtime stay C at /W4 /WX, as
section 3 says. They are hardware and SDK code that the generated stubs and the verified C call. The C++ host
reaches them through the existing C headers (`gfx.h`, `port.h`, `platform.h`), and they reach the host only through
those same headers. The `runtime/gfx/*.c` files move into `host/` one by one, each rewritten in C++ and re-verified
on the playable path.

**Order.** This comes before D7, because the pacer and the present-mode switch live in it. Steps 1 to 4 were done on
2026-10-17 (RESUME.md has the commits and checks).
1. CMake and C++20 `host/` with the options, settings and the crash reporter, behind the current flags.
2. The window: full screen and window fit.
3. The menu bar and its dialogs.
4. `Start Game.bat`.
5. Then D7's pacer and `--present interp` go into `host/` directly.
