# Toy Commander leftovers: audit and fix plan (2026-10-11)

All 1,812 eligible functions have been tried: 1,728 matched, **84 unmatched**. The audit groups the 84 by what
actually blocks them, and asks whether a tool fix (Ghidra prep, oracle, checker, brief) lets Haiku retry.
Opus is not used on any function here.

## Summary

| # | Fix | Kind | Functions | Token cost |
|---|---|---|---|---|
| 1 | Re-run Ghidra preparation (timeouts) | infrastructure | 8 | none until Haiku runs |
| 2 | Signature inputs from dataflow (float args, r0–r3 inputs, odd returns) | checker | 17 | Haiku retries only |
| 3 | Oracle input generator (RAM pointers, code-range exclusion, denormal flush, PR-redirect tails) | oracle | 20 | Haiku retries only |
| 4 | Plain Haiku retry (real translation mistakes, more dev vectors for hidden-only) | retry | 12 | Haiku retries only |
| 5 | FPU bank and pair mode (frchg / fschg / XMTRX) | checker, large | 25 | Haiku retries only |
| 6 | Singles: fmac rounding, entry r15 in the brief, decompile fallback | mixed | 3 | Haiku retries only |

The groups add up to 85 because 8c061eac is counted in both #3 (PR-redirect tail) and #5 (frchg). It needs
both fixes.

## 1. Ghidra timeouts (8, error)

8c01ad3a, 8c038b7e, 8c039990, 8c049f1c, 8c04af62, 8c0505de, 8c050fe8, 8c0585fc.

- Most are tiny (13–76 instructions), so this is load and contention (8 workers plus Ghidra slots), not
  complexity. 8c01ad3a and 8c038b7e have timed out twice.
- Fix: re-run preparation alone with the machine idle and a longer timeout. Preparation costs no tokens.
  If one still times out, read its slot log for the script that hangs.

## 2. Signature inputs from dataflow (17)

The function signature comes from Ghidra's decompiler. It misses register inputs that the code reads before
writing, so the C cannot see the input at all. Haiku's C can be right and still fail.

**Float arguments missing (6, failed).**
- 8c063578: the signature is `void(void)`, but the code copies `fr4` into fr12..14. Haiku's C is correct but
  reads fr4 through `sh4_fr(4)`, which only covers fr12..15 and returns 0.
- 8c063614: Haiku had to hard-code `fr4 = 1.0f`.
- Same for 8c063580 and 8c0635e0.
- 8c025b54 and 8c036434 pass their own entry fr4/fr8 on to callees and get 0.
- Fix: TcPrepare adds fr4..fr11 (and r4..r7) read-before-write as parameters.
- Regression: re-judge matched functions whose signature changes.

**Non-standard ABI (11, skipped "unsupported").**
- Inputs in r0–r3 at entry: 8c055038, 8c061630, 8c061698 (r0); 8c067d18, 8c067e88, 8c067f46 (two
  registers); 8c067c64, 8c067dc0 (three registers).
- Return value in r11 or r12: 8c04b266, 8c06694c.
- 64-bit return in r0:r1: 8c067c2c.
- Most sit at 8c067c..8c067f, which looks like hand-written library helpers with private conventions.
- Fix: allow parameter storage r0–r3, any return register, and a u64 return in r0:r1, in the harness and
  runtime.

## 3. Oracle input generator (20)

The oracle runs the original on random inputs and keeps the valid runs. These functions are fine; the random
inputs are not.

**"write outside RAM" / "fault: read X" (8, skipped).**
- 8c058360, 8c058382, 8c0583a6, 8c0583d2, 8c058402, 8c058562, 8c022f18, 8c023030.
- Pointer parameters get random values, so almost every run writes outside RAM.
- Fix: seed pointer-like parameters (and pointers loaded through them) into a scratch RAM window.

**Float underflow (2, skipped).**
- 8c054830, 8c054adc: the oracle treats underflow below the smallest subnormal as an invalid run.
- The SH-4 runs with denormals flushed to zero (FPSCR.DN), so model the flush instead of rejecting the run.

**More than 4096 calls (3, skipped).**
- 8c061aac and 8c061eac load PR with a continuation address (`lds r0,PR`), then `bra` to a callee, so the
  callee "returns" somewhere else. The mocked callee returns to PR, which loops.
- Fix: model PR-redirected tail calls (the callee returns to the loaded PR).
- 8c023224 (`add #-0x74,r15; addv r7,r15; bsr`) looks like data seeded as code. Check it before spending
  anything, and prune it if so.

**R8 "read machine code" (7, failed, parked).**
- 8c01c0e8, 8c01e97c, 8c01f144, 8c0200a2, 8c021010, 8c049500, 8c0592c0.
- A random pointer leads both the original and the C to read the code area. The checker only flags the C.
- Fix in the generator: keep pointer inputs out of the code range. Do not loosen R8.

## 4. Plain Haiku retry (12)

No tool fault found. These are real translation mismatches or edge cases.

- **Hidden-set only (6):** 8c01343c, 8c01ca2c, 8c02140c, 8c02c4c8, 8c03a06c, 8c03b266. They fail 1–2 hidden
  vectors, so the dev set never shows Haiku the edge case. Fix: regenerate with more dev vectors (e.g. 96)
  so the edge case shows up in dev. The hidden check is unchanged.
- **Memory mismatches (4):** 8c0164e4, 8c03a2f6, 8c063c10, 8c034ae0 (1,078 instructions).
- **Call argument (1):** 8c04c85c.
- **Build/lint (1):** 8c06419c (1,219 instructions, best was 2 failing vectors).
- Fix: one more Haiku run each, starting from its best previous work.c (the job already does this). Run them
  after fixes 2 and 3 so one restart covers everything.

## 5. FPU bank and pair mode (25), the largest single cluster

All of them sit in 8c0613b8..8c061e54, a hand-written vector and matrix library that switches FPU register
banks (`frchg`) and pair mode (`fschg`).

- Skipped as "float pair/bank mode switch" (14): 8c0613cc, 8c0613f4, 8c061498, 8c061ba4, 8c061be4, 8c061bec,
  8c061c00, 8c061c18, 8c061c58, 8c061c68, 8c061c88, 8c061d88, 8c061db0, 8c061e54.
- Failed on XMTRX (10, parked): 8c0613b8, 8c06147c, 8c0614c0, 8c0615e0, 8c06161c, 8c061a48, 8c061a60,
  8c061a7c, 8c061ae0, 8c061b14.
- Plus 8c061eac (frchg; listed under 3).
- Fix: model FPSCR.FR and SZ as runtime state. Make the back bank (xf0..xf15, XMTRX) a first-class input and
  output on both sides. Support 64-bit `fmov` pair moves. Give Haiku `sh4_xf` / `sh4_set_xf` and an
  `sh4_frchg` helper.
- This is the biggest checker change. Do it last, as its own batch.
- If this library is SDK code shared with Spawn, the work also pays off there through the import step.

## 6. Singles (3)

- **8c01ac9a (fmac rounding):** differs by 1 ulp. The emulator rounds twice; real SH-4 `fmac` may round once.
  Settle it against a reference (Flycast's interpreter models it) before changing the checker.
- **8c049bfc:** the C cannot know r15 = 0x8cffe000 at entry. Brief change: state it in TASK.md/context.md.
- **8c05af04 (399 instructions):** the Ghidra decompiler fails ("Forced merge caused intersection"). Fix: an
  asm-only packet with a signature from dataflow (fix 2). Haiku translates from the asm.

## Spawn has the same blockers (audit run the same day)

Spawn has only partly run (main 464 not started, overlays 1,002 not started). Of the functions tried so far,
about 150 are blocked, and roughly 9 in 10 fall into the same groups as Toy Commander:

| Blocker | Spawn main | Spawn overlays | GEND | Fix |
|---|---|---|---|---|
| R8 code read (alone or with others) | 27 | 7 | 2 | 3 |
| Oracle could not produce vectors / invalid access | 23 | 18 | 1 | 3 |
| Register inputs at entry, odd returns | 16 | 11 | 6 | 2 |
| FPU bank/pair mode, XMTRX | 16 | 0 | 0 | 5 |
| Call argument | 4 | 0 | 0 | 2 (probably) |
| Ghidra timeout | 2 | 0 | 1 | 1 |
| Hidden-set only | 1 | 3 | 2 | 4 |
| Executes code outside its body (new) | 0 | 9 | 0 | Spawn-only, see below |

- "Executes code outside its body" is the overlay case: code jumping into another overlay or the main
  binary. It needs cross-module calls, not any of the fixes above.
- As the remaining 1,466 Spawn functions run, these groups grow at about the same rate. Fixing them once
  before Spawn's bulk run saves the retries.

## Order of work

1. Re-run the 8 Ghidra preparations (no tokens).
2. Checker batch 4 = fixes 2, 3 and the brief note in 6. Then:
   - run the regression and the broken control;
   - restart;
   - requeue the affected functions plus group 4.
3. Checker batch 5 = the FPU bank and pair mode cluster (25), as its own batch.
4. fmac: decide from a reference, then change the checker or record it as unsupported.

Every fix is to the tools, never to a check's strictness. Each batch follows the usual rule: regression plus
broken control before restarting, then requeue by verdict detail.
