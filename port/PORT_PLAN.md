# Toy Commander native port: survey and plan (phase 1)

Written 2026-10-14. This is phase 1 of the port: read-only, so no port code exists yet. The decisions in section 5
are the user's to make before phase 2 starts.

## 1. Summary

The port runs the decompiled game code natively on Windows, on top of the original executable's data loaded from
the user's own disc, and replaces only Sega's SDK with a platform layer. The game's readable C (2229 functions,
final audit PASS) is ready for that. Three findings shape the plan:

1. **The studio's engine library is not decompiled yet.** 153 of the library functions the game calls
   are unidentified `Lib_*` functions. With everything they call, stopping at named SDK functions, they are 383 functions:
   - 268 in the engine's address range (56 KB);
   - 115 unnamed library functions they reach, to classify as engine, middleware or SDK. 54 of those are under
     Lib_MoviePlay, and about 8 are dev-host file I/O.

   Counting everything they call, Kamui and SDK internals included, it was 520 functions and 102 KB. Their names are engine names, not Sega SDK names:
   - meshes and lighting (`Lib_MeshLightTexVertex`), collision (`Lib_TaperedCapsulesContact`, `Lib_BoxOverlapBox`);
   - animation (`Lib_AnimCtrlUpdate`), fonts, a window/UI system (`Lib_WindowSetFocus`);
   - streams, a cache, image and AIFF loading, dev-host file access (`Lib_HostFindFirst`);
   - the PowerVR polygon and vertex emitters (`Lib_PolyHeaderEmit`, `Lib_VtxEmitTexQuad`, `Lib_ModVolBegin`).

   The platform layer should sit at Sega's API level (Kamui, Shinobi, GD-ROM, audio), so this engine code has to be
   decompiled like the game was. It is the same pipeline and the same kind of work: about an eighth to a sixth of the
   Toy Commander readable effort.
2. **The readable code already assumes the right memory model.** It was verified with the guest RAM mapped at its
   Dreamcast address (0x8c000000), so a guest pointer is a host pointer (runtime_rd/rd_rt.h). The port does the same:
   - a 32-bit Windows process reserves the 16 MB of RAM at 0x8c000000;
   - it loads the original executable `1GUTH.BIN` from the user's disc at 0x8c010000;
   - every initial value, table, string and pointer in the data is then correct without conversion, and no game
     data ships with the port.

   The verify build's game.h already has the needed form, with globals as `(*(T *)0xADDR)` (core/readable.game_h,
   verify mode).
3. **Graphics means rendering the PowerVR's own command stream.** The game draws through Kamui 2 (banner "kamui2 Ver 16,3,0,0", Jul 1999), but not with
   per-vertex Kamui calls. The engine writes PowerVR TA parameter data (polygon headers, vertices, modifier volumes)
   into Kamui's vertex buffer, and `kmRender` hands it to the hardware. The port needs a TA-stream parser and a
   modern renderer for the PowerVR display lists: opaque, punch-through and translucent, plus modifier volumes
   (shadows) and table fog. This is the largest single piece of new code.

Lodoss (C:\Projects\DreamCast\Lodoss, MIT licence) is a Windows port rebuilt from research. It has no Kamui,
Shinobi or GD-ROM layer to copy, because it does not run original code. It does have proven pieces for the
host side (section 4).

## 2. What was measured

| Item | Measure | Source |
|---|---|---|
| Game code | 2242 functions, 313 KB; 2229 readable and verified, 13 hardware functions with intent notes | state/catalog.json, final audit |
| Library region (after 0x8c068000) | 1931 functions, 262 KB | catalog |
| SDK functions the readable code calls | 278 of the 306 named in SDK.json | readable/src vs names/SDK.json |
| Library code reachable from those calls | 991 functions, 153 KB | state/graph.tsv closure |
| Of which `Lib_*` (engine) | 153 roots, 520 functions, 102 KB; stopping at named SDK functions, 268 in the engine range (56 KB) + 115 to classify | closure |
| Kamui graphics | 27 roots, 162 functions | closure |
| Input (pd), Maple | 9 roots, 127 functions | closure |
| System (sy/Sy) | 22 roots, 109 functions | closure |
| Audio (ac/am) | 23 roots, 78 functions | closure |
| VMU (bu/Bu) | 15 roots, 69 functions | closure |
| GD-ROM (gd/Gd) | 23 roots, 53 functions, including CD audio (Gd_Da*) | closure |
| C runtime | 34 roots (sprintf, strcat, floorf, rand...), to the host CRT | closure |
| Indirect calls | game: 164 in 84 functions; library: 332 in 165 functions | catalog `indirect_calls` |
| SH-4 helpers in readable code | 322 files: sh4_set_fr 459, sh4_fr 248, sh4_ftrc 220, sh4_set_r 106, sh4_xf 97, fsca, fsrra, frchg, fschg | grep readable/src |
| Hardware access | game: 7 functions with hw refs, 8 with system ops; library: 63 and 86 | catalog |
| Disc | European GDI tracks in `Toy Commander/`; executable 1GUTH.BIN (SHA-256 cb9bdedd...) | project.json |
| Existing C++ | `ToyCommander/src`: GHQ archive decoder and model export (C++20) | README.md |

## 3. Architecture

```
 Windows x86 (32-bit) process
 ├─ guest RAM 16 MB at 0x8c000000 (+ mirror at 0x0c000000)  <- 1GUTH.BIN loaded from the user's disc
 ├─ game code: readable C, 2229 functions          (decomp/readable/src, verified)
 ├─ engine library: readable C, ~270-380 functions (Phase A: decompiled like the game)
 ├─ SH-4 runtime: sh4_* helpers, XMTRX/fr banks, fsca, ftrc rounding
 ├─ call dispatch: guest code address -> host function, for the indirect calls through data tables
 └─ platform layer (replaces Sega's SDK at its API):
      Kamui km*/Km_*  -> TA-stream parser + D3D11 renderer, PVR texture decode
      GD-ROM gdFs*    -> reads files straight from the GDI tracks at run time
      Gd_Da* (CDDA)   -> plays the disc's audio tracks
      ac*/am* audio   -> host mixer (SDL3)
      pd* (Maple)     -> SDL3 gamepad/keyboard, rumble
      bu*/Bu_* (VMU)  -> native save files
      sy*/Sy_*        -> timers, RTC, config (language, country), heap
      C runtime       -> host CRT, with SHC semantics where they differ
```

Notes:
- **Call dispatch.** The verify runtime already catches calls into guest code addresses with a vectored exception
  handler (runtime_rd/rd_veh.c). The port can start the same way: a table from guest address to host function,
  generated from the registry. Hot tables can be patched with host pointers at load time later, if profiling says
  so.
- **The 13 hardware functions** are replaced by hand, following HARDWARE_FUNCTIONS.md: memcpy/memset/cache helpers
  map to the CRT or to nothing; start-up, shutdown and display setup belong to the platform layer.
- **Library code that is neither engine nor called API** (the rest of the 1931 library functions) is never run,
  because the platform layer replaces the APIs above it.

## 4. What Lodoss gives (from the read-only survey)

All Lodoss code is MIT (keep the notice). Its Flycast-derived behaviour (GPL) is reference only.

| Use | Lodoss path | For Toy Commander |
|---|---|---|
| Reuse | port/src/setup/disc_image.*, iso9660.* (GDI 2352/2048 sectors, both sessions) | the gdFs* backend reading the disc at run time |
| Reuse | port/src/setup/pvr.* (twiddle, VQ, 565/1555/4444, palettes) | kmLoadTexture's texture decode |
| Reuse | port/src/setup/binary.*, sha256.* | disc and executable checks |
| Adapt | world/render_d3d_surface.cpp (D3D11 device, flip swapchain, vsync/tearing) | renderer base; Lodoss is x64, adapt to x86 |
| Adapt | world/render_d3d_transparency*.cpp (per-pixel translucency) | the PVR translucent list without sorting artefacts |
| Adapt | desktop_frame_rate.* (FramePacer), docs/SOURCE_UPDATE_CLOCK.md | frame pacing |
| Adapt | world/desktop_input*.cpp, desktop_gamepads.cpp (SDL3, rumble) | pd* input and pdVibMx* |
| Adapt | world/audio_mixer/output/decoder.cpp (SDL3 + FFmpeg ADX) | ac*/am* and any ADX streams |
| Adapt | save_vms.cpp (VMU FAT, VMS header, CRC16), world/save_file.cpp (atomic CRC'd writes) | bu* saves |
| Reference | aica_*.cpp, docs/RENDERING_GAPS.md, docs/AUDIO_ARCHITECTURE_RESEARCH.md, docs/GHIDRA_TOOLING.md | AICA behaviour, PVR-to-D3D11 mapping, SDK fingerprinting |
| Pattern | vcpkg.json (sdl3, ffmpeg), CMake layout, 400-line file rule | project setup |

What Lodoss does not have, and the port must build:
- the Kamui layer and TA-stream renderer;
- the Shinobi, GD-ROM, Maple and CRI APIs;
- the SH-4 runtime: table-based fsca, fsrra, XMTRX.

## 4b. Prior work checked (2026-10-15)

No one else has decompiled the engine library or the game, as far as these checks found:
- **Web search:** there is no Toy Commander or No Cliché decomp, source release or leak. The PC version was nearly
  finished, then cancelled, and never released or leaked. The one known RE is a cheat write-up (32bits).
- **The sega-dreamcast-info.com source-code archive** has nothing from No Cliché.
- **The executable's strings show the engine is No Cliché's own:**
  - its source names: `.\loadscene.c`, `.\Menu.c`, `.\ressGhq.c`, `.\tabtree.c`, `.\Anim.c`;
  - French debug text, a script interpreter ("Interpreteur Ver 1.00 Build:Sep 28 1999") and `LibPath=`.
  - Toy Racer reportedly runs the same engine; its binary is a second copy, but it has not been decompiled
    either.

References found, for reading only:
- **DCMoHo** (github.com/LemonHaze420/DCMoHo): a commercial Dreamcast (Windows CE), PC and PSX game whose
  Dreamcast renderer calls Kamui 2 (kmChangeStrip*). It shows how a shipped game drives the API we reimplement,
  next to a PC Direct3D build of the same game. There is no licence, so we read it and never copy from it.
- **Sega SDK copy at C:\Projects\DreamCast\SegaSDK** (Sega/NEC code from that archive; read-only):
  - **Contents:**
    - Kamui 2 and Kamui Darkness C source, version 16.3.5 (Feb 2000; TC links 16.3.0, Jul 1999);
    - English HTML references: 192 Kamui 2 pages and 146 Darkness pages;
    - Shinobi module sources (gdFs, bu, pd, sy*) and the Katana sample and docs set.
  - **No engine code.** None of the engine's strings are in it. The engine names (DisplayDriverEnum, Host*,
    FileBrowser, Window*) look like a PC + Dreamcast in-house engine.
  - **No symbols to match against.** The sample ELFs have no symbol tables. The SH-4 .lib/.obj files are Hitachi
    SYSROF, and the "Katana SDK Sources" .lib files are x86 PC tools.
  - **Use, DECIDED 2026-10-15 by the user: read the docs, headers and source; never copy.**
    - The docs are the API reference for the platform layer.
    - The headers give exact names, enums and struct layouts for the decomp's SDK names.
    - The C source only settles questions the docs leave open, such as exactly what kmRender and gdFs do.
    - Nothing is copied into the port.
  - **Full SDK releases (added 2026-10-15):**
    - `dreamcast-docs-master/SDK/EXES/INSTALL KATANA SDK/INPUT/R10.1_000518` is Katana R10.1 (May 2000), with
      libsplit.exe and elfcnv.exe and every library: shinobi, kamui2 16.3.4.1, audio64, ninja, CRI, network.
    - `SEGA Dreamcast Katana SDK r9 (Installer) (CD-RIP).iso` is R9 (303 MB, not extracted yet).
    - `dreamcast-docs-master` also has the hardware docs (POWERVR, AICA, GDROM, Maple, VMU) for the TA parser and the
      platform layer.
    - TC uses audio64; no CRI or Ninja banner was found.
    - Plan: function-ID databases (AltoRetrato's build_dc_fidb.py approach) from R9 and R10.1, under our tcfix
      language. They name the SDK functions among TC's 1931 library functions and sort the 115.
  - **No Cliché dev kit (`SegaSDK/No Cliché Dev Kit Dreamcast`, recovered 2021):**
    - **Contents:**
      - a 1.4 GB HKT-01 dev-kit disk image;
      - partial GD-emulator trees: Agartha Demo 2001, Quake 3 port, flash_edit;
      - Agartha asset lists and texts.
    - **The 2026-10-15 scan of the disk image, done in place:**
      - It holds several builds that use TC's engine: Toy Racer (with Dream Passport and PPP networking) and
        2000-2001 builds, probably Agartha.
      - They share TC's engine source files (`loadscene.c`, `ressGhq.c`, `tabtree.c`, `Anim.c`), plus `common.c`,
        `object.c` and Toy Racer's `trmenu.c`.
      - Debug strings give original engine names, e.g. `ncInitSystem()`.
      - There is no source code, no ELF, no symbol map, and no TC build.
    - **Use:**
      - original-name hints for phase A;
      - cross-matching the engine across builds;
      - a cheap Toy Racer or Agartha project after TC.
    - Reading the builds needs a reader for the dev kit's GD-emulator format (CHCD/HCD/VDS); that is later work.
  - **Phase A first step:** check the Lib_ functions next to Kamui's code (Lib_VtxListSelect*, Lib_PolyHeaderEmit,
    Lib_ModVol*, Lib_ClipStrip*) against the Kamui 2 source. Any that are Kamui internals get renamed and leave
    the engine count.

## 5. Decisions for the user

1. **Target: 32-bit x86 Windows. DECIDED 2026-10-15 by the user:** stay 32-bit through phase F. The 64-bit upgrade
   comes at the end (phase G), checked against the finished 32-bit build.
   - The readable code and its structs assume 4-byte pointers, and guest pointer = host pointer at 0x8c000000.
   - A 64-bit build would need every pointer-holding struct and all loaded data converted.
   - That can be a later project, once the game runs.
   - **Where conversion work gets cheaper:**
     - The decompile itself has to stay 32-bit, because it is verified against the original.
     - The cheap time to make a 64-bit build possible is while each function and struct is being named and typed:
       an address should have a pointer type, not an integer type.
     - On TC, 113 of the 2229 readable files turn an integer into a pointer, e.g. `(u8 *)(uintptr_t)pixelsAddr`.
     - For the engine library (phase A) and for Spawn, add a pointer-typing check to the readable judge and the
       designers' rules.
     - The data on the disc still holds 32-bit addresses whatever the typing. A 64-bit build would either convert
       those tables at load time or keep guest pointers as 32-bit handles. Good typing makes either one mechanical.
2. **Graphics API: D3D11. DECIDED 2026-10-15 by the user.**
   - It reuses Lodoss's surface code and its per-pixel translucency (linked lists and depth peeling through
     pixel-shader UAVs). SDL3's GPU API has no pixel-shader writes, so that code would not carry over.
   - Linux and Steam Deck are covered through Proton.
   - A Mac renderer, if wanted, comes after phase G, with the D3D11 output as its reference. The TA parser is
     shared, so only the renderer back end changes.
3. **Window, input and audio: SDL3. DECIDED 2026-10-15**, as Lodoss does. FFmpeg only if Toy Commander has ADX or Sofdec
   streams; to check in phase 2.
4. **Engine library: decompile it with the pipeline. DECIDED 2026-10-15.** The alternative is rewriting ~270-380 functions of
   engine behaviour by hand, which means no verification against the original.
5. **Disc at run time. DECIDED 2026-10-15.** The port reads the user's GDI tracks directly, and the game's own loaders
   decode GHQ and the rest. The alternative is extracting everything first, as Lodoss does. That is simpler to
   debug but needs a setup step and disk space.
6. **Region: the European disc only, at first. DECIDED 2026-10-15.** It is the one we have and the one the decomp is from. PAL 50 Hz
   versus 60 Hz behaviour (Sy_CfgGetCountry and the frame timing) is checked in phase 3.

## 6. Phases

Each phase ends with something runnable or measurable. The A phase can overlap B and C.

| Phase | What | Done when | Rough size |
|---|---|---|---|
| A | Decompile the engine library with the existing suite. A tooling batch adds a scope list beside `game_end` (scope is one range today). Then: check the functions next to Kamui against the Kamui source; classify the 115; oracle/test vectors; Haiku match round; designers; Haiku readable rounds; final audit | audit PASS over game + engine | 268-383 functions, ~1/8-1/6 of TC's 2229 |
| B | Host skeleton: CMake x86 build; guest RAM and 1GUTH.BIN load from the GDI; SH-4 runtime; call dispatch; every SDK function stubbed with a log line; the 13 hardware functions | the exe links with nothing unresolved and runs the game's start-up until the first stub that must really work | small (days of Opus work, no Haiku) |
| C | Boot to the main loop: gdFs* over the disc, sy* timers/RTC/heap, pd* stubbed input | the main loop runs frames, scenes load from disc, no picture yet | small to medium |
| D | Graphics: TA-stream parser, D3D11 renderer for opaque/punch-through/translucent lists, textures (kmLoadTexture, PVR decode), fog table, modifier volumes, render-to-texture | title and menu screens match an emulator capture | the largest phase |
| E | Input, audio (ac*/am*, CD audio), VMU saves, rumble, optional VMU LCD | menus and a level are playable with sound and saving | medium |
| F | Play-through and fixes against an emulator, frame pacing, widescreen and resolution options | the game can be finished | open-ended |
| G | 64-bit upgrade: pointer fields in game memory become 32-bit handles (tooling batch + rewriter + Haiku fixes, verified in the 32-bit harness first), then a 64-bit build | the 64-bit build matches the 32-bit build in play and in the verifier | ~1/3-1/2 of the TC readable effort (estimate; prototype the rewriter first) |

Phase B does not wait for phase A: until the engine library is decompiled, its functions can be stubbed too, which
is enough to link and to test the skeleton. Phase C needs the engine's stream, cache and file code.

## 7. Risks

- **The engine library is real decomp work.** It may hit the same long tail as TC did. The tooling built on TC
  (batches 14-24: out-pointers, stack arguments, drafts, look-alikes) should make it cheaper.
- **PowerVR fidelity.** Modifier volumes (shadows), translucent sorting and table fog are where ports usually look
  wrong. Lodoss's per-pixel transparency helps; an emulator capture is the reference.
- **Indirect calls through the exception handler** cost microseconds each. That is fine for hundreds per frame; if
  profiling shows more, patch the hot tables.
- **Code paths no test vector reached** will surface as bugs only when played. Each class found goes back into the
  judge, as in batches 20-22.
- **SH-4 floating point.** fsca, fsrra and ftrc rounding must match the hardware closely enough for physics and
  camera code. The verify runtime's helpers are the starting point; Flycast's behaviour is GPL, so reference only.
- **PAL timing.** The European game may run at 50 Hz; frame-based physics must keep the original rate.

## 8. Next step

If the decisions in section 5 are accepted as recommended:
1. **Phase B starts first.** It is small, it needs no Haiku, and it proves the memory model and dispatch early.
2. **A brief for phase A follows:** extend the pipeline's range to the engine library, then designers and Haiku as
   on TC, with batch 23's drafts and look-alikes making it cheaper.
