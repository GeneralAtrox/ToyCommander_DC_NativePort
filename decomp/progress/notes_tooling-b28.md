# Tooling batch 28: progress notes (newest first; the coordinating session merges these into PROGRESS.md)

## 2026-10-15 22:25: batch 28 done on TC: 76 harnesses re-prepared, 8c08d48c and 8c06dc28 readable

- **Re-prepared 76 live TC harnesses:** the affected list minus 8c08d638 (engine-blockers) and 8c0633cc (left on its
  current, passing harness).
  - 0 prepare errors and 0 matched raw C failing; far and low call targets 0 in all 76.
  - `refine.py verify --adopt` on their readable files: 76/76 pass.
  - Live harness backups: DecompPipeline_stage/.work/b28/post/live_before.
- **8c08d48c is readable:** `refine.py adopt` took attempt-06. 8c06dc28 took attempt-03 earlier. No Haiku was used.
- **R8 8c01c0e8 and 8c01e97c:** pass, matched and readable, on the new harnesses.
- **Batch 29 deployed after batch 28** (21:59) and kept its changes.
- **Coordinator:** the full TC re-stamp (`tools/reprepare_stale.py --stamps`, repeated `--max 100` runs) is still
  needed before the next final audit, because every harness stamp is stale after the Java change.

## 2026-10-15 20:20: batch 28 deployed to live; 8c06dc28 readable; TC re-prepare waiting for ghidra-heavy

- **Deployed** at 20:10. Backup: DecompPipeline/backup/batch28-20261015-201053. Live tests: test_tooling 240/240,
  and the 4 new or updated fixtures give 8 items, 0 unexpected.
  - Gate PASS, run on stage: 393 items, only the 8 known Spawn failures.
  - Report: DecompPipeline/STAGE_REPORT_batch28.md.
- **Item 1 fix (generic, target-level), two parts:**
  - Oracle (TcCalls.java): a mocked call to a target outside guest RAM that is no constant of the body is an invalid
    vector. The word holding it becomes a fresh chunk pointer; NULL is kept.
  - Readable runtime (`rd_set_self`): the function under test's own host address is reported as its guest address.
- **8c06dc28 is readable.** `refine.py adopt` took attempt-03, which passes on live.
- **Pilot (77 affected TC functions on a copy):**
  - far and low call targets went to 0 everywhere; 76/77 matched C pass;
  - blocks hit went from 971 to 921, from random-sequence shift after a repaired vector (8c06419c: 84 to 41).
- **Every harness's oracle stamp is now stale** (Java change). TC needs `tools/reprepare_stale.py --stamps`, about
  3.5 min per 100, before the next final audit. Spawn needs it when its audit runs.
- **Gate fixture drift fixed:** the 18:01 `raw_ret` overrides (8c0268a2, 8c05cc40: void to u32) broke 2 readable-src
  fixtures; they now return the callee's value.
- **Left out of my re-prepare:**
  - 8c08d638: engine-blockers' function; its new harness repairs the far targets.
  - 8c0633cc: its new harness gets one invalid vector with an odd pointer (r4 = 0x8ca99097) and a NaN, so an unaligned
    f32 store defeats the NaN-tolerant compare. It fails 1/96, which is unfixable for an agent. It stays on its
    current, passing harness until the follow-up (fault unaligned accesses in the oracle).
- **Follow-ups:**
  - unaligned-pointer vectors (above);
  - the watcher's staged copy lacks TcText, TcCont and TcSaves (not in target.json locked_scripts);
  - pre-existing R3 lint on readable 8c097534 and 8c09774c (raw names: run sync-names or verify);
  - prepare of 8c04af62 takes more than 585 s, on live too.

## 2026-10-15 18:40: batch 28 staging; item 2 already done; pilot running

- **Item 2 (fr12..fr14 as a vector accumulator) was already done.** Batch 2c, deployed 2026-10-11 09:09
  (progress/2026-10-11-part1.md, the 09:40 entry), made fr12..fr15 runtime state: random at entry (line H),
  compared at exit (FH) and at calls of functions that read them, `sh4_fr`/`sh4_set_fr` from C. The skipped functions
  were requeued then. Today 66 TC harnesses use it: 65 are readable and the 66th is engine-blocker 8c07f4b8.
  No TC function is skipped for it (ledger: 2539 matched, 3 skipped and 1 failed, all four the engine blockers).
  The "Batch-2 candidates" bullet in PROGRESS.md is out of date and can be removed.
- **Item 1 scan (TC and Spawn, before any fix):**
  - Call targets the original's runs reached that are outside guest RAM and not a callee constant:
    - TC: 86 functions (78 with targets at or above 0x10000, 1594 vectors);
    - Spawn: main 30, ovl 100, gend 31, SST overlays 38 (sstex01..06 3 each, sstma01 8, 05 1, 07 7, 08 3, 09 4).
  - In the 32-bit readable runner, such a value can be live host code (system DLLs sit near 0x75xxxxxx-0x77xxxxxx,
    and their bases change with every boot). The readable function then runs it natively and crashes: 8c08d48c
    (0x76386e41) and 8c01e97c (0x75edf1fa, 8 attempts). Readable files that pass today can fail after a reboot.
  - Functions that load their own entry address as a value: TC 1 (8c06dc28), Spawn 0.
- **R8 (8c01c0e8, 8c01e97c): resolved before this batch.** TcOracle now treats a read of machine code as a fault
  and repairs the pointer. Both functions are readable, and both pass on the batch 28 harness (pilot).
