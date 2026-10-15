# Progress log

Goal (set 2026-10-11): Toy Commander, then Spawn, decompiled to verified, readable C. Stop before the port
phase (platform layer, build, running the game). Newest entries first. Older entries: PROGRESS_ARCHIVE.md (one file per day under progress/). Counts are from `state/ledger.json`.

## Open questions

- `fmac` rounding: the emulator rounds twice; real SH-4 may round once (fused). 8c01ac9a differs by 1 ulp.
  Needs a hardware reference (or Flycast's interpreter, which models it) before the checker changes.
- `frchg` bank swaps that leave entry fr0..fr15 in XMTRX (8c0613b8, 8c061ae0, 8c061b14) need bank-aware
  dataflow to be classed unsupported; today they just fail.
- R8 (no machine-code reads) fires when a random input pointer leads both the original and the C to read a code
  address as data (8c01c0e8, 8c01e97c). Fix in the input generator (keep pointers out of code), not in R8.

- Spawn function discovery: small code holes remain between found functions (e.g. 0x8c05a2e0, 0x8c021536).
  Before Spawn counts as done, a completeness check must account for every byte of the game range (function, data,
  padding).
- Spawn's game range ends at 0x8c05f440 (SHC divide helpers start the libraries). Spawn functions at 0x8c05f440+
  that byte-match TC "game" functions (207) are trivial stubs (one TC stub matches many); none is game code.

## Batch-2 candidates (collecting; fix only once Haiku has attempted everything)

- Deployed in batch 2b (06:10): stack arguments at calls, hardware-exclusion false positives, tail branches into
  another function.
- **fr12..fr14 as a vector accumulator (22 TC functions skipped).** S25's hand-written vector library
  (8c061208.., 8c0635b8.., 8c06363c..) takes and returns a vector in fr12, fr13 and fr14. Its callers set those
  registers before the call. Staged fix: model fr12..fr15 as runtime state, like the XF bank:
  - random at entry (a new vector line);
  - compared at exit, and at calls of functions that read them at entry;
  - read and written from C with `sh4_fr` / `sh4_set_fr`.
  Ordinary functions preserve fr12..fr15 (callee-saved), so for them the exit compare cannot fail.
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

## 2026-10-15 06:05: goal item 6 stopped under the goal's stop conditions; overnight run ends

Item 6 is "if time is left". Both of its parts stop here, each under a stop condition the goal lists.
- **Readable pilot: ran, then stopped on a repeating failure class** (05:15 entry). 16 of 20 engine functions
  became readable. 3 of the 4 failures share one class: unnamed engine rodata strings. The stop rule applies: "stop
  a track ... on a repeating failure class in a pilot, and record why".
- **Designers naming the engine's structs and types: not started, because usage limits are close.** A fresh
  reading at 06:04 used the pipeline's one-line Haiku probe (core/usage.py):
  - weekly window: 89%, status `allowed_warning` (the account is past its warning threshold), limiting window
    `seven_day`;
  - weekly window resets in about 26 h; the 5-hour window is at 15%.

  The designer pass is Opus work over 313 functions plus their strings and structs. The rule "stop everything when
  usage limits get close" applies. Spending the last ~11% of the week on it is the user's call.

Where item 6 picks up:
- Designers name the engine strings: 0x8c0a2710 and 0x8c0a26dc first, then the rodata the 313 functions use.
- They also name the structs that the MISSING FIELDS reports list.
- Then `refine.py run --redo` on 8c0734a0, 8c073536 and 8c06d604, and readable rounds over the other 293.
- 8c08d48c waits on the input-generator pointer fix (Open questions, R8).

State at the end: nothing of this session is running; no Java processes remain; the TC server is stopped with the
loop off; the other session has been told that Ghidra, gates and Haiku are free.

## 2026-10-15 05:55: goal items 2 and 5 re-verified; the port run now stops at the first must-work stub

**Gate (item 2), run again on live after the engine match round.** Command: `tools/bounded.py 3500 python
tools/regress.py --projects all --sample 15`. Result: 389 items, 8 unexpected, the same 8 known Spawn failures:
- gend 8c565534, 8c565868, 8c5661fc, 8c56643c;
- sstma07 8c9c8f80, 8c9c9100;
- sstma08 8c9c89a0;
- sstma09 8c9c92c0.

Total 27.9 min. No Ghidra or refine work ran alongside it.

**Port (item 5), rebuilt from scratch with `python tools/build.py --run --seconds 20`:**
- gen_port: 2229 readable files, 2546 registry functions, 826 globals, 285 typed stubs, 1627 bare stubs, 11
  hardware functions, 21 CRT, 4173 dispatch rows.
- build: exit 0; 0 warning, error or unresolved lines in `build/build.log`; 2271 compile commands with `/W4 /WX`.

Two changes:
- **Only game-range readable files are compiled.** Engine readable files now exist (the readable pilot), so
  `gen_port.py` writes the list to `build/gen/readable_files.cmake`, limited to `game_end`. The skeleton compiles
  exactly the 2229 game files. Every SDK and engine function stays a logging stub. `--engine` adds the engine's
  files.
- **`must_work.txt` with `port.exe --must-work`.** The first call of a listed stub ends the run with exit code 3.
  The list holds Lib_DisplayDriverEnum and Lib_DisplayModeEnum. Display_Init cannot select a mode while they are
  stubs (01:40 entry).

Run:
- 1GUTH.BIN: 748444 bytes loaded at 8c010000.
- fsca: 0 of 65536 entries differ.
- Stubs reached: Sys_Init, Lib_ManifestGetState, then Lib_DisplayDriverEnum.
- `EXIT: first must-work stub reached: 8c0734a0 Lib_DisplayDriverEnum`, exit code 3.

The run stops cleanly at the first stub that must really work. The exit-path hang in the 01:40 entry no longer
happens, because start-up no longer continues past that stub.

## 2026-10-15 05:20 (updated 06:00): goal item 1 addendum: the "115 unclassified" reproduced and classified

The 115 comes from `port/PORT_PLAN.md`, computed on 2026-10-14 23:54:
- the 153 `Lib_*` roots in SDK.json, closed over `state/graph.tsv` call edges;
- the walk stays in the catalog at or above 0x8c068000 and stops at named non-`Lib_*` SDK functions;
- it reached 383 functions: 268 inside 8c06ae88..8c081b0e and 115 outside.

**Reproduced exactly.** The same script, recovered verbatim from that session's transcript (scratchpad
`exact115.py`), was run on `backup/scope-20261015-033620/state/graph.tsv`. That is the graph as it was before the
03:36 `systems --graph --extend`. Result: **383 = 268 (55,852 bytes) + 115**.

The earlier mismatches came from the graph. The SDK-FID entry (01:50) got 343, and the first re-count got 109-199.
Both used a rebuilt graph or different stop rules.

**The 115, classified by SDK-FID's `classify.tsv`.** One row each, with FID names, is in `state/sdk_fid_115.tsv`:
- **74 sdk:** FID or library-object evidence, never decompiled.
- **40 engine:** all 40 are in project.json `extra_functions`, so all were in the match round.
- **1 unknown:** 8c097186. It is not reached from the game's calls and has no SDK evidence.

**The 268 in the engine range:**
- 236 are in `extra_functions`.
- 30 are sdk by FID or library-object evidence. Examples: Lib_VideoStart and Lib_VideoGetRect at 8c06dd5e and
  8c06ddfe, which are video player code.
- 2 are unknown: 1 unreached, 1 hardware.

The Kamui-adjacent `Lib_*` result is in the 01:50 entry: 15 functions, engine code.

## 2026-10-15 05:15: engine readable pilot: 16 of 20; stopped on a repeating class (goal item 6)

`refine.py run` on the 20 match-pilot engine functions: 20 Haiku workers, no designer pass first, $0.95 (notional).
- **16 readable** (all 6 hard ones included). 7 agents reported MISSING FIELDS: record offsets with no named struct.
- **4 failed:**
  - **Repeating class, 3 functions:** the engine's read-only strings have no registry name. An agent can't pass the
    original's guest pointer, because RR3 forbids raw addresses and the rules forbid globals and literals.
    - 8c0734a0 and 8c073536: sprintf format at 0x8c0a2710.
    - 8c06d604: Debug_Alert message "Init" at 0x8c0a26dc. A host copy of the string fails the argument
      compare.
  - **1 vector problem:** 8c08d48c. In vector 17 the callback at obj+0x24 is random (0x76386e41, not a guest
    address). The raw C's tc_call survives it; a native indirect call crashes. This is the input generator's
    pointer problem, already in Open questions (R8).

Per the stop rule, the readable track stops here. The class needs design work, not Haiku retries:
- Designers name the engine's strings (rodata literal pool) and its structs and types in the registry. The MISSING
  FIELDS reports list the struct offsets.
- Then the 4 get `refine.py run --redo`, and the rest of the engine follows.

Not started: the designer pass is Opus work over 313 functions. Weekly usage is at 89% ("allowed_warning", resets
in about 27 h), and the goal says to stop when limits get close.

## 2026-10-15 05:10: engine match round: 309 of 313 matched (goal item 4)

Runs on the live pipeline (scope list deployed 03:40), with the TC server. Watcher off, so no Opus ran besides this
session. No gate ran during the round; the other session was asked to hold gates.

- **Pilot, 04:07-04:16:** 20 extras from 15 systems, 7 easy, 7 medium, 6 hard (up to 636 insns), one worker each
  with the loop off. 20/20 PASS on attempt 1, $0.69 (notional). No failure class.
  The 6 hard ones are weak passes (some call sites never reached). That is a coverage note on a pass, the same as
  for game functions; it is not a failure.
- **Full round, 04:17-05:05:** 48 Haiku workers, loop on.
  - 309 of 313 matched, all by Haiku (claude-haiku-5-5): 307 on attempt 1, 1 on attempt 2, 1 on attempt 3.
  - 53 weak passes.
  - Total cost $10.18 (notional). Weekly usage went from 88% to 89%.
- **4 blocked,** each with its blocker in `ENGINE_BLOCKERS.md`:
  - 3 oracle blocks, found in the 04:05 prepare:
    - 8c077c30: reads code; loops past 4096 calls.
    - 8c079c1e: writes outside RAM.
    - 8c0923e0: reads code and hardware registers; may belong on the excluded (intent-only) list.
  - 1 failed: 8c07f4b8. Dev 48/48 but hidden 47/48 on all 3 attempts. Haiku cannot see the failing case.
    Needs a dev vector that covers that path, then a requeue.

Overview now: 2229 game + 309 engine functions matched. The loop is off again.

## 2026-10-15 04:05: engine list test vectors prepared (goal item 3)

TC project.json `extra_functions` holds the 313 engine functions (entry of 03:40). The oracle prepare for all of
them (packet, 48 dev + 48 hidden vectors, original run) ran 4 at a time in Ghidra slots, servers stopped. Results
are in `state/prep_extras.tsv`.
- **310 ok:** 48/48 dev and 48/48 hidden valid vectors.
- **3 blocked, below the 16 valid vectors needed:**
  - 8c079c1e: dev 13, hidden 11; writes outside RAM (x744).
  - 8c077c30: dev 0, hidden 0; faults reading code, and more than 4096 calls (a loop the mocked callees never
    end).
  - 8c0923e0: dev 0, hidden 0; faults reading code and a hardware register.

  These need input hints or a checker change before they can be matched. They go on the open list with these
  blockers.

The match server prepares again when it takes a function, so this pass was the readiness check.

## 2026-10-15 04:30: batch 25 deployed (Haiku sandbox about 10x smaller)

- **Deployed:** 03:01, backup `DecompPipeline/backup/batch25-20261015-030113`; 14 files.
  - Gate: 389 items, only the 8 known Spawn samples fail.
  - Live tests: 174 OK (206 since the scope deploy).
  - test_tooling.py was hand-merged so that live imported only modules present in live; SDK-FID deployed
    separately.
- **The sandbox (core/lean_* modules, core/readable_sandbox.py, split out of refine.py):**
  - **Struct projections:** a struct with more than 8 members shows only the members raw.c reaches or the readable
    file names; the rest are `_pad_` arrays, so size and offsets stay exact.
  - **Proof:** each projection is checked against the full definition by static asserts, in `verify --lean` and
    the preflight. All 11,297 TC projections pass.
  - **Far structs** (more than 2 pointer hops away) are forward declarations only.
  - **Comment-following** runs 2 rounds instead of 4.
  - **One copy of the types:** in context.md; types.h is a stub.
- **Sizes (TC, median / p90):** context.md 10.6 / 56 KB, down from 113 / 141 KB.
- **Haiku A/B** (40 hard functions, one attempt each, old sandbox against new):

  | | old | new |
  |---|---|---|
  | first-attempt pass | 40/40 | 39/40 |
  | cache reads, mean / median | 122k / 72k | 52k / 38k |
  | cache writes, mean | 39k | 19k |
  | output, mean | 4.7k | 3.6k |

  - The one failure, 8c050c48, is a Haiku ordering choice: out overlaps from in a hidden vector, and the
    original writes field by field. It is not missing context.
  - Quality held: 0 raw names; generic locals in 1 file, against 2.
- **Post-deploy:** `verify --lean` on the 2229 TC readable files gives 2229/2229.
- **Optional follow-up:** constants named only in the comments of members a projection drops are hidden: 139 names
  in 90 TC files (WEAPON_LEVEL_MIN/MAX the most common). Bringing those small groups back costs about 1 KB.
- **Coordination:** the scope list adds 313 engine functions to TC. The 2026-10-14 final audit (2229/2229) covers
  the old scope; a new audit is due once those functions are matched and readable.

## 2026-10-15 03:40: scope list (goal item 2, planned as "25b") deployed with SDK-FID; engine list in project.json

**Tooling.** An Opus stage agent built it in its own copy, DecompPipeline_stage_scope, because another session's
batch 25 was using DecompPipeline_stage at the same time. The report is STAGE_REPORT_scope.md there.
- **New project.json key `extra_functions`:** hex addresses, or a file in the workspace. They are decompiled
  beyond `game_end`/`game_ranges`. "In scope" has one definition, in the new `core/scope.py`.
- **Every use of game_end/game_ranges was audited:**
  - The orchestrator queue/tiers/stats, systems (sysassign, assign_systems), audit, final_audit, open_list,
    doctor, xmatch/xproject and the UI now use scope.
  - Catalog setup (TcRuns) and the byte classes (coverage, completeness) still use the game ranges. Extras get
    their own line there.
- **Without the key, behaviour is unchanged.**
- **Proof on a TC copy with the 313 list:**
  - the catalog's 11 outputs are byte-identical;
  - the orchestrator sees 2242 + 313 functions;
  - all extras land in systems of their own;
  - oracle prepare of 10 extras: 48/48 dev and hidden vectors each;
  - a fake-agent match passes end to end;
  - a game readable verify passes;
  - final audit shows the extras as INFO "open", verdict INCOMPLETE.

**Rebase onto live after batch 25 deployed.**
- Batch 25's 13 files were taken unchanged (none overlapped).
- test_tooling.py was hand-merged.
- 206 tests OK.

**Gate:** `regress.py --projects all --sample 15`: 389 items, 8 unexpected, exactly the 8 known Spawn failures
(gend 8c565534/8c565868/8c5661fc/8c56643c, sstma07 8c9c8f80/8c9c9100, sstma08 8c9c89a0, sstma09 8c9c92c0).
Total 28.8 min.

**Deploy:** live `backup/scope-20261015-033524` (16 changed, 13 new). It includes the SDK-FID tools (tools/sdk_fid*,
sdk_classify, is5cab, fid_scripts) and README lines. Live tests: 206 OK.

**TC (goal item 3, first half).**
- Backup at decomp/backup/scope-20261015-033620 (project.json, systems.json, systems_assigned.json, graph.tsv).
- project.json `extra_functions` now lists the 313 engine functions inline (SDK-FID's engine_functions.txt; SDK
  functions excluded). The 19 borderline Duck-player glue functions stay in it, as SDK-FID recommended.
- `systems --graph --extend`, then `assign_systems.py`: 27 new extra systems, S34 to S60. The 33 game systems are
  unchanged.
- `doctor.py`: OK.

Decisions taken (defaults, reversible):
- Open extras leave the final audit INCOMPLETE, not FAIL.
- N stays the game ranges.
- Extra systems come from Louvain over the extras' own graph.

Note for the records: the 2026-10-14 final audit PASS (2229/2229) covered the old scope (game range only).
With the 313 engine functions in scope, a new final audit is needed once they are matched and readable.

## 2026-10-15 01:50: SDK-FID (goal item 1, planned as "25a"): TC's library split into SDK and engine

An Opus stage agent did this; it is not deployed yet and will go live with the scope-list batch under one gate.
The tools are new files in DecompPipeline_stage: `tools/sdk_fid.py`, `sdk_fid_lib.py`, `sdk_classify.py`,
`is5cab.py` and `tools/fid_scripts/*.java`. The report is `STAGE_REPORT_sdkfid.md`; the data is in stage
`tests/.work/b25a/` (`tc_fid.tsv`, `classify.tsv`, `validate.tsv`, `engine_functions.txt`).

How it was done:
- R9 was extracted from its installer ISO into `C:/Projects/DreamCast/SegaSDK_work/r9`; SegaSDK_work is 4.6 GB in
  total.
- Function-ID databases were built from R9 and R10.1 under `SuperH4:LE:32:tcfix`, using libsplit and elfcnv from
  the SDK (both approved). Each build takes about 9 min, and a re-run skips finished work.
- The databases were applied to a fresh TC import, with function starts from our catalog.

Results:
- **FID names:** 850 of TC's 1931 library functions. 742 have a single name, 6 have a clear winner and 102 are
  tied. R9 matches more than R10.1 (908 against 837).
- **Check against SDK.json** (the 153 names that are not `Lib_*`): 68 agree, 23 differ and 62 get no FID name.
  - 17 of the 23 are placeholder names whose real name is now known.
  - 6 are real conflicts. For example, our acosf and atan2f are the SHC internals `_in_acoss` and `_in_atan2s`.
  - 15 `Lib_*` guesses are SDK code: Duck TrueMotion video, host file I/O, lseek/read/write and the Ginsu menu.
- **Classification:** 1469 sdk, 313 engine, 149 unknown (148 unreachable from the game, 1 hardware function).
- **Engine list:** 313 functions, 77,972 bytes, from 8c06ae88 to 8c09940c (136 `Lib_*`, 177 unnamed).
- **The Kamui-adjacent `Lib_*` (VtxList/PolyHeader/ModVol/ClipStrip/VtxEmit, 15 functions):** engine code, not
  Kamui internals. None matches either SDK release, none sits in Kamui's ranges, and TC uses none of Kamui's strip
  API.
- **The "115":** this did not reproduce; the fresh graph gives 343 (164 sdk, 177 engine, 2 unknown).
  - Under Lib_MoviePlay, the movies use Duck TrueMotion (not Sofdec). 19 player/GD-ROM glue functions (3,166 B)
    are borderline and stay in the engine list.
  - Everything under Lib_Host*/Lib_Low* is SDK.

Tests: `python -W error tests/test_tooling.py`, 186 pass, 13 of them new.

Follow-ups:
- 8c067c2c..8c067fe0 is SDK runtime code, so `game_end` should probably be 8c067c2c.
- The 23 SDK.json name differences are candidates for renaming.

## 2026-10-15 01:40: port phase B: skeleton builds, loads 1GUTH.BIN from the disc, runs Game_Main

Location: `C:/Projects/DreamCast/ToyCommander/port`; the README there explains the design. Built by the fork
session "phase B". It reads decomp/ only and writes nothing here except this entry.

The port:
- is a 32-bit x86 CMake + Ninja project (MSVC 19.38). It builds with `python tools/build.py`.
- compiles all 2229 readable files at the judge's flags (`/fp:strict /arch:SSE2 /std:c11 /W4 /WX /O1`), plus the
  platform layer and the generated code. The result is 0 compiler, librarian or linker diagnostics; it links with
  nothing unresolved.
- generates its game.h with `tools/gen_port.py`, which uses the pipeline core read-only. game.h has the 2546
  registry prototypes and the 826 globals as lvalues on their guest addresses.
- has logging stubs for every function it does not compile: 285 typed stubs (SDK and engine functions that have
  names) and 1627 bare `fn_ADDR` stubs (unnamed library code).
- has a dispatch table of all 4173 catalog functions. Calls through guest function pointers fault on the
  non-executable guest RAM and are resumed in the host function by a vectored handler.
- replaces the 11 named hardware functions in `src/hw.c`; 21 game C-library functions bind to the host CRT, with
  8 float math functions defined in `src/port_libm.c`.
- reserves guest RAM: one 16 MB section at 0x8c000000 and its 0x0c000000 mirror (/LARGEADDRESSAWARE, /BASE
  0x5a000000).
- reads the European Redump `.cue` (a `.gdi` works too) at run time with its own ISO 9660 reader. 1GUTH.BIN loads
  at 0x8c010000: 748444 bytes, sha256 identical to project.json `binary_sha256`.
- computes the fsca table at start-up: 0 of 65536 entries differ from state/fsca_table.bin. It sets FPSCR
  0x00040001 (DN, round toward zero) on MXCSR and the x87.

Run (`--seconds 10`, watchdog):
- Game_Main reaches 9 stubs in this order: Sys_Init, Lib_ManifestGetState, Lib_DisplayDriverEnum,
  Lib_DisplayModeEnum, Lib_DisplaySetFlagIfState2, syMalloc, pdVibMxIsReady, buExit, Km_GetTextureStatus.
- **The first stub that must really work: display mode selection.** Display_Init -> Display_SelectMode needs
  Lib_DisplayDriverEnum / Lib_DisplayModeEnum (engine display enumeration over Kamui). With them returning 0,
  Display_Init fails and Game_Main calls App_Exit(0).
- The exit path then hangs: App_Exit -> App_ConfirmQuit -> Game_Shutdown -> World_FreeAll -> Ghq_FreeScene ->
  Pvr_WaitRenderDone polls Km_GetTextureStatus forever (2.0e9 calls in 10 s). The watchdog's symbolized stack shows
  the chain (build/run/port_sym.log).

Next for the port: the platform layer starts with display init (the Kamui device/mode calls) and render
completion (Km_GetTextureStatus). Notes:
- Stubs return 0. Some must return "done" values for start-up to proceed.
- 64-bit stays at the end (phase G).

## 2026-10-15 00:50: batch 24 deployed (draft adoption gate, complete lean sandbox headers)

- **Deployed:** backup `DecompPipeline/backup/batch24-20261015-000323`; 14 files. Gate: 389 items, only the 8 known
  Spawn samples fail (41 min). Live tests: 165 OK.
- **Batch 23's post-deploy check found 64 lean failures.** `verify --lean` gave 2165/2229. The sandbox headers
  followed raw.c's uses only, so constants, enums, macros and string globals the designers added never reached the
  sandbox, and a parser bug lost the KMVERTEXBUFFDESC typedef. The full game.h and the audit were unaffected.
- **Fixes:**
  - **Sandbox selection** now includes everything the current readable file uses, plus header constants for
    values raw.c writes as literals.
  - **Parser:** a declaration's trailing comment that closes on a later line now stays one item.
  - **Side fixes:** a thread-safe value cache, and killed runners are now reaped.
  - **Result:** `verify --lean` on live TC gives **2229/2229**.
- **The draft adoption gate (core/draft_gate):** a passing draft is adopted only when it has at most 6 non-blank
  lines (config `readable_draft_max_lines`) and no literal (other than 0 or 1) whose value a header constant names.
  - On TC that is 152 adoptable drafts, down from 231. The spot-check showed the longer ones kept magic numbers,
    meaningless locals and unrolled code.
  - Other passing drafts become the agent's starting work.c.
- **Next candidate (not started):** a lean types.h is about 112 KB at the median (about 32k tokens), most of an
  attempt's cache reads. Shrink it before Haiku production on a new game.
- **Rule from the user:** 64-bit is done at the end of a project. The readable stage and the port stay 32-bit.
- **Also:** the TC native port is being implemented in another session.
