# Engine blockers notes (session engine-blockers), newest first

## 2026-10-15: the 7 engine blockers, tooling batch 29 (deployed)

Result: 5 now readable (8c07de6c, 8c07e4be, 8c07f4b8, 8c079c1e, 8c08d638); 8c0923e0 intent only (tier excluded); 1
blocked (8c077c30). ENGINE_BLOCKERS.md has the table. Tooling: C:/Projects/DecompPipeline/STAGE_REPORT_batch29.md.

**Done on live TC (per-function mechanisms, no tooling change needed):**
- **8c07de6c readable.** Root cause: g_floatMax (0x8c0a0ee4, read-only FLT_MAX, never written) was random in the
  vectors. That gave impossible states, such as infinity vs NaN in one store. Fix:
  - oracle/hints/8c07de6c.txt: `genrange 0x8c0a0ee4 0x7f7fffff 0x7f7fffff`;
  - re-prepared 48+48, matched C 96/96;
  - `refine.py adopt`: attempt-03 adopted (all three old attempts pass on the new harness).
- **8c07e4be readable.** Root cause of the hidden-only failure (vector 54): frame-slot reuse.
  - The original's `closest` buffer (sp+0x80, passed to Lib_ClosestPointOnSegment) is the slot that held `axis`.
  - The mocked callee writes nothing, so when an edge is nearer the original copies axis into out->point. The
    readable's zeroed local cannot match.
  - The out-pointer judge keeps the readable's bytes where the original wrote before the call (by design).
  - Fix: state/vectors.json `"8c07e4be": 192` (hidden set unchanged). The old readable now fails dev vectors 51, 75
    and 89, so the agent can see the failure. Matched C 240/240. Haiku readable redo: attempt 4 failed 8/240, attempt 5 passes 240/240;
    status readable.

**Tooling (batch 29; gate PASS, deployed 21:59:30, backup backup/batch29-20261015-215930):**
- mova annotation in the Haiku sandbox asm (fixes the 8c07f4b8 class: 1834 TC mova lines);
- the rescue pass checks stores at the store and repairs the base's source (8c079c1e, plus Spawn 10);
- TcCatalog treats `or` like `add` (8c0923e0 becomes hardware/excluded; the scan finds no other function).
- target.json `locked_scripts` gains TcProvenance, TcSaves and TcText. A staged prepare compiles that list alone; the
  last two were already missing on live (used by TcFlow and TcOracle). A new test checks the list is closed.
- Batch 28 (deployed 20:10) was merged into the stage first: 249 tests OK.
- Gate (`--projects all --sample 15 --catalog`): 395 items, 8 unexpected, all of them the known 8 Spawn items.
- Live after deploy: 249 tests OK, store-fault fixtures tc and sp FAIL 96/96 as intended.

**Post-deploy on live TC (under ghidra-heavy, 22:20..22:31):**
- `decomp.py catalog` (backups state/*.before-batch29-20261015-222023.*). 8c0923e0 gets hw_refs 1, so its tier is
  excluded. Five out-of-scope library functions also get hw_refs 1 (8c0b4d78, 8c0bdb94, 8c0bddf2, 8c0be046,
  8c0be2d8), four of which already had sys_ops; none are in the ledger. Code ranges and bodies are unchanged.
- 8c07f4b8: requeued and investigated. Re-prepared 48+48 (8/8 blocks); the sandbox asm shows the pool word. Matched
  on attempt 1 (48/48 + 48/48, `0.0001f`); readable on attempt 1.
- 8c079c1e: requeued and investigated. Prepared 48+48 (33/33 blocks); matched on attempt 1; readable on attempt 1.

- 8c08d638 (22:33): re-prepared with the batch 28 oracle (TcCalls repairs random call targets read from the inputs;
  tooling-b28's tip): 48+48, 69 repairs. Matched C 96/96. Lib_MovieStop is already `s32` in game.h. Haiku readable
  redo passed on attempt 1; `refine.py check` PASS 96/96. Harness backup in the session scratchpad.

**Blocked:**
- **8c077c30.** A modal loop that clears bit 0x400 and waits for a callee to set it. Mocked callees write no memory.

**Requests for engine-design** (readable/names is theirs; the Lib_MovieStop prototype is already s32 in game.h, so only
the names `raw_ret` entries may be left to check):
- 8c08d48c Lib_MovieStop: `"raw_ret": "s32"`, proto `s32 Lib_MovieStop(LibMoviePlayer *player)`. It returns the new
  state 2012 in r0, and Lib_MovieCommand (8c08d638) tail-calls it and returns that value. Check with tooling-b28,
  which owns 8c08d48c.
- 8c08d540 Lib_MovieClose: the same case. It ends by storing 0x7dd (CLOSED) through r0, and Lib_MovieCommand
  tail-calls it. No current vector reaches it last, so nothing fails yet.
