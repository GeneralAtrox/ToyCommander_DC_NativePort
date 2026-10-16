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
- Raw C at call sites no vector reaches (1929 of 8814 TC sites): R12 covers frame addresses passed as 0. Other
  dropped arguments (Effect_SpawnEmitter's matrix) are found only by hints or by the port. A coverage-driven hint
  pass over the 300 functions would close the class.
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

## 2026-10-15 23:30: batch 30 deployed (engine-design's tooling leftovers); TC re-stamp started

Batch 30 is deployed to the live DecompPipeline (backup/batch30-20261015-232707). Report:
DecompPipeline/STAGE_REPORT_batch30.md.
- Built by engine-design in DecompPipeline_stage30, which was cut before batches 28 and 29. The coordinator merged
  it into DecompPipeline_stage31, a fresh copy of live: the six core files were untouched by 28/29;
  tests/test_tooling.py merged by hand. Tests 259/259 on stage and on live.
- What changed: sig_rewrite accepts a trailing comment; stack_uninit counts a frame address in a callee's own
  argument registers as an escape (TC uninit-read list 14 to 12: 8c04ce18, 8c04dc3c drop out); names entries can
  carry `"was"` (old names) and sync-names renames them; sync drops `(void)` before a callee that became void.
- Gate (`--projects all --sample 15 --jobs 2`, 40 min): 395 items, the 8 known Spawn failures plus the two
  tc-call-target-8c08d48c fixture items. Those were drift from the later `raw_ret` s32 on Lib_MovieStop; both
  fixtures now return s32, and alone they give 2 items, 0 unexpected (on stage and on live).
- Next: `tools/reprepare_stale.py --stamps` over TC (2538 harnesses not current after batch 28's Java change, in
  bounded chunks of 100), then `tools/final_audit.py --recount`.

## 2026-10-15 23:00: three parallel sessions: batches 28 and 29 deployed; engine 312 of 314 matched and readable

The user asked for the open engine work to be split across 3 Opus sessions sharing this checkout, with lock folders
under `C:/Projects/DecompPipeline_locks/`. Their full notes: progress/notes_tooling-b28.md,
progress/notes_engine-blockers.md, progress/notes_engine-design.md.

**Totals (ledger):** 2543 functions, 2541 matched and readable. Game 2229/2229. Engine 314: 312 matched and readable;
8c0923e0 is now intent-only hardware (tier excluded), 8c077c30 is blocked (Open questions).

**Batch 28 (tooling-b28), deployed 20:10, backup batch28-20261015-201053.** Gate 393 items, only the 8 known Spawn
failures; live tests 240/240.
- Random call targets: a mocked call to a target outside guest RAM that is no constant of the body makes the vector
  invalid; the word becomes a fresh chunk pointer (TcCalls.java). The scan found TC 86 functions, Spawn 199. In the
  32-bit readable runner such values can be live host DLL code, so readable files could fail after a reboot.
- The readable runtime reports the function under test's own address as its guest address (`rd_set_self`).
- 76 TC harnesses re-prepared, 76/76 readable re-verify. 8c06dc28 and 8c08d48c readable (earlier attempts adopted;
  no Haiku). R8's 8c01c0e8 and 8c01e97c pass on the new harnesses.
- fr12..fr14 (planned as item 2) turned out to be done since batch 2c.

**Batch 29 (engine-blockers), deployed 21:59, backup batch29-20261015-215930.** Gate 395 items, 8 known; live 249.
- `mova` words annotated in the Haiku sandbox asm (8c07f4b8's class; 1834 TC mova lines).
- The rescue pass checks stores at the store and repairs the base's source (8c079c1e, Spawn 10).
- TcCatalog treats `or` like `add`: 8c0923e0 gets hw_refs and becomes excluded.
- target.json `locked_scripts` gains TcProvenance, TcSaves, TcText (the last two were missing on live).
- Per-function: 8c07de6c (g_floatMax pinned by a genrange hint), 8c07e4be (192 dev vectors for a reused frame slot),
  8c07f4b8, 8c079c1e, 8c08d638 matched and readable.

**Engine design (engine-design).** Batch 27 follow-ups, request lists and 16 Haiku readable redos (16/16):
- raw_ret overrides incl. 8c01c6d0 (s32), Lib_MovieStop / Lib_MovieClose (s32, returning the stored state);
- uninit-stack pins decided (3 hint pins); LibPadDevice, LibMoviePlayer, FileDialog fields; 21 movie middleware
  prototypes; `refine.py header` OK (2760 functions, 923 globals); `refine.py requests` empty.
- **Rule break to review:** some readable files were edited by hand (Lib_MovieStop/Close return values,
  8c097534 and 8c09774c rewritten on struct fields, round-trip casts collapsed in 5 callers, 8c058dca). They pass,
  but the rule is to fix the design or pipeline and re-run. Batch 30 covers part of the cause.
- Tooling left in C:/Projects/DecompPipeline_stage30 as batch 30 (see the 23:30 entry).

**Follow-ups:** unaligned-pointer vectors (Open questions); prepare of 8c04af62 takes more than 585 s; R3 lint on
readable 8c097534 and 8c09774c; sig_rewrite could append `return K;` when r0 is a constant at `rts`; names
`"storage"` cannot say fr0..fr3 (Shc_F32ToU32); collapse `(T *)(uintptr_t)((s32)(uintptr_t)X)` casts in sync; optional
redos declined for usage (8c06ae88 g_hugeVal, S43/S44 field switches, S54 ColorRgbF, S58 HULL_*).

## 2026-10-15 15:20: 8c0811fe matched and named; engine 310 matched, 305 readable; 5 readable failures left

- 8c0811fe was added by the batch 27 post-deploy (see 15:05). Matched with `decomp.py investigate`: PASS on
  attempt 1, dev 48/48, hidden 48/48. It is named in S59 as `void Lib_PadReadSlot(PadSlot *pad)`: g_padReadFn's
  PadReadFn, which fills PadSlot.held, the sticks and the triggers from the port's device record. `header` OK.
- Engine now: 314 functions, 310 matched (4 blocked), 305 readable.
- 8c08d48c (676 B; failed in the pre-design pilot and was skipped by the full round, which only re-runs a
  failed function with --redo) was redone with 3 attempts and failed all 3, in the same way: dev vector 17's
  `player->close` hook holds an unmapped guest address (0x76386e41). Raw C logs the call through tc_call;
  readable C must call the function pointer natively, and crashes.
- **Readable failures left (5):**
  - Guest function pointers used as data, a tooling class: 8c06dc28 (stores its own address) and
    8c08d48c (indirect call through a random hook). Either the vectors seed function-pointer fields
    with known callees, or the readable runtime logs a call through an unmapped pointer.
  - Hidden-vector edge cases in large functions: 8c07de6c, 8c07e4be, 8c08d638.

## 2026-10-15 15:05: batch 27 deployed (raw return-type overrides, functions stored as data, uninitialized stack)

Batch 27 is deployed to the live DecompPipeline (backup/batch27-20261015-144245). The gate passed: 389 items, with
only the 8 known Spawn samples failing. Live tests pass 237/237. Report: DecompPipeline_stage/STAGE_REPORT_batch27.md.

**What changed**
1. A names entry may carry `"raw_ret"`. `tools/sig_override.py --apply` re-types the raw function and judges its
   matched C and callers. `--candidates` lists likely cases: TC 166, Spawn main 131.
2. `tools/data_funcs.py` finds code addresses that functions use as values but that are not functions (TC: only
   0x8c0811fe). `--add` checks with Ghidra first.
3. `tools/stack_uninit.py` finds frame words read before any write (TC 14 functions, Spawn main 1). `--pin` makes
   every vector hold 0 there. The harness meta records it, and the readable notes tell the writer to use 0.

**Applied on TC**
- raw_ret overrides:
  - S39: 8c07b738 is s32 Lib_WindowTrackMouse;
  - S39: 8c07cbba is void Lib_WindowGridToRect;
  - S56: 8c075928 is s32.

  All three matched files pass, and so do their callers 8c07c1b4 and 8c07cc22.
- 8c080f10 is pinned: matched C passes 46/46.
- 0x8c0811fe was added, catalogued (S59), prepared, matched (by the other session) and named Lib_PadReadSlot.
- Readable files, all now readable:
  - Haiku redone: 8c07b738, 8c07c1b4, 8c07cbba, 8c080f10, 8c080eea. The stale files were not hand-edited.
  - New: 8c0811fe.

**Still to do, for the designers**
- 8c04f7b0's raw ret: it is void but returns r0. Once that is fixed, 8c075928 shows up as a tail-call candidate.
- Review the raw_ret candidate lists.
- Decide, case by case, on pinning the other 13 TC uninitialized-stack functions.
- MISSING FIELDS: LibPadDevice +0x04/+0x08/+0x18..+0x1e/+0x30.

## 2026-10-15 13:50: engine readable round: 302 of 309 matched engine functions readable

Run after the S34..S60 design (user: continue past 95% weekly). Haiku, 3 attempts per function, on a header
snapshot.
- **Pilot:** 20 functions spread over the engine systems (145 B to 8.3 KB raw), 10 workers. Result: 20/20
  readable, no MISSING FIELDS, no repeating failure class. The pre-design pilot was 16/20.
  Log: `state/readable_pilot2.log`.
- **Full round:** the other 269 matched engine functions without a readable file, 40 workers (cap 48 while
  batch 27's stage Opus ran). Result: 263 readable, 6 failed. 285 attempts, about $5.7 notional; 7 machine
  drafts were adopted. Log: `state/readable_engine_full.log`.
- **Engine total:** 313 functions, 309 matched (4 blocked: ENGINE_BLOCKERS.md), 302 readable.
- **The 6 failures:** no shared class.
  - 8c080eea: RR3, the guest address 0x8c0811fe as a number; that is the pad read function with no catalog
    entry, covered by batch 27 item 2.
  - 8c080f10 Lib_PadRefresh: ORs an uninitialized stack word; batch 27 item 3.
  - 8c06dc28: stores its own function address into guest memory; readable C writes the host address, not
    the guest one. Tooling item.
  - 8c07de6c (12.8 KB): 1/96 hidden, infinity vs NaN in one float store.
  - 8c07e4be (17.9 KB): 1/96 hidden, a stack-slot argument pointer differs between calls.
  - 8c08d638 (6.3 KB): 2/96 hidden, one crash with a missing call.

## 2026-10-15 12:15: engine designers S34..S60 done (313/313 functions named); GitHub repos pushed

- **Engine design (item 6, part 1), resumed on the user's "Go".** Four Opus designers ran one at a time, each one
  following `readable/ENGINE_DESIGN_BRIEF.md`: S34-S40 (117 functions), S41-S48 (85), S49-S57 (60), S58-S60
  (51). A short S39 fix-up followed. The batch 26 gate ran in the gap between designers 3 and 4.
  - All 313 engine functions are named in their system's `names/SNN.json`, with 93 engine globals and strings.
    New types are in `include/sys/s34.h`..`s60.h`. Layouts were corrected in `sys/sdk_lib.h` (LibWindow,
    LibMoviePlayer 0x250, LibListView, LibFileBrowser); it is now 389 lines.
  - `refine.py header`: headers OK. `coverage` S34..S60: 0 overlapping named globals in all 27 systems.
  - Prototype changes were verified on the readable files that use them: designer 2 6/6, designer 3 14/15,
    designer 4 10/10.
  - **Redo in the next readable round:**
    - 8c0905f0 is STALE: its prototype went from 3 parameters to 2, and the third was an accidental read.
    - 8c07d788 still calls 8c07f4b8 by its raw name.
  - Open requests are in `readable/requests/S34.md`..`S60.md`: renames for game systems S05, S09, S32 and
    others, and SDK names wanted.
  - Pipeline items:
    - raw return types for 8c07b738, 8c07cbba and 8c075928;
    - 8c0811fe (pad read) has no packet;
    - Lib_PadRefresh ORs an uninitialized stack word, which readable C cannot express at /WX.
- **GitHub (user request):** both repos were pushed as private, MIT-licensed:
  - GeneralAtrox/DecompPipeline;
  - GeneralAtrox/ToyCommander (the root is the ToyCommander folder; its `.gitignore` is an allow-list: no disc
    data, SDK material, Ghidra projects, packets, harnesses or vectors).

  Machine paths in the docs were replaced with `<pipeline>`/`<workspace>` and repo-relative defaults. Older
  PROGRESS entries moved to `progress/DAY.md` (index: PROGRESS_ARCHIVE.md). The pipeline onboarding guide is
  `docs/NEW_GAME.md`.
- Weekly usage went from 90% to about 93% over the four designers.

## 2026-10-15 12:00: batch 26 deployed (string names, large-function effort, hidden constants, no machine paths)

Batch 26 is deployed to the live DecompPipeline (backup/batch26-20261015-115826). The gate passed: 389 items, with
only the 8 known Spawn samples failing. Live tests pass 226/226. Report: DecompPipeline_stage/STAGE_REPORT_batch26.md.

**What changed**
1. `refine.py strings [targets|@FILE|--scope] [--write]` gives read-only strings machine names (`g_str_*`,
   `g_fmt_*`), written into the owning system's names file. It never overrides an existing entry.
2. A raw.c over `readable_large_bytes` (4096) runs at `readable_effort_large` ("medium"), with a long-function note.
   Set it to 0 to turn this off.
3. The constants that batch 25's projection hid come back in part: 139 hidden names drop to 118, and the
   WEAPON_LEVEL_MIN/MAX names are back. context.md grows by 110 B at the median.
4. Machine paths moved from config.json and tests/patterns.json into the git-ignored config.local.json and
   tests/patterns.local.json.

**Haiku A/B** (40 functions on two TC copies, one attempt each)
- Pass rate is 38/40 new against 36/40 old. The engine pilot went from 17/20 to 19/20, and all 3 string failures now
  pass.
- Notional cost fell by 20% ($1.99 to $1.59), and median output by 30%.
- The 7 files whose constants came back use the names in 7/7 cases, against 0/7 before.
- 8c08d48c (R8) and 8c011694 fail in both arms.

**Post-deploy, done at 12:15.**
- `strings --scope` on live TC found 0 unnamed strings: the engine designers had named all 224.
- 5 redos all passed on their first attempt: 8c0734a0, 8c073536, 8c06d604, 8c0905f0 (new 2-parameter prototype)
  and 8c07d788 (the raw callee name is gone).
- MISSING FIELDS, for the designers:
  - 8c0905f0: the PIC file header struct;
  - 8c06d604: the u32 at player+0xb8.

