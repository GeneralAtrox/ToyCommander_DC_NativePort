# Engine blockers (313 engine functions, project.json `extra_functions`)

Updated 2026-10-15 by the engine-blockers session. Tooling batch 29 was deployed at 21:59; see
C:/Projects/DecompPipeline/STAGE_REPORT_batch29.md. Details are in progress/notes_engine-blockers.md.

This list covers the 7 engine functions that were not matched or not readable for reasons other than pointers-as-data.
- **Now readable:** 5 (8c07de6c, 8c07e4be, 8c07f4b8, 8c079c1e, 8c08d638).
- **Intent only (hardware):** 1 (8c0923e0).
- **Blocked:** 1, with the blocker below (8c077c30).

| Address | Was | Root cause | Status |
|---|---|---|---|
| 8c07de6c | not readable | g_floatMax (0x8c0a0ee4, read-only FLT_MAX) was random in the vectors, which made impossible states (infinity vs NaN in one store). | **Readable.** Oracle hint `genrange 0x8c0a0ee4 0x7f7fffff 0x7f7fffff`; re-prepared 48+48; matched 96/96; attempt-03 adopted. |
| 8c07e4be | not readable | Frame-slot reuse. The original's `closest` buffer is axis's stack slot. The mocked Lib_ClosestPointOnSegment writes nothing, so the original copies axis into out->point. Only hidden vector 54 showed it. | **Readable.** state/vectors.json `192` dev vectors (hidden set unchanged); matched 240/240; Haiku readable attempt 5 passes 240/240. |
| 8c07f4b8 | failed (hidden 47/48) | A `mova` literal (f32 0.0001 at 0x8c07f658) was not annotated in asm.txt, so all three attempts guessed 1e-5. Class: 1834 `mova` lines in 287 TC functions. | **Readable.** Batch 29 item 1 (mova words in the sandbox asm). Requeued: matched on attempt 1 (48/48 + 48/48, uses 0.0001f); readable on attempt 1. |
| 8c079c1e | skipped (oracle) | Stores through a base a mocked callee returned as 0. The rescue pass spent all 12 repairs on popped stack words. Class: TC 1, Spawn 10. | **Readable.** Batch 29 item 2 (store-fault provenance in the rescue pass). Prepared 48+48, 33/33 blocks; matched on attempt 1; readable on attempt 1. |
| 8c0923e0 | skipped (oracle) | `Lib_ScreenReadPixel`: reads VRAM at `0xa5000000 \| offset`. The catalog dropped the base on `or`, so it was never tier "excluded". | **Intent only.** Batch 29 item 3 (catalog `or` like `add`). Live catalog re-run at 22:20: tier excluded. Intent note in HARDWARE_FUNCTIONS.md. |
| 8c077c30 | skipped (oracle) | A modal loop. It clears bit 0x400 of `obj->flags` (mask 0xfffffbff) and loops until a callee sets it again; its wait loops on 0x8c0fc48c do the same. Mocked callees write no memory, so every vector passes 4096 calls. | **Blocked.** Needs a callee side-effect model in both the oracle and the runner, or a judge for truncated runs. Spawn has the same shape (main 3, ovl 7, gend 1). |
| 8c08d638 | not readable | `Lib_MovieCommand`. Vector 61 called a random far target read from the inputs (pointers-as-data). Vector 73 tail-calls Lib_MovieStop (8c08d48c), whose r0 at return is 0x7dc (STOPPED). | **Readable.** Re-prepared at 22:33 with the batch 28 oracle (TcCalls repairs input call targets): 48+48, 69 repairs; matched C 96/96. Lib_MovieStop now has an s32 prototype in game.h. Haiku readable redo passed on attempt 1, 96/96. |

## Duck movie library (FMV), 2026-10-17: a tooling-gap class
The FMV round put the Duck TrueMotion 2X library into scope: 130 functions, which are 126 catalogued plus 4 table targets
added through data_funcs --add. Of these, 13 are TM2X block handlers that the decoder (8c09b080/8c09b164) dispatches
through the function table at **0x8c0a3cec-0x8c0a3d18** (plus 0x8c0a3cdc/0x8c0a3ce0). The call graph does not see them.

- **Class:** the oracle's vector generation times out on these handlers. Their loop counts come from their inputs (the
  decoder's register context), so random inputs run up to the step limit. 8c09d820 was SKIPPED with "oracle: vector generation did not finish in time
  (dev 18 of 384 tried valid, hidden 3 of 78; step limit x131: a loop count from the inputs?)". The overtime rescue
  made dev 33 of 384, hidden 0 of 2. With one Ghidra slot, that one function held the slot for 14 minutes.
- **Addresses:**
  - skipped: 8c09d820;
  - same class, not a table handler: 8c09ce6c, SKIPPED at 14:59 with "step limit x136: a loop count from the
    inputs?" (dev 42 of 226 valid);
  - same class: 8c09cf44, SKIPPED with "step limit x146" (dev 12 of 254 valid);
  - held back: 8c09d008, 8c09d080, 8c09d0f4, 8c09d1bc, 8c09d288, 8c09d3d4, 8c09d474, 8c09d55c, 8c09d660, 8c09d738, 8c09d888, 8c09d9dc.
- **Held back from the raw round:** the 13 handlers and 8c09ce6c are not served now. PS2's fix (r14-live 7983d01:
  a `dt` counter wraps to 2^32 when the input count is 0) works in the oracle's overtime rescue, which a low
  ghidra_timeout_s would cut off. They are re-served after the r14 landing and TC's re-stamp, at the normal 900 s.
- **Real fix:** PS2's r14 change above. Seeding the handlers' inputs from the decoder's real call sites is the fallback if
  it falls short. Phase D needs these handlers for FMV playback, so they must not
  stay skipped.
- **Another class in the same decoder core (raw round, 4 functions):** the oracle could not make 16 valid vectors per
  set, and the faults were mostly "read machine code at X (R8)": 8c09acc4 (x768), 8c09ae88 (x766), 8c09af40 (x768).
  8c09b164, the table dispatcher, faulted differently: "read X" x661, hardware register x10, "more than 4096 calls" x61,
  write outside RAM x8. These decoder setup routines most likely read the table or code-region constants as data
  through input-derived pointers. They need a look after the r14 landing, together with the handlers.
- **Raw round result (2026-10-17 16:24, TC 8f5ff7e):** 111 of 130 matched; 7 skipped (above); 12 held back (10 never
  started, plus 8c09d080 and 8c09d888, which were stopped).
- **Retry of the 7 on r14 tooling (2026-10-18 02:17-03:25, DP a06efc3, run alone on TC):**
  - The dt-wrap fix worked: 8c09d820 matched on attempt 1, and 8c09ce6c matched on attempt 3.
  - **8c09cf44: a new class, the store-queue model.** The harness now builds (48+48 valid vectors, all 11 blocks hit),
    but attempts 1-4 FAILed and attempt 5 was stopped to free TC for phase D. Attempt 4 had 3 of 48 dev and 2 of 48
    hidden vectors differing. Its note: "loads from the store-queue block that `pref @r14` sent (stale-word model) give
    wrong values". Example: vector 27 (r14=0xe2c00580) expects 8c000000 at 0x8cc00590 and gets 8cc800c0. The C cannot
    express what the oracle's SQ model does to memory read back after the `pref`. This is Part B's store-queue scope
    (TcSq); requeue it after that model is settled.
  - **Decoder core 8c09acc4, 8c09ae88, 8c09af40: still skipped,** with the same "read machine code at X (R8)" faults
    (x768/x766/x768). The examples fault at 8c0b0288, 8c0b0440 and 8c0b8440, which lie inside code ranges
    (8c0b0280-8c0b028c, 8c0b041c-8c0b0546, 8c0b83a8-8c0b8496) reached through input-derived pointers. r14 does not
    cover this class: the oracle needs those decoder tables treated as readable data, or inputs seeded from the real
    call sites.
  - **Dispatcher 8c09b164: still skipped,** with the same mixed faults (read X x661, hardware register x10, more than
    4096 calls x61, write outside RAM x8).
  - Still held back: the 12 handlers in the list above (8c09d008 ... 8c09d9dc). They should now pass the dt-wrap
    class like 8c09d820.
