# Engine designer brief (systems S34..S60)

Read `readable/DESIGN_BRIEF.md` first. Everything in it applies, except the points below.

The engine is the studio's library code linked between SDK code at 0x8c068000+. Its 313 functions are listed in
project.json `extra_functions`, and `state/systems.json` puts them in 27 systems, S34..S60. All 313 have matched
raw C in `matched/<addr>.c`, except the 4 in `ENGINE_BLOCKERS.md` (use `packets/<addr>/ghidra.c` for those).

## Where the engine's names and types go

- **Functions:** an engine function is named in its system's `readable/names/SNN.json`, never in `SDK.json`.
  The "library functions belong to the SDK designer" rule does not apply to S34..S60.
  - The 136 `Lib_*` names SDK.json used to hold were moved, unchanged, into SNN.json. Keep a `Lib_*` name unless
    it is wrong.
  - Game readable files (`readable/src/`) call `Lib_*` functions by name. If you rename one, or change a prototype
    that a readable file uses, run `refine.py verify` on the files that call it and report any STALE.
- **Types:** new engine types go in your `readable/include/sys/sNN.h`. The stub already exists and `types.h`
  includes it right after `sys/sdk.h`.
  - Existing engine types (LibWindow, LibCache, LibFont, ...) are in `sys/sdk_lib.h`, which the engine designers
    share. You may correct or extend them there; that file must stay under 400 lines.
  - Move a type to your sNN.h only if no other header uses it (one owner per name).
- **Globals:** name in your SNN.json the globals your system mostly uses. SDK.json's 6 engine globals (for
  example g_libMaterialCache, g_libActiveWindow) may be moved to the owning system's SNN.json.
- **Read-only strings:** strings in the image that engine functions pass are named globals, the same as in the
  game systems: `"8c09f7ac": {"decl": "const char g_strBadCompilerVersion[76]"}`. N is the length including the
  NUL. Name every string your system's functions pass or compare.
  - Known gap from the pilot: 0x8c0a2710, a sprintf format used by 8c0734a0 and 8c073536.
  - Known gap from the pilot: 0x8c0a26dc, "Init", passed by 8c06d604.

## Inputs beyond DESIGN_BRIEF.md

The readable pilot's MISSING FIELDS reports list struct offsets that had no type. They are the `says:` lines in
`state/readable_pilot.log` (local; not published).
Its 16 passing files are in `readable/src/` and show how Haiku used the old names.

## Your job: design only

- Write sNN.h, SNN.json and requests/SNN.md for your systems.
- Do **not** run `refine.py run`. The orchestrator runs the Haiku readable round afterwards, one designer at a
  time.
- `refine.py header` must end with `headers OK` after every edit.
- Use `refine.py coverage SNN` to see what still has no name.
