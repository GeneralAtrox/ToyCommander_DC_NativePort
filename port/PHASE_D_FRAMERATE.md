# Toy Commander native port: the frame-rate design (PHASE_D.md section 6, step D7)

The decision and the two present modes are in PHASE_D.md section 6. This file is how they are built.

**The tick loop.** A game-range wrapper (TC `port/src/frame_interp.c`) works with a generic kit pacer
(`runtime/gfx/gfx_pace.c`).
1. `Game_Main` hands `Game_RunFrame` (8c0271f0) to `g_mainLoopFn`, so the port's dispatch entry for that address
   can point to the wrapper. The wrapper calls the readable function unchanged.
2. The tick runs and ends in `kmRender` as now. In `interp` mode the kit parses that frame but doesn't present it,
   and the wrapper snapshots the tick's state S(n).
3. Until the next tick's deadline, the wrapper draws extra frames. Each one:
   - takes α = (now − t(n)) / tick and blends S(n−1)→S(n) into guest RAM;
   - calls the game's drawing half as `Game_RunFrame` does: `g_frameBeginFn`, `Game_DrawViewports`,
     `g_frameEndFn`, with the same group-9 branch.

   The kit marks those `kmRender` calls as extra: no virtual time, no vblank, no frame dump.
4. The wrapper then restores the extra draws' write set, so the next tick sees exactly what the last tick left.

Interpolation costs one tick of latency (33 ms in play), as it does in every interpolating renderer. A tick slower
than real time slows the game; at most 2 ticks run back to back, so there is no catch-up spiral.

**What is blended.** It is configured in game.json `interpolate` (addresses, strides, offsets), so the kit stays
game-free.
- **Blended:**
  - each entity's `Transform` by slot: the position lerped, the rotation as a quaternion nlerp, re-orthonormalised;
  - each viewport's camera.
- **Snapped:**
  - a slot whose entity changed;
  - a jump past a set distance, or a camera cut;
  - paused and menu frames, where the last frame is presented again.
- **Stepping at the tick rate, at first:** poses, particles, UV scrolls, fades and the HUD.
- **Settled by audit, not guessed:** which globals the drawing half reads (D7).

**The idempotence gate.** Extra draws are safe only if the drawing half writes nothing that the next tick reads,
such as `g_frameCount`, `Screen_UpdateFade` or the RNG.
- `--interp-verify` (checked, fixed clock) draws every extra frame, restores, then compares all 16 MB of guest RAM
  with the post-tick snapshot.
- Each differing range outside the TA buffers and Kamui's own state is reported. The restore list comes from this
  gate.

**Presenting (kit).**
- **With VRR:** `Present(0, ALLOW_TEARING)` under a limiter just below the panel's maximum refresh, read from DXGI.
- **Without VRR:** `Present(1, 0)`.
- **Caps:** `--fps N` caps the rate, and `--fps 0` is uncapped.
- **No baked-in rates:** there is no 30, 60 or 144 constant in the present path. The rates come from `vsync_wait`,
  the guest vblank and the display mode.

**The kit's fixed-rate coupling today (changes in D7).**
- `kmRender` sleeps `vsync_wait`+1 vblanks on a 60 Hz host grid (`kamui2_scene.c`, `port_wait_vblank`) and
  presents once per game frame.
- `gfx_present` uses sync interval 1.
- Frame dumps will count ticks, so goldens are the same in both modes.

**Cost, to measure in D7.** The drawing half (the game's TA emission, the parse, and per-pixel translucency at
2560x1600) runs about 5 times as often, with 6.9 ms per frame at 144 Hz.
