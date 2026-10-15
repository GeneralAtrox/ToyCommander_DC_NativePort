# Readable-stage system design brief

Every game function first gets a *raw* C version that the checker has matched: `matched/<addr>.c`. It uses the raw
runtime API (`rd32(0x8c0c78a0)`, `tc_call(0x8c04eed8, &args)`) and passes the behaviour check. The readable stage
rewrites it as normal C (structs, pointers, named globals, calls by name). Haiku does each rewrite, and the same
checker re-verifies it (`readable/src/<addr>.c`).

Haiku can only write good readable C if the **design** exists first: the types, struct layouts, function names and
prototypes, and named globals of a system. You produce that design for one system, apply it with Haiku, fix the
design where Haiku fails, and re-verify.

## What you own (write only these)

- `readable/include/sys/<sNN>.h`: the system's structs, enums, typedefs and `#define` constants. The file already
  exists as a stub and is included by `types.h` in a fixed order. **Do not edit `types.h`.** Shared value types
  (Vec2, UvRect, ColorRgbF) are in `sys/common.h`. Do not edit it: ask for additions in your request file.
- `readable/names/SNN.json`: the system's names registry. The file may already exist with a few entries; extend it.
  Format:
  ```json
  {"functions": {"8c055094": {"proto": "void Color_UnpackRgb(u32 rgb, ColorRgbF *out)"}},
   "globals":   {"8c0fc4dc": {"decl": "PvrPolyHeader g_pvrHeaders[16]"}}}
  ```
  Name only functions that belong to your system (`state/systems.json`), and the globals your system owns (mostly
  used by your system). A global used by many systems: name it if you are sure what it is, otherwise list it in
  your request file.
- `readable/requests/SNN.md` (create it if needed): types to move to common.h, names you need from other systems,
  open questions.

Never edit DecompPipeline code, other systems' files, `matched/`, `harness/`, `state/` or `readable/src/`. Haiku
writes the readable C, not you.

## Inputs

- `state/systems.json`: the system's functions (`id`, `functions`, `hint`). `state/ledger.json`: which are `matched`.
- `matched/<addr>.c`: the raw C (matched functions only). `packets/<addr>/asm.txt` and `ghidra.c`: the
  disassembly and Ghidra's pseudo-C (every function, matched or not). `harness/<addr>/meta.json`: the raw
  signature, callees, globals.
- `readable/include/sys/s18_sprite.h` and `readable/names/S18.json`: a finished example. `readable/src/8c0661f4.c`
  shows what Haiku writes from it.
- `python C:/Projects/DecompPipeline/refine.py --project C:/Projects/DreamCast/ToyCommander/decomp coverage SNN`: which
  functions, callees and globals still have no name.

## Rules for the design

- A prototype's parameter and return types must keep the raw signature's register class: 32-bit integer or
  pointer, `f32`, `s8/u8`, `s16/u16`. A raw `u32` parameter may become a pointer (`Ship *ship`) or an enum. Structs
  are never passed or returned by value.
- Names: functions `System_VerbNoun` (e.g. `Sprite_DrawQuad`, `Mem_FreeAligned`); globals `g_camelCase`; types
  `CamelCase`; constants `UPPER_CASE`. Prefer names that say what the code does. Do not invent game lore.
- Struct layouts must be exact: every field at the offset the code uses, with `u8 unknown_XX[0xN]` padding for
  unknown gaps (XX = hex offset). Add a size comment when the size is known (an array stride, an allocation).
  A struct only partly known is fine: declare what is used.
- A global that is read-only data in the image is `const`. Arrays get their element count when the code shows it.
- A literal-pool constant (a float or integer next to the function's code) is not a global: leave it unnamed.
  Haiku writes it as a literal.
- Another system's struct, before that system is designed: use it by pointer with a struct tag
  (`struct Toy *toy`), declared with `struct Toy;` in your header, or `void *` when unknown.
- Headers stay under 400 lines. Comments are short and say what something is or does.
- Library functions (address ≥ 0x8c068000: SDK, C runtime, CRI) belong to the SDK designer (`names/SDK.json`,
  `sys/sdk.h`). If one you need has no name yet, list it in your request file; do not name it yourself.
- Stack arguments (a callee's 5th+ integer or 9th+ float argument) are compared at calls (`sN` = the word at
  @(4N,r15)). A prototype with stack parameters must keep them in order. Fill gaps with unused parameters
  (`u32 unused_r7`) so each stack parameter lands at its offset.
- Shared math types `Vec3`, `Mat3`, `Quat`, `Transform` are in `sys/common.h`.

## Headers: one owner per name

- **After every edit** of a header (`readable/include/...`) or a names file (`readable/names/*.json`), run
  `python C:/Projects/DecompPipeline/refine.py --project C:/Projects/DreamCast/ToyCommander/decomp header`.
  It writes game.h and checks that no name is defined twice under `readable/include`. It also builds game.h at
  /W4 /WX. It must end with `headers OK`. Fix every `HEADER PROBLEM` line before you do anything else.
- **Never define a name that another header owns.** That covers macros, typedefs, struct, union and enum tags,
  enum constants, and globals, and registry names too (game.h declares them). An identical copy also fails. To get
  another system's name changed or moved, for example into `common.h`, ask in your request file. A forward
  declaration (`struct Toy;`) is fine.
- **Why it matters.** Readable runs build against a validated snapshot of the headers. While the live headers fail,
  runs wait up to 15 minutes and then fall back to the last good snapshot, which lacks your newest names.

## Process

1. Read the raw C of all matched functions of the system (and ghidra.c for unmatched ones, for types). Work out
   the data structures, then name the functions and globals.
2. Write the header and names file. Check the registry builds: `refine.py ... header` must end with
   `headers OK`.
3. Apply with Haiku: `timeout 3000 python C:/Projects/DecompPipeline/refine.py --project C:/Projects/DreamCast/ToyCommander/decomp run SNN --workers 2 --attempts 2`.
   Read the `==` lines. For each failure, read its note in `state/readable.json` and the agent's last message
   (`[addr] says:` lines in the output). Most failures are design gaps: a missing name, a wrong field type, a wrong
   prototype. Fix the design, then retry only those: `run ADDR1 ADDR2 ... --redo --attempts 2`.
4. Spot-check 3 or 4 results in `readable/src/` for quality (named fields, no magic offsets, clear control flow).
   If Haiku keeps writing offsets, a struct is missing fields.
5. Finish with `refine.py ... verify SNN`: every readable file of the system must pass. If you renamed or changed
   anything already used by other systems' readable files, also run `verify` with no system and report every
   STALE line.

Bound every command with `timeout` (the CLI runs can take up to 50 minutes for a big system). Do not run more
than `--workers 2`.

## Report back

Counts (matched / readable / failed), the types you designed (one line each), failures you could not fix and
why, the entries of your request file, and anything surprising.
