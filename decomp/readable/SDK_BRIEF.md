# Readable stage: SDK library names and types

Read `readable/DESIGN_BRIEF.md` first. It is the brief for one game system; this one uses the same rules with
these differences.

Toy Commander's game code (0x8c010000–0x8c068000) calls 262 functions in the libraries linked after it: the SHC
C runtime, the Katana SDK (Shinobi: sy*/pd*/gd*/bu*, the Ninja/Kamui graphics library, sound), CRI ADX/Sofdec and
others. These functions are not decompiled. The game's readable C calls them by name, and the port will replace
them with a platform layer. So they need **names, prototypes and types** that say what they are. The same names
then carry over, by byte match, to Spawn, which links many of the same libraries.

## What you own (write only these)

- `readable/include/sys/sdk.h` (stub exists; `types.h` includes it right after `common.h`): library structs,
  enums, typedefs and constants used through these functions' parameters, for example the peripheral state a
  `pdGetPeripheral`-style function returns, file handles, VMU/backup state. Only what the calls need. Under 400
  lines; if it grows past that, split it into `sys/sdk_<lib>.h` files included from `sdk.h`.
- `readable/names/SDK.json`: `functions` for the library functions (any address ≥ 0x8c068000), `globals` for
  library globals the game uses directly (only when you are sure).
- `readable/requests/SDK.md`: open questions, functions you could not identify, variadic functions (below).

## Inputs

- `readable/sdk/export/<addr>/asm.txt` and `ghidra.c`: the 262 called library functions.
- More library functions (callees of those, for identification): `timeout 900 python
  C:/Projects/DecompPipeline/decomp.py --project C:/Projects/DreamCast/ToyCommander/decomp export
  C:/Projects/DreamCast/ToyCommander/decomp/readable/sdk/export ADDR ...`. Run it **one at a time**, never in parallel (it
  rebuilds one private copy of the Ghidra project each run); batch many addresses into one run.
- `state/graph.tsv`: `addr<TAB>calls<TAB>fptrs<TAB>globals<TAB>strings` for every function (strings help:
  library error messages and version strings name the library and often the function).
- `harness/<addr>/meta.json` of the game functions: each `callees` entry lists the argument registers (`regs`)
  the judge compares when the game calls that library function. `matched/<addr>.c`: how the game uses the
  results.
- The Katana SDK's public API (Shinobi, Kamui, Ninja, gdFs, peripheral, backup/VMU, sound, ADX/Sofdec), from
  what you know.

## Naming

- A function you can identify with evidence (behaviour, strings, call structure, how the game uses it) gets its
  real SDK/library name and an SDK-style prototype: `gdFsOpen`, `pdGetPeripheral`, `syMalloc`, `memcpy`,
  `njSinCos`. The SHC runtime's helpers get their C-library names when they are C-library functions (`memset`,
  `strcpy`, `sprintf`).
- A function you cannot identify gets a descriptive name with the library prefix you can establish (`Sy_`,
  `Pd_`, `Gd_`, `Km_`, `Nj_`, `Snd_`, `Adx_`), or `Lib_` when even that is unknown: `Lib_FreeBlock`. Never
  invent an SDK name you are not sure of: a wrong real-looking name is worse than a descriptive one. Write your
  confidence for each real name in the report.
- Type names follow the SDK where you know them (`PDS_PERIPHERAL`, `GDFS`); otherwise CamelCase.

## Prototypes

- Same register-class rules as the design brief. The prototype's parameters must cover every register listed
  in `regs` for that callee in **every** game function's `meta.json` (the judge compares them). Extra parameters
  are fine when the library code really reads them.
- `parse_proto` does not accept `...`. For a variadic function (printf-style, reading the stack through a
  pointer), write the fixed part only, and list it in your request file.
- Check before you finish: a short script (in your own scratch folder, not the workspace) that, for every SDK.json
  function, collects the `regs` of all `meta.json` callee entries for its address and checks they are a subset of
  the prototype's argument storage (r4..r7 for integers/pointers, fr4..fr11 for f32, in order). Then run
  `timeout 300 python C:/Projects/DecompPipeline/refine.py --project C:/Projects/DreamCast/ToyCommander/decomp header`.
  It must print the counts without an error. Also run `timeout 3000 python C:/Projects/DecompPipeline/refine.py
  --project C:/Projects/DreamCast/ToyCommander/decomp verify`. Every readable file must still pass; report any STALE.

You do not run Haiku: no library function is rewritten. Game-system designers run Haiku later, against your names.

## Report back

Counts (named with a real name / descriptive / not named), the libraries you identified (address ranges), the
types you designed (one line each), your confidence notes, and the request file's entries.
