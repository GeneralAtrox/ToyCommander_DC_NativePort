# Toy Commander native port: the frame-rate design (PHASE_D.md section 6, step D7)

The decision and the two present modes are in PHASE_D.md section 6. This file is how they are built.

**The tick loop, as built (increment 1, 2026-10-17).** The extra frames are drawn inside the tick's own vblank
wait, so the tick loop itself is unchanged.
1. **The hook.** game.json `"wrap": {"8c01937c": "FrameInterp_DrawViewports"}`. The kit's gen compiles every
   readable file that names `Game_DrawViewports` (except its own) with `Game_DrawViewports=FrameInterp_DrawViewports`,
   and points the dispatch row there. The verified text is compiled unchanged. The wrapper (TC
   `port/src/frame_interp.c`) registers the draw callback with `port_set_extra_draw`, then calls the readable
   function and notes that a world frame was drawn. Group-9 frames get no extra frames yet.
2. **The tick's frame.** `kmRender` (kit `sdk/kamui2_scene.c`) renders the tick as before. If
   `port_extra_begin(vblanks)` says extra frames follow, the frame is counted and dumped at once (`gfx_frame_done`),
   so `--dump-frames` numbers ticks in both modes. It is not shown yet.
3. **The wait.** `port_wait_vblank_extra` (kit `runtime/host.c`) calls `port_extra_idle` while it waits:
   - with `--fixed-clock`: `--interp-frames N` per vblank (default 1), α evenly through the tick;
   - in real time: one more whenever the recent cost fits before the deadline.
4. **One extra frame** (kit `runtime/frame_extra.c`):
   - guest RAM (16 MB, copied once per vblank) and the registered host state are saved;
   - the game's drawing half runs: `g_frameBeginFn`, `Game_DrawViewports`, `Screen_UpdateFade`, the shared world
     flag, `g_frameEndFn`;
   - its nested `kmRender` only shows the frame (`gfx_show`): no wait, no count, no dump;
   - then guest RAM, the registered state and the undo log go back.
5. If no extra frame was shown (no time, or none ready), the tick's frame is shown after the wait, as in `tick` mode.

**The registered host state** (`port_extra_state`): the SH-4 register file and modes (`sh4_rt.c`), the kit's `rand`
(`port_libm.c`: the MSVC generator, with its state in the kit), the virtual clock (`host.c`), Kamui's banks, render
id and list pointers (`kamui2_scene.c`), and the texture allocator (`kamui2_tex.c`).

**The undo log** (`port_extra_undo`): writes outside guest RAM that an extra frame makes are saved first and put back
in reverse, with a callback. Texture memory from `kmLoadTexture` is re-decoded after it goes back, and the PVR state
(fog table, colours, background, clip, stride, cheap shadow) has its fog table uploaded again.

Interpolation costs one tick of latency (33 ms in play), as it does in every interpolating renderer. A tick slower
than real time slows the game; at most 2 ticks run back to back, so there is no catch-up spiral.

**What made it affordable.**
- **Jump thunks** (kit `runtime/dispatch.c`, `--thunks on|off`). Calls through guest pointers used to fault and go
  through the exception handler (about 4.1 M per 45 s run, 70% of the time). The boot image's P1 code pages are now
  executable. Each function start gets a `jmp` to its host function, and functions shorter than 5 bytes get a short
  jump to a trampoline in a neighbour's dead SH-4 bytes: 4056 jumps, 118 short jumps, 0 left to the handler. The
  game runs about 5.6 times faster.
- **Cost per extra frame** (front end and kitchen, fixed clock): copy about 1.5 ms, draw 1.3 to 6.5 ms, copy back
  about 1.5 ms. The RAM copies could become write tracking later.

**What is blended.** Planned as game.json `interpolate` (addresses, strides, offsets); built as TC game source
instead (increment 3, below), since TC's bodies sit behind entity pointers and its camera is placed during the draw.
The kit stays game-free either way.
- **Blended:**
  - each entity's `Transform` by slot: the position lerped, the rotation as a quaternion nlerp, re-orthonormalised;
  - each viewport's camera.
- **Snapped:**
  - a slot whose entity changed;
  - a jump past a set distance, or a camera cut;
  - paused and menu frames, where the last frame is presented again.
- **Stepping at the tick rate, at first:** particles, UV scrolls, fades and the HUD.
- **Settled by audit, not guessed:** which globals the drawing half reads (D7).

**The idempotence gate, as built.** Guest RAM is restored whole, so the gate is the host side and the result.
- `--interp-verify 1` logs the pages each extra frame wrote (46 to 135 per frame) and stops the run if guest RAM
  differs after the copy back.
- **The proof is the tick timeline and the dumps.** `--present interp --fixed-clock 1` gives the same frames as
  `--present tick` at 900, 1500, 2100, 3000, 4500 and 6000 (standard run), and at 4000 and 6000 on the playable
  path. Tick frames are dumped 2 vblanks earlier in interp mode (before the wait).
- **Determinism found on the way, both now fixed.** Translucent fragments at equal depth now sort by
  `SV_PrimitiveID` after the batch, so the GPU's append order no longer matters (`pvr_oit.hlsl`). And 8c0728c8 read
  host stack garbage as vertex UVs (RESUME.md, decomp defects). Four concurrent tick runs now give identical frames
  and guest RAM.

**Presenting (kit).**
- **With VRR:** `Present(0, ALLOW_TEARING)` under a limiter just below the panel's maximum refresh, read from DXGI.
- **Without VRR:** `Present(1, 0)`.
- **Caps:** `--fps N` caps the rate, and `--fps 0` is uncapped.
- **No baked-in rates:** there is no 30, 60 or 144 constant in the present path. The rates come from `vsync_wait`,
  the guest vblank and the display mode.

**Increment 2, as built (the present side).**
- **A waitable swap chain** (`FRAME_LATENCY_WAITABLE_OBJECT`, at most 2 frames queued). A present never blocks the
  game: `gfx_can_show()` asks the latency object, and a frame the display would not take is dropped and counted
  (`gfx: N frame(s) dropped`). A hidden window gets test presents only. Before this, VSync-on runs with a covered
  window made 7 vblanks a second; now they make 59.
- **Real-time pacing** (`frame_extra.c`): an in-between frame is drawn only when it fits before the next host
  vblank (the cost is a running average, without the first, cold frame and without `--interp-verify`'s checks), when
  `--fps N` allows it, and when the display would take it. At exit the log gives the count and why frames were
  skipped.
- **Measured** (title and attract, 640x480 window, 300 Hz panel, VSync off, 30 s): an in-between frame first cost
  about 10 ms (copy 1.8, draw 4.6, copy back 2.0). A sampling profile then found three costs, all fixed:
  - **Boot-ROM reads, about 24000 access violations a second** (half the cost): the title's UV source is NULL
    (RESUME.md). TC's `src/rom_uv.c` wraps fn_8c075224 (game.json `wrap`) and reads the same zeros from a host
    block.
  - **One core per 16 MB copy:** copies are split across 4 threads (`--interp-copy-threads N`), 3.4 ms to about 1.2.
  - **memcpy type-puns at /O1** (no /Oi, so each was a CRT call per vertex word): `ta_parse.c` `wf` and `sh4_rt.c`
    `f2u`/`u2f` use unions.
  - **Now:** about 5.1 ms each (copy 0.4, draw 3.9 of which Present is 0.7, copy back 0.8), and 3298 in-between
    frames in 30 s against 1485 before. Fixed-clock runs are 4 times faster too (169540 vblanks in 100 s for tick).
  - Write tracking (page protection) was estimated and set aside: 46 to 135 written pages at about 10 us each,
    plus about 1.2 ms to protect and unprotect 7 views, saves less than the threaded copy did.
- **The menu** (DecompPipeline 4321709): Display has "In-between frames" (`--present interp|tick`) and "Frame-rate
  cap" (none, 60, 120, 144, 240: `--fps N`), saved to the settings file like the other items.
- **2560x1600, headless** (the frame rendered, not presented): about 2.3 ms per in-between frame, the same as at
  640x480, so the GPU side scales; about 188 shown frames a second in all. A window costs more (about 5 ms each):
  Present takes 0.7 ms, and with VSync on, the panel took few frames from a window behind others. Full screen on
  the real display is still to measure, with the user (it takes the screen over).
- **Tried and dropped:** letting in-between frames run past the vertical blanks before the flip's (no gain in a
  window: the present path, not the deadline, is the limit).

**Increment 3, as built: blending** (TC `src/frame_blend.c` and `frame_blend_math.c`; kit `--dump-extra N`,
DecompPipeline 253105c).
- **What the draw reads, kept per tick.** `FrameInterp_DrawViewports` snapshots S(n) before the tick's world draw:
  every mesh node that moves, with its `xform` and its posed joints (node+0x48, `count_18` of them; joint 0 carries
  the rotation the mesh is drawn with, `MeshNode_ProjectFull`). The nodes are the bodies of entities with a
  RigidBody (`g_levelWorld.entities`, kind 7 and up; 237 in Training, at most 52 joints; kinds 5 and 6 below), the projectiles
  (`mem.pool_a`, not pending) and the world objects (`mem.objects`). Each is matched to the tick before by owner,
  node and (for a projectile) its spawn `seq`. The last two ticks are kept (host memory, about 1 MB).
- **The camera.** game.json `wrap` 8c03ec88 sends the world draw's `Viewport_UpdateCamera` to
  `FrameBlend_UpdateCamera`. The tick's draw keeps the camera it placed; an in-between frame lets the game place it
  (so its side effects are the same), then replaces it with the two ticks' cameras blended and calls
  `Camera_SetTransform` again. Placing it twice moves the camera smoothing on a step, so the blend starts from the
  tick's camera, not the one just placed.
- **Blend.** An in-between frame at alpha writes S(n-1) blended to S(n) into guest RAM, then draws (the kit puts
  guest RAM back): positions lerped, rotations as a quaternion nlerp at the matrix's own scale. Shadows re-pose
  from the body transform, so they follow. In real time, alpha runs over the tick, and the tick's own frame is not
  shown when in-between frames were, so the picture moves on continuously (one tick of latency).
- **Snapped (left at S(n)).** A node with no S(n-1), or another scene; a body or object that moved more than 128
  units in a tick (bodies move up to about 35; a projectile, matched by `seq`, blends at any speed); a joint that turned more than 90 degrees in a tick (a spinning
  part would blend the wrong way round); a camera whose followed entity, mode, index or mount changed.
- **Verified.**
  - `--fixed-clock 1`: tick frames are identical in interp and tick mode (the standard run at 900, 1500, 2100 and
    4500 against the reference; the flight path every 150 frames, 42 of 42). `--interp-verify 1` is clean through
    the flight.
  - `--dump-extra 2` shows the blend: between frames N-1 and N, the two in-between frames' mean difference from N-1
    rises (0.73, 1.23 of 1.61; 0.19, 0.37 of 0.72; 0.41, 0.66 of 0.84), and the plane, its propeller and the
    background move on together.
  - Real time, headless, the recording's flight path: 31314 in-between frames in 150 s, about 1.4 ms each.
- **Effects and tracers (added 2026-10-17).**
  - Effects are evaluated from the game clock in the draw (`Effects_Draw(g_gameTime)`: each node's start, end and
    elapsed time). The snapshot keeps `g_gameTime`, and an in-between frame draws at the clock blended between the two
    ticks. A particle moves on between ticks; one spawned in the tick appears as the blend reaches its start time.
    A step over 250 ms (a pause, a load, a demo cut) is not blended.
  - Emitters that follow a body point read the body's transform in the draw, so they follow the blended body.
  - A tracer lives one tick and is drawn from its muzzle (`start`) along its rotation to `end`. In an in-between
    frame it is moved by its owner body's blend offset, so it stays on the gun instead of running a tick ahead.
  - Verified with `--fixed-clock 1`: tick frames are still identical in interp and tick mode (900, 1500, 2100,
    4500). `--interp-verify 1` is clean through 6671 frames of the attract run. In the `--dump-extra 2` frames of
    the attract flight (4498 to 4500), the plane and its tracer stay together. The recorded playable path reaches
    the kitchen in interp mode.
- **Mesh-list entities and pickups (added 2026-10-17).** Kind 5 (the mesh list; `Entity_FrameKind5` animates it and
  moves it along its track) and kind 6 (pickups) have a MeshNode body drawn the same way as the RigidBody kinds (`Entity_DrawBody`
  projects it from its `xform` and joints in the draw, prelit or not), so the snapshot takes every entity from kind 5
  up. A kind-5 entity whose frame function is `Entity_FrameKind5Static` (no animation, no track) never moves and is
  left out. In the attract run, a snapshot holds at most 83 nodes and 196 joints (kind-5 bodies have 1 to 7 joints);
  running out of room (1024 nodes, 8192 joints) is logged once. Verified with `--fixed-clock 1`: tick frames are
  identical in interp and tick mode (900, 1500, 2100, 4500); `--interp-verify 1` is clean through 20000 in-between
  frames (vblank 22243).
- **Menus and pause frames (added 2026-10-17).** The front end runs with the scene paused (`g_gameFlags` 0x32 or
  0x12), at 60 ticks a second, and draws no world: `Game_RunFrame` begins the frame (on the pause snapshot when there
  is one), runs the shared world (`World_UseShared`: the front-end hook draws `Menu_DrawFrontEnd`) and ends it. Until
  now such frames got no in-between frames. game.json `wrap` 8c027dba sends that call to `FrameInterp_UseShared`:
  a frame with `g_frameDrawsWorld` 0 registers the in-between draw too, which begins the frame the same way and runs
  the shared world again.
  - The menu draw consumes state as it draws: `Menu_DrawFrontEnd` clears each screen's `g_menuFlags` bit, and the
    one-shot requests (text scroll, captions, the marker) are cleared too. The front end's data block
    (`g_progressMask` up to `g_vmuIconBmp`, 0x768 bytes) and the material override are kept from before the tick's
    draw and put back, so an in-between frame draws the tick's screens again.
  - The menus animate from the game clock, and advance their animations in the draw (`Anim_Advance(node,
    g_gameTime)`), so their clock may not go back. An in-between frame of a menu draws at the clock *ahead* of the
    tick by alpha of its step (`FrameBlend_AheadTime`), exact while the menu does not change. A step over 250 ms is
    not used.
  - Draw-time decays (`g_mainMenuAngle`, the text scroll) step with the tick.
  - Verified with `--fixed-clock 1` on the playable path: tick frames 1650, 2250, 2850, 3750, 4000 and 6000 are
    identical in interp and tick mode; `--interp-verify 1` is clean through 26000 in-between frames (the menus, then
    the kitchen). The in-between frames show the tick's screen with its animations moved on (mean difference from
    the tick 0.01 to 1.1). One mismatch is left: in one in-between frame of the level select (after 3750), the Hall
    of Fame marker is missing. `Menu_DrawFrontEnd` takes r14 (the TA write address) as runtime state, which is PS2's
    r14 re-lift; recheck it after that lands.
- **By eye: a pickup (2026-10-17).** A jerrycan pickup (kind 6, turning) in the attract run, ticks 11148 to 11151,
  in interp mode with `--dump-extra 2`, read in display order (tick N-1, then N's two in-between frames): its
  centroid moves on evenly, 1.5 to 2.1 pixels a shown frame, with no step back. Around tick 12107 the camera rolls
  more than 90 degrees a tick; there the camera snaps as designed, and the in-between frames hold tick N's view.
- **Group 9 is local multiplayer, and is not reachable yet.** `g_sceneIsGroup9` is set for scene table entries 65 to
  72, which are `MultiPlayerArea01.SCC` to `MultiPlayerArea08.SCC` (the table is filled from the disc). There each
  view is its own render: `Game_DrawViewports` ends each view but the last with `Frame_Finish(0)` and begins the
  next, and the frame ends with `Frame_Finish(1)`. The kit reports one controller (port A), so no run reaches these
  scenes, and in-between frames for them are left until local multiplayer works. What they need then:
  - the kit's `kmRender` ignores its argument, so each view's render waits for a flip: a two-view frame would take
    twice the vertical blanks. A render that does not present (`Frame_Finish(0)`) should neither wait nor show;
  - an in-between frame of a group-9 frame draws every view, with the renders between them kept off screen, and is
    shown once at the end;
  - `extra_ready` (frame_interp.c) then stops refusing group-9 frames.

**Next.** The full-screen measurement at 2560x1600 with the user.

**Cost, to measure in D7.** The drawing half (the game's TA emission, the parse, and per-pixel translucency at
2560x1600) runs about 5 times as often, with 6.9 ms per frame at 144 Hz.
