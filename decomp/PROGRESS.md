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
