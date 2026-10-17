# Progress log

Goal (set 2026-10-16, port/GOAL.md): publish Toy Commander's verified, readable C (re-stamp, final audit, commit and
push), then the native port's phase C: boot to the main loop. It replaces the 2026-10-11 goal (TC, then Spawn, to
readable C, stopping before the port). Newest entries first. Older entries: PROGRESS_ARCHIVE.md (one file per day under progress/). Counts are from `state/ledger.json`.

## Open questions

- `fmac` rounding: the emulator rounds twice; real SH-4 may round once (fused). 8c01ac9a differs by 1 ulp.
  Needs a hardware reference (or Flycast's interpreter, which models it) before the checker changes.
- `frchg` bank swaps that leave entry fr0..fr15 in XMTRX (8c0613b8, 8c061ae0, 8c061b14) need bank-aware
  dataflow to be classed unsupported; today they just fail.
- Unaligned pointers in vectors: 8c0633cc's batch 28 harness gets one vector with r4 = 0x8ca99097 and a NaN, so an
  unaligned f32 store defeats the NaN-tolerant compare (1/96). It stays on its old, passing harness until the
  oracle faults unaligned accesses.
- 8c077c30 (engine, the last blocked function): a modal loop clears bit 0x400 and waits for a callee to set it.
  Mocked callees write no memory, so no vector ends the loop. Needs callee side effects in the mocks, or a decision
  to document it by intent.
- Raw C at call sites no vector reaches: the reach pass (2026-10-16 entry) left 903 of 8798 TC sites unreached,
  each with a stated reason (727 tried and not reached, 184 of them when the 800-run budget ran out; 95 reached
  only by invalid runs; 60 with no path from the entry). A hint (oracle/hints/ADDR.txt) or a larger budget would
  reach more.
- gend (Spawn): sampled matched functions 8c565534, 8c565868, 8c5661fc and 8c56643c fail regress on `args.rlo[0]`
  at calls, on clean HEAD too (likely matched before r0..r3 arguments were compared). Re-match before Spawn.

- Spawn function discovery: small code holes remain between found functions (e.g. 0x8c05a2e0, 0x8c021536).
  Before Spawn counts as done, a completeness check must account for every byte of the game range (function, data,
  padding).
- Spawn's game range ends at 0x8c05f440 (SHC divide helpers start the libraries). Spawn functions at 0x8c05f440+
  that byte-match TC "game" functions (207) are trivial stubs (one TC stub matches many); none is game code.

## Batch-2 candidates (collecting; fix only once Haiku has attempted everything)

- Deployed in batch 2b (06:10): stack arguments at calls, hardware-exclusion false positives, tail branches into
  another function.
- fr12..fr14 as a vector accumulator: done in batch 2c (2026-10-11); 66 TC harnesses use it, all readable.
- **Control registers and mocked I/O (step 3; Spawn main has 72 excluded game functions).**
  - 21 Spawn functions only use the SHC interrupt-mask intrinsics (`stc SR,rN` ... `ldc rN,SR` around a critical
    section). 12 more read SSR. Plan: model SR/SSR/GBR as runtime state (fixed entry value, compared at exit).
  - About 30 functions (TC 5, Spawn main 22+) really access hardware registers. Plan: reads return scripted
    values from the vector, and writes are logged and compared in order.
  - VBR/R2_BANK/trapa/ocb* functions (about 8) stay excluded with their reason.
- **Switch tables outside the body (batch 2d, staging).** Ghidra leaves some table targets outside the function
  body (8c0144da), so the asm packet and coverage miss those cases. A rough body-vs-span check flags TC 10,
  Spawn 83, ovl 191 jump-table functions (it overcounts: table data sits in the span). Staging: a precise detector,
  table targets added to the body in Ghidra, and a guard so a run that executes code outside the body cannot pass.
- Non-standard calling conventions: SHC runtime helpers such as `strcpy` at 8c067e88 take r0/r1. A prototype
  cannot express that. Needs a pipeline decision (probably a register-annotated prototype).

- frchg: 8c061a48 joins 8c0613b8, 8c061ae0, 8c061b14.
- Entry stack pointer: 8c049bfc's Haiku run could not know r15 = 0x8cffe000 at entry (others guessed it from
  asm). TASK.md/context.md should state it. Brief change, not a checker change.
- Ghidra timeouts (900 s) in preparation: 8c01ad3a, 8c038b7e (second time).

## 2026-10-17 02:00: port phase D3 in progress: the 3D world draws; stopped for the account switch

- **The renderer** (DecompPipeline 3ad262f, WIP; the autosort part is unbuilt) draws the intro, title, HUD and the
  3D attract demo.
- **The 3D world was missing for two reasons:**
  - **A register-argument gap the verifier cannot see.** `Xmtrx_Scale` dropped `scale`, which the SH-4 carries in
    fr4 to `Xmtrx_LoadScale`. Fixed in the tooling (DecompPipeline 40930a3, an `arg_passthrough` carry note), and
    8c061af8 was redone through `refine.py --redo`.
  - **Boot ROM reads.** A NULL UV pointer makes the game read the ROM at 0x0. The kit's `runtime/rom_read.c`
    (bda077a) returns zeros there.
- Where to resume: `port/RESUME.md`.

## 2026-10-17 01:00: port phase D steps D0-D2: emitters readable, SDL3/D3D11 window, Kamui 2 in the kit

The user approved PHASE_D.md section 9 (SDL3 for window and input; the 30 vs 144 Hz comparison right after
mission 1). Kit commits are DecompPipeline ab73c46 (D1) and d093c00 (D2); nothing is pushed.
- **D0:** the 25 functions reached only through data tables (mesh emitters, helpers, 8c0757c8) were added to
  `extra_functions` and assigned to systems. 24 matched and became readable (8c072148 on an Opus retry after a
  1/96 Haiku miss). 8c075850 `Lib_VtxRepeatPrevTex` is excluded (`sys_ops`: cache and store-queue instructions),
  so it is a TC hardware function (`port/src/hw.c`, HARDWARE_FUNCTIONS.md row). The mesh emitter stubs are gone.
- **D1 (kit):** SDL3 window (borderless full screen at the desktop mode, 2560x1600 here), Direct3D 11 on the
  high-performance adapter, flip-model swap chain with tearing allowed, the 4:3 frame pillarboxed, PNG dumps;
  `--headless`, `--fixed-clock`, and the store-queue window at 0xe0000000 in guest memory.
- **D2 (kit):** `sdk/kamui2_scene.c`, `kamui2_tex.c`, `kamui2_misc.c` and `pvr/` replace TC's `km_scene.c` and
  `km_status.c` (deleted); `display_hw.c` calls the kit's `kmSetSystemConfiguration`. The renderer is still a
  placeholder clear (D3).
- **Km_GetVersionInfo found a readable-C hazard:** the library writes 12 bytes into the caller's block, but
  8c0734a0's readable C passed a single u32 (the prototype said `void *`). The kit's first version also returned 1,
  which the game reads as failure, so no display device was listed and the mode setter stayed NULL. Fix through
  names: `KmVersionInfo` in `include/sys/sdk.h`, the prototype in `names/SDK.json`, 8c0734a0 redone (Haiku, pass).
  The class (a callee writing more than the readable local holds) is a follow-up audit.
- Run: `build.py --engine --run --seconds 20 -- --fixed-clock 1` reaches the main loop (3870 vblanks), no TODO
  lines, no must-work stop; frames are black until D3. Always build with `--engine` (without it the engine extras
  are stubs again).

## 2026-10-16 23:30: port phase D designed (graphics + input), port/PHASE_D.md; waiting on the user

Read-only design for the front end, then mission 1 playable; nothing built. The call inventory is
port/PHASE_D_INVENTORY.md. Findings that shape it:
- The engine writes PowerVR TA parameters itself into Kamui's vertex buffer, so the renderer parses the TA stream at
  kmRender (generic for every DC game); Kamui 2 is only scene framing, textures (4 MB, 1555/565/4444), fog, clip
  and background. TC's pass is autosort, so translucency needs per-pixel sorting.
- 17 engine functions have no readable C: the 10 mesh emitters in g_meshEmitSets (8c0a7758), 5 helpers, 8c0757c8 and
  Lib_VtxRepeatPrevTex. Reached only through a data table, they were never in extra_functions. They are 72% of
  stub calls and no mesh draws without them. Fix as a class in the pipeline (step D0).
- The game is dt-driven (TMU milliseconds, 8 ms physics substeps), so a "native rate" option can run it at 144 Hz
  without interpolation; the default stays the faithful 30/60 Hz with VRR presenting.
- Hor+ via a wider reported mode (768x480) is promising but ~24 functions hard-code 640/480 or 320/240; pillarbox
  first, then an automated wide-mode screen survey.
- The pad record the game reads has a name pointer at +0x24 and a type pointer at +0x30, not the public sg_pad.h
  layout; the Maple module follows the linked library.
Proposed: graphics, Kamui 2 and Maple go into the kit now; a store-queue RAM mirror at 0xe0000000 replaces the TC
XOR trick. Decisions for the user: PHASE_D.md section 9.

## 2026-10-16 22:45: the port split into a game-free kit in DecompPipeline (port/) and TC's config

The port's generic parts now live in DecompPipeline as the Dreamcast port kit, `DecompPipeline/port` (README there).
`port/` here keeps only Toy Commander's pieces. Nothing is pushed: DecompPipeline's `public` branch is not rebuilt.
- **Kit:** `runtime/` (main, guest RAM, GD-ROM image, dispatcher, stubs, SH-4 helpers, libm, host, heap: no game
  names), `sdk/` (opt-in SDK replacements compiled against the game's game.h: `sy_heap`, `sy_sys`, `gdfs`,
  `am_heap`, `shc_rt`), `tools/` (gen_port, build, sdk_ref, symbolize, game_config) and the CMakeLists.txt. The
  readable C compiles against the target's own `runtime_rd/rd_rt.h`; the copy here is gone.
- **Per game, `port/game.json`:** the workspace, the entry (`Game_Main`, 8c02796a, checked against the registry), the
  image base, the boot file (null: IP.BIN's), the disc, the fsca table, must_work.txt, the kit modules, the game's
  own sources, its hardware functions and the console (country, language, broadcast; were constants in sy_sys.c).
- **TC-only, kept here:** `src/hw.c`, `src/display_hw.c` (game-range code, TC addresses) and the Kamui 2 files
  `src/km_scene.c`, `src/km_status.c` (bound to TC's own vertex lists and Kamui globals; Spawn uses Kamui 1).
  `tools/build.py` is now a launcher that finds the kit (DECOMP_PIPELINE, else a checkout next to the repository or
  one level up) and runs its build with `--game` this folder.
- **Changes in moving:** the vertical blank and its counter moved into the kit (`port_wait_vblank`,
  `port_vblank_count`); `Km_WaitVSync` and `Km_GetFrameCounter` call them. Kit comments lost TC addresses and TC
  function names; gdFs's error codes got kit-local names. The vcvars path comes from `VCVARS32` or
  config.local.json's `vcvars` (no machine path in the kit).
- **Proof:** `bounded.py 1500 python tools/build.py --engine --run --seconds 60`: 0 warnings at /W4 /WX, the same 38
  stubs in the same order as before, watchdog exit, no fault; 2653 vertical blanks on the first (cold) run, 2763 on
  a re-run (2734 before the split). gen_port: 145 stubs as before; "platform layer" 60, not 62, since the 2
  display hardware functions now count only as hardware. DecompPipeline: `tests/test_tooling.py` 290 OK; new
  `tests/test_port_kit.py` (game.json, the generated files, no guest address, game name or runtime game.h in
  `port/`, the runtime at /W4 /WX, skipped without Visual Studio); test_batch26b now scans `port/` for machine
  paths and game material.
- Follow-ups: DecompPipeline's README.md is 402 lines (over 400 before this change); `unittest discover` fails
  `test_locks_systems.Locks.test_update_json` on clean HEAD too (the Locks tests run twice, sharing state).

## 2026-10-16 21:45: TC re-stamped on the reach-pass oracle; final audit INCOMPLETE (only 8c077c30)

- **Re-stamp (user-approved):** `tools/reprepare_stale.py --stamps --max 300 --slots 8`, 8 chunks under
  bounded.py 3600, 17:56..20:13 (8244 s, 2 h 17 min), 8 Ghidra slots throughout. Free RAM never fell below 4 GB
  (31.5 GB machine). Re-stamped:
  - 2333 harnesses (the other 208 were current from the reach re-prepare); 0 prepare errors;
  - 0 matched raw C failing its new harness, so nothing was requeued;
  - the cascade re-prepared one caller with stale callee records (8c0117f4, for 8c01276c).
- **Final audit** (`final_audit.py --recount`, 20:14..21:41, 86.9 min, `state/final_audit-20261016-201430.txt`):
  VERDICT INCOMPLETE, 10 checks pass, 0 fail.
  - oracle 2541/2541 stamped, raw recount 2541/2541; verify 2229/2229;
  - calls 7896/8798 (89.75%), 902 unreached, all explained, 0 untried;
  - library 2541/2541 at /W4 /WX;
  - the only open item is extras: 8c077c30, the documented modal-loop blocker.
- DecompPipeline: `reprepare_stale.py --slots N` (Ghidra slots for one run, like `call_coverage.py reach`).

## 2026-10-16 18:30: call-site coverage: the reach pass, 7 real re-matches, 3 bogus ones undone

Matched raw C was never compared at call sites no vector reached; the port crashed six times on such calls.
DecompPipeline now measures it and closes it (docs/CALL_COVERAGE.md):
- **Measure:** `tools/call_coverage.py report` ranks functions by unreached sites and prints the figure. The final
  audit's `calls` check and doctor show it, and the audit FAILs while a site is "untried".
- **Close:** the oracle's reach pass (TcReach, TcCfg) mutates the inputs feeding the branch toward each unreached
  site, adds 1 dev + 1 hidden vector per newly reached site, and records a reason for each site it cannot reach.
- `tools/call_coverage.py reach @FILE [--slots N]` re-prepares old harnesses and judges the matched C on them.

**TC coverage:** 6944/8798 sites (78.93%) before, 1854 unreached in 294 functions, all untried. After:
7895/8798 (89.74%), 903 unreached in 143 functions, 0 untried. Reasons for the 903:

| Sites | Reason |
|---|---|
| 543 | 144+ mutated runs of the inputs feeding the branch did not reach it |
| 184 | the same, and the run budget (800) ran out |
| 95 | reached only by invalid runs (a path that never returns, e.g. 8c0575f4's overflow screen) |
| 60 | no path from the entry reaches it in the control flow |
| 18 | not tried (16 because the budget ran out) |
| 2 | no reached block branches toward it |
| 1 | the branch reads no input the pass can set |

**Re-matched (FAIL on the new harness, real):** 8c016e8e Projectile_PlayImpactFx, 8c03064c Menu_DrawOverlay,
8c031de0 Menu_HandleInput, 8c0404a6 Hud_DrawSpareViewport, 8c041602 Ghq_InitSysTextures, 8c048a28
Track_FindLabel, 8c0497d4 Unit_RumbleTap. Each was requeued with `--seed` and re-matched; the old C still fails the
fixed harness. Readable redone; 8c041602 needed two string names in S02.json (g_strResBufSysTexRes,
g_strErrLoadSysTexture).

**Bogus FAILs, undone:** the first reach run mutated the function's own constant data (pool words, the braf jump
table of 8c0144da Cheat_Update), so a re-matched Cheat_Update "learned" to jump anywhere. Fixed in TcCfg.isConst,
with a test. After the fix, the old C of 8c0144da, 8c023b0c Menu_BindAnim and 8c08d638 Lib_MovieCommand passes, so
they were requeued with the new `requeue.py --seed NOTE --stale` and matched again on the import attempt, no agent
run. matched/ is byte-identical to HEAD for all three.

**Re-prepare:** all 208 functions with reach-added vectors were re-prepared on the fixed pass in 17 min 20 s:
- 207 at 6 Ghidra slots while refine agents ran, the last at 8 once they had finished;
- free RAM stayed at 8 GB or more (of 31.5), at about 0.5 GB per slot;
- 0 prepare errors, 0 matched C FAIL.

Readable verify on the 208 then found 14 readable files differing from the original on new vectors; all 14 were
redone by refine and pass:
- 8c010cd0 Pickup_Apply, 8c017382 Projectiles_Update, 8c017f18 Tracer_TestCell;
- 8c02e0d6 Menu_DrawLevelInfo, 8c02ed6c Menu_DrawSlotViewer, 8c02fad8 Menu_DrawMatchResult;
- 8c034ae0 Entity_InitKinds, 8c03a63e Unit_UpdateThrustBeams, 8c03a824 Hud_DrawTargeting;
- 8c045ac4 Projectile_Collide, 8c047258 Grid_PointInAnyBody;
- 8c0805a0 Lib_SegmentHitsTaperedCapsule, 8c080938 Lib_TaperedCapsulesContact, 8c090b1c Lib_ImageDecodeBmp.

The final verify passed 208/208, and `refine.py header` reports game.h building at /W4 /WX.

**Port:** `build.py --engine --run --seconds 60`: 0 diagnostics, 2734 vertical blanks of main-loop frames, the
60 s watchdog stop, no crash.

**Gate:** `regress.py --projects all --sample 15` gave 397 items, 8 unexpected. All 8 predate this work and
reproduce at HEAD: gend ×4, sstma07 ×2 and sstma08 on `args.rlo[0]`, plus sstma09 on R3. tc-reach-8c041202's
broken control FAILs (2/98) and its pass C passes (0/98). DecompPipeline tests pass 282/282.

**Open (done 21:45, entry above):** every TC harness's oracle stamp went stale (the oracle scripts changed).

## 2026-10-16: regression fixtures moved out of DecompPipeline into the workspaces

The pipeline's 200 regression fixtures are game-derived C, so they now live with each game, not in the tool:
`regress/fixtures.json` plus the C files, here in `decomp/regress/` (88 fixtures, tracked) and in each Spawn
workspace (untracked, like the rest of Spawn). core/toolcfg.patterns adds them through tests/patterns.local.json;
tests/patterns.json keeps the project keys with an empty fixture list, and a test stops game C coming back. Checked
field by field and byte by byte against the old set (0 differences), then regress `--sample 0 --reuse` over every
project: 284 items, 0 unexpected. DecompPipeline also has a single-commit `public` branch with no game code, ready
for publishing (not pushed; visibility unchanged).

## 2026-10-16 12:00: port phase C done (60 s of main-loop frames); raw lint R12; six re-matches on new hints

- **Correction to the 10:30 entry: there is no boot-ROM read.** The original GridNode_PruneEntityCells (8c043cb4)
  passes r5 = r15 + 0x28, a local Vec3. Its raw C passed 0 at a call no test vector reached, and the readable C
  copied that. The zero-offset change made on that wrong premise is reverted.
- **The class:** raw C is unverified at call sites no vector reaches (1929 of TC's 8814, in 300 functions). The
  judge compares call arguments only when a call runs. The port found six such functions.
  - Frame addresses passed as 0: Track_NextLocator (8c048ad8, the script cursor r15 + 0xc), 8c043cb4, 8c03ec88
    (r15 + 8) and 8c01af38 (r15).
  - Effect_SpawnEmitter (8c06419c) passed 0 for the emitter's matrix. Its vectors reached 4 of 46 calls.
  - MeshNode_DrawModVol (8c05cf50): no vector ran its emit loop.
- **Pipeline (DecompPipeline):**
  - Raw lint R12 (core/frame_args, wired in check.run_check, TASK rule R12, tests FrameArgs). It fails a tc_call
    whose argument word is 0 (or a variable only ever set to 0) where every asm call of that callee passes r15 + k.
    It flags exactly the four frame-address functions above.
  - `tools/requeue.py --seed NOTE` starts a re-match from the function's matched C (import/ADDR.c + note). Unseeded,
    Effect_SpawnEmitter failed 4 attempts (2 did not build, 2 at 30/48); seeded, it passed on attempt 1 for $0.02.
  - refine's restart note for a stale readable file also covers changed test vectors. Restarted from its old file,
    Effect_SpawnEmitter's readable C passed on attempt 2 (the from-scratch redo timed out).
  - Gate: tools/regress.py, 246 items, 4 unexpected. The 4 are gend samples that fail on `args.rlo[0]` at calls,
    and they fail the same way on a clean HEAD checkout (pre-existing; open question below).
- **Re-matched:** oracle hints (oracle/hints/) for the six functions reach every flagged call. The new harnesses
  reach 8c048ad8 13/13 blocks, 8c043cb4 12/12, 8c05cf50 6/6, 8c06419c 108/114 (45 of 46 calls). Raw C for all six
  was re-matched at 48/48 + 48/48. Readable C was redone and verified, and every flagged call now passes the local.
- **Types and readable redos since 10:30:** PosedMeshNode (s17.h, a posed node local is 0x4c bytes), Contact is
  0x28 bytes (s13.h, the impulse Vec3 at 0x1c). Redone: 8c0192e0, 8c03fa54, 8c0383a0, 8c0450ae, and 8c04f8ee
  (`char message[0x400]`).
- **Port:**
  - acosf and ldexpf were logging stubs returning 0; they now use the host CRT (port_libm.c, gen_port.py CRT).
  - Shc_Div, Shc_ModU32, Shc_BitFieldGetU32 and Shc_BitFieldGetU16 were written from their disassembly
    (platform/shc_rt.c): div() semantics, errno 1102 on a zero divisor, and bit fields counted from the MSB.
  - kmRender returned at once, so the main loop ran unthrottled (2 vertical blanks in 60 s). It now waits for the
    vblank it flips at.
  - The exit line logs the vertical blanks.
  - **Result:** `--seconds 60` runs 2801 main-loop frames (Scene_Update scripts, entities, effects), loads scenes
    and textures from the disc, ends on the watchdog with no crash and no must-work stop, and builds with zero
    warnings.
  - The remaining 38 stubs are rendering (Kamui, and the library's polygon emitters that MeshNode_DrawGroups hands
    to MeshIter_NextGroup) for phase D, and input, sound, movie and VMU for phase E.
- tests/test_tooling.py: 267 OK.

## 2026-10-16 10:30: port phase C reaches the main loop; undersized stack buffer fixed; stopped on a boot-ROM read

- **Port:** start-up now runs to `g_mainLoopFn(Game_RunFrame)`: App_MainLoop runs, the first frame starts the
  first scene (Scene_Start, Level_Begin), entities spawn. New platform code since the 07:10 entry: gdFs over the
  disc image (platform/gdfs.c, gdi.c run-time reads and TOC), Gd_GetToc, the Kamui vertex buffer and scene lists
  (display_hw.c, km_scene.c), the generic heap (heap.c) under syMalloc and amHeapAlloc (sound RAM at 0xa0800000),
  Shc_BlockCopy, the P2 mirror at 0xac000000. must_work.txt records each blocker reached and how it was resolved.
- **Found by the port: 8c06fc14 Lib_PoseMixerInit** passed an 8-byte `AnimFrame` local to Anim_ReadFrame, which
  fills the header plus node_count + 1 JointPoses (0x2f0 bytes; the original's frame has exactly that). Natively it
  smashed the return address (call to 0 after Mem_Zero). The judge cannot see a host stack overflow.
  - Pipeline: context.md's stack section gives each own-frame address's span up to the next named stack address or
    the prologue's saved registers (core/readable_stack.prologue_pushes, frame_spans; tests/test_port_c.py).
    s32.h's AnimFrame comment says a caller's buffer is a LibAnimPoseBuf. Redo attempt 1 PASS with LibAnimPoseBuf.
  - Audit (read-only, state/frame_audit.txt): 46 readable functions whose x86 frame is smaller than the original's
    address-taken frame region. Most are expected false positives; an Opus triage is running
    (state/frame_audit_triage.txt).
  - Port: `tools/build.py --checked` builds unoptimised with /RTC1 in build/x86chk, so an overrun local stops the run
    by name. It reaches the same point with no check failure.
- **Stopped (decision for the user):** GridNode_PruneEntityCells (8c043cb4) calls
  `Shape_OverlapsBody(&grid->cell_box, NULL, body)` and the callee reads the offset vector at address 0: on the
  Dreamcast that is the boot ROM, so the original tests the cell box at whatever the ROM's first 12 bytes are as
  floats. The verifier models unmapped reads as 0 (the oracle records a fault and returns 0); the harness of
  8c043cb4 stubs the callee, so nobody saw it. The port faults (Windows cannot map page 0).
- tests/test_tooling.py: 265 OK.

## 2026-10-16 07:10: port found void-callee r0 used as a value; lint RR7; HostFile_Close, Transform_Mul fixed; 8c05cf50 open

- **Found by the port:** Transform_Mul (8c0615e0) crashed natively calling address 0. The original loads r0 =
  Xmtrx_LoadTransform and does `jsr @r0` twice; the callee never writes r0, so both calls go to it. The readable
  file cast the void callee to return u32 and called that "result": the judge's mock returned the recorded word, a
  native build returns garbage.
- **Pipeline:** lint RR7 (core/readable_lint.void_result_lint, wired in core/readable_check): a void-declared function
  cast to a value-returning type with its result used fails. TASK R4 says to call such a function by name.
  Tests: tests/test_batch30.py VoidResult. A scan of all 2541 readable files finds 3: 8c0615e0, 8c04f854, 8c05cf50.
- **8c04f854 HostFile_Close: fixed.** Lib_HostClose (SDK, no readable file) is `syscall(2, fd, 0, 0)` and returns
  its r0 like its Lib_Host* siblings: names `s32 Lib_HostClose(s32 fd)`, `raw_ret: s32` (no harness to rewrite;
  sig_override.py clean). `refine.py header` OK. Haiku redo 1 attempt PASS: `return Lib_HostClose(file);`;
  verify PASS.
- **8c0615e0 Transform_Mul: fixed.** The first Haiku redo (3 attempts) failed 48/48: the harness's mocked
  Xmtrx_LoadTransform returned a random r0 (0x8cc01100), so the judge wanted the second call there. Per-function
  fix as for Mat3_Mul (8c06161c): `oracle/hints/8c0615e0.txt` `genret 0 0x8c061498`; re-prepared 48+48 (2/2
  blocks), matched C 96/96. Haiku redo attempt 1 PASS: `Xmtrx_LoadTransform(b); ... sh4_frchg();
  Xmtrx_LoadTransform(a);`, no `load_mat3_addr`. Verify PASS.
- **8c05cf50 MeshNode_DrawModVol: open, raw C is wrong.** The asm reads `mov r0,r13` in the delay slot of the jsr
  to Lib_ModVolEnd (void), so the loop tests MeshIter_NextGroup's s32 result. Both the matched raw C and the readable
  file test Lib_ModVolEnd's "result". The harness never ran the loop (3/6 blocks): the mocked MeshIter_Init writes
  nothing, so iter.polys_left (frame word 0x8cffdfe4) was always 0. With the hint `genrange 0x8cffdfe4 0 3` it
  covers 6/6 blocks, and the matched raw C then fails 53/96 (wrong number of loop passes). It needs a raw re-match
  first (requeue plus a server run), then the hint, re-prepare and the readable redo. The hint and harness were
  reverted, so the matched C passes its old harness again. Verify still reports the readable file STALE (RR7).
- **07:35 Fs_LoadDirCount (8c04d37c): fixed (found by the port).** It never sets r4: it passes its caller's r4 (the
  path) on to gdFsLoadDir. gdFsLoadDir is an opaque GD-FS thunk (`jmp` through a table), so Ghidra and the harness
  see no parameter: the raw signature is `void`, nothing is compared at that call, and raw.c passes 0 in r4.
  - Names: `s32 Fs_LoadDirCount(const char *path)`. The pipeline has no raw-parameter override, so the harness is
    unchanged. `refine.py header` OK; matched C of 8c04d37c and 8c04d39c 96/96 each.
  - The first redo passed with `(void)path; gdFsLoadDir(NULL, ...)`: the judge cannot see r4 there. Pipeline:
    core/arg_passthrough.py. When a parameter raw.c does not use is passed on unwritten to a callee that takes it,
    context.md now adds a NOTE telling the agent to pass it on (test: tests/test_batch30.py PassThrough).
  - Second redo: attempt 1 PASS, `gdFsLoadDir(path, (GDFS_DIRREC)g_fsDirRec)`. DirCache_AddDir redo: attempt 1
    PASS, `count = Fs_LoadDirCount(path);`. Verify 4/4 (with 8c0615e0 and 8c04f854). tests/test_tooling.py: 262 OK.
- **Audit (read-only): state/arg_passthrough_audit.txt.**
  - Argument registers read, or passed on unwritten to a callee taking them, but not declared: 11 functions, all
    readable, none in file system, display or init. Mostly fr9/fr11 passed to Mat3_FromForward / CamAngles_Delta
    (the designers' `pass_fr9` placeholders) and SHC helpers whose "read" is a save.
  - Second section, the wider gap: 52 callees whose argument registers the judge never compares (callee records
    without them), called by 142 readable files. This includes the start-up path: gdFsOpen, gdFsChangeDir,
    gdFsSetDir, gdFsEntryErrFuncAll, gdFsLoadDir, Gd_GetToc, syMalloc, syFree and Config_*. Spot checks (Fs_Init,
    Fs_Open) match the asm. The general fix (an opaque indirect-jump thunk reads its prototype's registers) is a
    tooling batch.

## 2026-10-16 05:30: TC re-stamped (2538 harnesses); final audit run 1 FAIL on 8c0633cc, fixed; run 2 INCOMPLETE (accepted)

- **Re-stamp:** `tools/reprepare_stale.py --stamps --max 100` in bounded chunks, 23:29..03:50 (the 3 h loop cap hit once;
  the tool resumed). 2538 re-prepared, 0 prepare errors, 0 matched raw C failing its new harness; the cascade found no
  callee records left to refresh. Chunks took 4-18 min (later, larger functions are slower).
- **Final audit run 1** (`final_audit.py --recount`, 03:50..05:05, `state/final_audit-20261016-035052.txt`): VERDICT
  FAIL, 7 checks pass, 2 fail. Both failures were 8c0633cc:
  - oracle: raw recount 2540/2541;
  - verify: 2228/2229, the one HARNESS_STALE.

  It is the case tooling-b28 had kept on its old harness: batch 28's re-prepare gave one vector a random odd r4
  (0x8ca99097) plus a NaN, and an unaligned f32 store slipped past the NaN-tolerant compare (1/96). The full
  re-stamp re-prepared it like every other harness.
- **Fix (per-function, the established mechanisms):**
  - `oracle/hints/8c0633cc.txt`: `ptr r4`, `ptr r5` (RigidDynamics_Integrate's two object pointers get aligned
    chunks);
  - that alone dropped block coverage 7/7 to 6/7: the rare branch at 8c0634de..8c063520 (2/96 before) went
    unreached. `state/vectors.json` `"8c0633cc": 192` brings it back: dev 192 + hidden 48, 7/7 blocks in the dev set.
  - Matched raw C 240/240; readable verify 1/1.
- The general fix (the oracle faulting unaligned accesses, so no harness depends on hints for it) stays a follow-up.
- **Final audit run 2** (05:07..06:09, 61.7 min, `state/final_audit-20261016-050720.txt`): VERDICT INCOMPLETE,
  9 checks pass, 0 fail. The only open item is the extras check listing 8c077c30 (the documented modal-loop
  blocker), which the goal accepts. Next: ready check, commit and push both repos, then port phase C.
