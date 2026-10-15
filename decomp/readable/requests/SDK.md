# SDK names: requests and open questions

Names are in `readable/names/SDK.json` (287 functions plus `g_errno`; every library function the game calls is
named); types are in `readable/include/sys/sdk.h` and `sys/sdk_lib.h`.

## 1. Readable files to redo because of SDK names (owners: `run ADDR --redo`)

`refine.py verify` on 2026-10-13 (all 427 files): 343 pass, 83 STALE, 0 HARNESS_STALE, and 8c061ec4 fails with
no verdict: verify crashed on it (no `matched/8c061ec4.c`), so the files after it were verified in a second run. The earlier STALE table
(gdFs, syMalloc, Lib_Cache*, Lib_Window*, Lib_ResCacheRelease, Lib_VtxEmitTexQuad callers) is resolved: those files
pass.

Files that need a redo because of SDK names:

| file | now | use instead |
|---|---|---|
| 8c05cc40, 8c05cc4e | `fn_8c06eba6(&g_modelCache, mesh)` (undefined) | `Lib_CacheGetUserData(mesh, &g_modelCache)`: entry first (r5), cache second (r4), see section 3 |
| 8c067f90 (S11) | `fn_8c082720(x)` (undefined) | `acosf(x)` |
| 8c067fe0 (S11) | `fn_8c08273c(y, x)` (undefined) | `atan2f(y, x)` |
| 8c05ce7c | `Shc_BitFieldGetU32()`: too few arguments | write the bit-field read itself (or pass `(spec, word)`, section 5) |

No readable file calls the other functions renamed or reordered this round (kmSetFogTableColor,
Lib_FogComputeTable, Lib_ClipStripEndTex, Lib_Window*, Shc_*).

The other 78 STALE files do not come from SDK names (for the pipeline / system owners):
- **Own-signature order (pipeline):** many re-prepared harnesses have raw signatures with floats typed u32 or
  listed first and `param_r4`/`param_r5` appended last, e.g. 8c0115fe `u32 fn_8c0115fe(u32 param_1, u32
  param_2, u32 param_3, u32 param_4)` with storage fr4, fr5, fr6, r4 for `Vec3 *CamVec_Set(Vec3 *out, f32 x, f32
  y, f32 z)`. The readable file in natural order then gets a float in its pointer and crashes on every vector.
  Compare failures: 8c0111b0 8c0115fe 8c011666 8c012808 8c013740 8c0148d8 8c014c8c 8c014cf0 8c015df6 8c01a076
  8c020840 8c022bdc 8c033eb0 8c033f04 8c034396 8c035558 8c03561c 8c03c280 8c04017c 8c0422dc 8c042362 8c0424bc
  8c04281e 8c0447d0 8c0447de 8c04ca24 8c04ca6e 8c04ff54 8c053e70 8c053e84 8c053ef2 8c053efc 8c0542c4 8c054d26
  8c0555f8 8c05628c 8c05ba5a 8c05d4ae 8c0610f6 8c061318 8c061344 8c06161c 8c0623bc 8c0624fa 8c06327e 8c0632d8
  8c063a0c 8c063f34 (not all checked one by one). Registry errors on game callees of the same shape: 8c016148
  8c022d64 8c027f44 8c0344a4 8c034768 8c037a4a 8c037b22 8c037c12 8c03adbc 8c03ec88 8c04041a 8c0404a6 8c042d16
  8c0475c0 8c047e14 8c047e82.
- **Game names gone from game.h** (fn_8c0612e4, fn_8c0612cc, fn_8c040e98, fn_8c014e6c): 8c022634 8c033f22
  8c03591e 8c035a0c 8c062874 8c0633cc 8c06377a 8c0637d2 8c063896 8c0638ea.
- **Prototype changed** (R3 lint or too few arguments through a pointer): 8c014e6c 8c0192e0 8c015f0a 8c03ef3e.
- 8c061ec4: fails, and `matched/8c061ec4.c` is missing, so `refine.harness_stale` raises FileNotFoundError and
  stops verify. Request: verify should report it and go on.

## 2. Variadic functions (pipeline: `parse_proto` has no `...`)

Only the fixed part is declared. Under SHC, the last fixed parameter and all variable ones are passed on the
stack, so the declared storage of that last fixed parameter is wrong for the call trap. The game's callee
records list `s0` for sprintf, which no fixed prototype covers (33 callers). Readable C cannot pass the extra
arguments: a call with more arguments than the prototype does not compile at /W4 /WX.

- 8c06829c `s32 sprintf(char *buf, const char *fmt)`: buf in r4; fmt and the arguments on the stack. Core is
  8c081d54(1, 0, buf, fmt, va).
- 8c0774cc `s32 Lib_MsgBoxAsk(const char *text)`: text, then up to 10 button labels, then NULL. Everything is on
  the stack; no argument registers are read.
- 8c0683f0 `vsprintf(buf, fmt, va)` is not variadic (va_list in r6), so it is fine.

Request: accept `...` in `parse_proto`. The trap should then place the last named parameter and the variable ones
on the stack (SHC rule).
- Done (SDK, 2026-10-14): the pipeline supports `...` now (core/readable_varargs.py). SDK.json declares
  `s32 sprintf(char *buf, const char *fmt, ...)` with `"varargs": "printf"` and `s32 Lib_MsgBoxAsk(const char *text,
  ...)` with `"varargs": "null"`.

## 3. Parameter storage outside the C convention (pipeline)

The checker places prototype parameter i where raw parameter i is (`callee_regs`), so these prototypes list
their parameters in the raw signature's order, not the natural one:

| address | prototype order | storage |
|---|---|---|
| 8c06eb6a, 8c06eb86, 8c06eba6, 8c06ebc4 | Lib_Cache*(entry, cache) | entry r5, cache r4 |
| 8c0771b2, 8c0771d0 | Lib_WindowItemSet/ClearStyleBits(mask, window, itemId) | r6, r4, r5 |
| 8c0779ce | Lib_WindowItemSetColors(color1, color2, window, itemId) | r6, r7, r4, r5 |
| 8c077a96 | Lib_WindowItemSetValue(value, window, itemId) | r6, r4, r5 |
| 8c07989c, 8c07a0b0, 8c07a0f8 | Lib_WindowAdd*(id, col, row, ..., focusColor, window) | r5, r6, r7, stack, then r4 |

The library code reads r4 first; Ghidra named the r4/r5 parameters `param_r4`/`param_r5` and the pipeline
appended them at the end. The order is legal C, just unnatural.

Request: let an SDK.json entry give the storage per parameter (e.g. `"storage": ["r4", "r5", "r6"]`), or let
`callee_regs` accept the natural order when the prototype's storages() equal the raw storages as a set. Then the
natural order (window first) comes back.

- **8c074dca Lib_SpriteDrawAt** `(LibSprite *sprite, f32 x, f32 y, f32 z)`: the raw signature is
  `void fn_8c074dca(u32 param_1, u32 param_2, u32 param_3, u32 param_r4)` with regs fr4, fr5, fr6, r4. Ghidra typed
  the floats as u32, so `name_storage` puts them in r5..r7 and no prototype passes the registry: caller 8c054d78
  gets a RegistryError. Request: when a callee record's regs give the float registers, place the raw `param_N`
  there (or use the storage override above).

## 4. Registers no prototype can name

### Caller's r14 (vertex / store-queue write pointer)

The prototypes cannot express r14, so the judge cannot compare it. The port needs an explicit vertex-stream
pointer (a global or a parameter). Affected:
- 8c07552c..8c07556c: the Lib_VtxListSelect* functions swap r14 between 5 lists.
- 8c07557c Lib_PolyHeaderEmit, 8c0755aa Lib_ModVolBegin, 8c07564c Lib_ModVolEnd.
- 8c075768 Lib_VtxEmitColorF, 8c075898 Lib_VtxEmitTexQuad.
- 8c070244 Lib_ClipStripEndColor, 8c07086c Lib_ClipStripEndTex.
- 8c077286 Lib_MsgBoxShow, 8c0774cc Lib_MsgBoxAsk, 8c07b49e Lib_WindowDrawAll (caller 8c058e4c).

### Other callee-saved / high registers in the callee records

- r8: 8c06e298 Lib_StreamClose (caller 8c04f8ee); 8c07989c Lib_WindowAddTextItem (8c058e4c, 8c059f74);
  8c07a0f8 Lib_WindowAddValueItem (8c059f74).
- fr12..fr14: 8c07eb14 Lib_SphereBoxContact (8c05f630), 8c080098 Lib_CapsuleBoxContact (8c05f1a6, 8c05f7f8).
- 8c0b0780 buInit (caller 8c0670f4): regs fr4..fr15 and r8..r10 beyond r4..r7. buInit itself reads only
  r4..r7 (it saves SR, stores its arguments to globals); the rest come from deeper callees. The prototype keeps
  its 4 real parameters rather than 8 unused floats the caller would have to fill with garbage.

Request: check whether these are real live-ins or transitive reads through register saves / unreachable code.
If real, the trap needs a way to name them (or the judge should ignore callee-saved registers).

### Accidental reads covered by placeholder parameters

- 8c07086c `void Lib_ClipStripEndTex(f32 unusedFr4)`: the function never reads fr4. The read comes from an
  `fmov.s fr4,@-r6` in a block of 8c075810 that Ghidra removed as unreachable (reached through 8c0703f4).
  Request: the live-in analysis should skip unreachable blocks; then the parameter can go.
- 8c075344 `void Lib_FogComputeTable(LibFogParams *fog, f32 unknownModeValue)`: for a fog mode outside 0..3 the
  loop stores the incoming fr4 (clamped to 0..1) into the table. A real, accidental read.
- 8c06ba08 `s32 kmSetFogTableColor(u32 unusedR4, u32 unusedR5, u32 unusedR6, u32 unusedR7, u32 argb)`: the
  KMPACKEDARGB is passed by value on the stack (read from @r15). Four unused parameters put it at stack+0, as for
  Shc_Div.

## 5. SHC runtime

- The runtime is built single precision (double == float): the math wrappers use `fmov.s`, single-precision
  exponent masks (0x7f800000) and float constants. The earlier "double" functions are now named tanf, acosf,
  atan2f, cosf, log10f and powf. No f64 register class is needed for Toy Commander.
- 8c06808c `void Shc_Div(s32 numer, s32 denom, u32 unusedR6, u32 unusedR7, ShcDivResult *out)` is SHC's `div()`
  with a hidden result pointer at stack+0. Callers 8c0149b4 and 8c014b36 pass (x, 1000).
  - Open question: the out-parameter is a host stack object in readable C. Does the trap write the oracle's
    results into it? In readable C, `x / 1000` and `x % 1000` would be simpler.
- Compiler helpers with arguments in r0..r2 now have prototypes in the raw order (the checker places them):
  - 8c081b40 `u32 Shc_BitFieldGetU32(u32 spec, const u32 *word)` (spec r1 = shift << 8 | width, word r2)
  - 8c081b58 `u32 Shc_BitFieldGetU16(u32 spec, const u16 *half)`
  - 8c081b74 `u32 Shc_ModU32(u32 divisor, u32 dividend)` (r0, r1; returns dividend % divisor; was Shc_DivU32)
  - 8c081c2c `void Shc_BlockCopy(u32 size, void *dst, const void *src)` (r0, r1, r2)
  - 8c081cec `void Shc_StrCpy(char *dst, const char *src)` (r0, r1)

  Readable C should normally write the operation itself (`%`, a struct copy, strcpy), not a call.
- In game-range code, these look like C runtime. Owners may want C names:
  - 8c067e88 strcpy (r0/r1 helper, like 8c081cec), 8c067ed8 strcmp, 8c067f80 abs (S04)
  - 8c067f90 / 8c067fe0 (S11): thin wrappers of acosf / atan2f
  - 8c067c64 (S22), 8c067d18 (S09), 8c067dc0 (S10): runtime-like; they set `g_errno`
- `g_errno` (8c1129f4) is named in SDK.json. Another system must not name it again.

## 6. Port: C-library names

The SHC runtime functions keep their C names: atoi, ceilf, floorf, sinf, cosf, tanf, acosf, atan2f, log10f,
powf, memcmp, memmove, memset, rand, srand, strcat, strchr, strlen, strncmp, strncpy, sprintf, vsprintf. The port
should map them to the host C library. The port game.h declares them itself, which conflicts with the standard
headers in two cases:
- the non-variadic `sprintf` (section 2);
- `strlen`/`mem*` taking `u32` while the 64-bit `size_t` is wider.

Request: game.h should not declare standard C functions in the port build, and should include
<string.h>/<stdio.h>/<stdlib.h>/<math.h> instead.

## 7. Probable real names, kept descriptive for lack of proof

| address | name used | probably |
|---|---|---|
| 8c0b0a08 / 8c0b0a0e | Bu_SetCallback74 / Bu_SetCallback78 | buSetCompleteCallback / buSetProgressCallback (order unknown) |
| 8c0b0b90 | Bu_GetDiskInfo | buGetDiskInfo (fills a 0x38-byte BuDiskInfo from the system block) |
| 8c0b0ec6 | Bu_DeleteFile | buDeleteFile (async operation 7, one file name) |
| 8c0b0f58 | Bu_FileOp10 | async operation 10 on one file with a u16 and a u8 value (format / attributes?) |
| 8c0b0fe6 | Bu_GetFileInfo | a bu file-info call (BuFileInfo layout partly known) |
| 8c0b10a8 | Bu_GetFileSize | buGetFileSize (returns blocks) |
| 8c0b1018 | Bu_CheckBusy | buStat-like (-1 busy / 0) |
| 8c0b3048 | Gd_RemountDisc | gdFsReinit-like (driver slot 0x10: rereads the volume descriptor and root directory) |
| 8c0b3188 | Gd_GetToc | a gdFs TOC read (area 1) |
| 8c0b3200 / 8c0b3218 / 8c0b323a | Gd_DaStop / Gd_DaPause / Gd_DaResume | gdFs CD-DA stop / pause / release |
| 8c0bab98..8c0bacf0 | Sy_CfgInit/Exit/Get/SetSoundMode/GetCountry/GetLanguage/GetBroadcast | syCfg* |
| 8c06be60 | Km_InitDevice | kmInitDevice (stores the KAMUI2 version, installs interrupts) |
| 8c06ba24 | Km_AdjustDisplayPosition | kmAdjustDisplayCenter |
| 8c06bd24 / 8c06bd70 | Km_SetCallback / Km_SetCallback11 | kmSetVSyncCallback / kmSetEORCallback style |
| 8c06ccc4 | Km_RenderToTexture | kmRenderTexture |
| 8c0b4958 / 8c0b497e | Sy_TimerStart / Sy_TimerGetCount | syTmr* (TMU channel 0 free-running count) |
| 8c06dd5e | Lib_VideoStart | "start" is a guess: it checks the object and calls its handler at +0x4c |

Somebody with the Katana SDK headers should confirm these. The same names then carry over to Spawn.

## 8. Types other systems may want

- Opaque in sdk_lib.h, with the known fields in comments:
  - LibWindow / LibWinItem (window/dialog system), LibListView, LibFileBrowser
  - LibAnimCtrl (0x938 bytes) and LibPoseMixer (0x147c), used by S32/S33 animation code
  - LibMoviePlayer (592 bytes), LibFont, LibStream, LibDynArray, LibTokenList

  If a game system reads their fields, ask here and the layout will be written out.
  - Done (SDK, 2026-10-14): LibPoseMixer, LibMoviePlayer, LibFont (the game's TextFont), LibStream (S02's
    HqrStream), LibDynArray, LibTokenList and LibImageInfo are declared in sdk_lib.h, as are LibSpriteList and
    LibMaterialList for the new names Lib_SpriteListLoad and Lib_MaterialLoadFromList. KmDriverState moved from
    s23.h to sdk.h and g_kmDriverState to SDK.json. BuDiskInfo declares freeBlocks 0x26 and blockSize 0x2c. The
    library callbacks S17 stores (Lib_MeshLight*, Lib_MeshTriTest*, Lib_MeshUvCopy, Lib_ModVolEmitPoly) and
    Lib_MovieInstallUserHooks are named. LibAnimCtrl and the window types stay opaque.
- LibCache is now fully defined (0x20 bytes, callbacks, LibCacheNode). S17 already declares
  `LibCache g_modelCache` (8c0a7c10). S32's `g_texturePool` (8c0a784c) is declared `u8[0x20]` but is a LibCache
  too: S32 should use the type.
- S32's `StripHead` duplicates LibSprite (0x38 bytes, texture at +0x24); 8c054d26.c casts one to the other.
  S32 should use LibSprite.
  - Declined (S32, 2026-10-14): g_texturePool stays `u8 [0x20]`: three readable files cast it with
    `(LibCache *)g_texturePool`, which would not build on a struct. StripHead stays: readable files use its
    field names (tex_width, tex_height, texture); its comment can point to LibSprite.
- New in this round: LibVideo (sdk_lib.h; flags, state, rect), BuDiskInfo (sdk.h, 0x38 bytes), GDFS_ERR_ALIGN,
  BU_ERR_DISK_NOT_READY, LIB_MANIFEST_EXIT_REQUESTED, LIB_VIDEO_*.
- sdk.h has opaque `KMSURFACEDESC`, `KMVERTEXBUFFDESC` and `KMSYSTEMCONFIGSTRUCT`. The game's render setup may
  want their layouts.
- Two SDK prototypes use S18 types: `PvrPolyHeader` (Lib_PolyHeaderEmit) and `SpriteTexture` (Lib_SpriteInit,
  LibSprite.texture). Keep those names stable, or tell the SDK owner.
- `GDFS_DIRREC` is a pointer typedef here. s32.h describes its size (16 + n * 0x2c).
- Callback parameters use `SdkProc` (`void (*)(void)`), and callers cast to it. Function pointers into `void *`
  warn at /W4.

## 9. Libraries identified (address ranges of the called functions)

- SHC C runtime: 8c068030-8c0683f0 (tanf 8c0683a0), helpers 8c081b40-8c081cec, f32 math wrappers
  8c082720-8c082c0c (cores at 8c093xxx)
- Audio64 (ac*/am*, AICA): 8c068418-8c06ae08 (more internals 8c082f34-8c084xxx)
- Developer sound loaders (AIFF/WAV): 8c06ae88-8c06b8d0
- Kamui2 16,3,0,0: 8c06b994-8c06d144 (internals 8c084xxx-8c08cxxx)
- Developer movie player: 8c06d260-8c06d3da; video object 8c06dd40-8c06de4e
- Developer utilities (streams, tokens, cache, dynamic array, host I/O, SHC lowsrc): 8c06e180-8c06f120
- Developer animation controller: 8c06f172-8c06fc8e
- Developer clipped strips, display/driver lists, images, fonts: 8c0701cc-8c0749e8
- Developer sprites, render lists, file browser, windows: 8c074a0c-8c07d068
- Developer collision, mesh iterators, input: 8c07d854-8c081370
- Demo-disc launcher ("manifest.bin", GINXFER.BIN): 8c081570-8c0815c0, 8c08168a; manifest list 8c081a3c-8c081b0e
- Shinobi 1.61: syStart 8c0b0340, syCbl 8c0b0758, bu 8c0b0780-8c0b1194, gdFs 8c0b1a46-8c0b323a, pd
  8c0b3288-8c0b37a8, syMalloc 8c0b3e10-8c0b3fac, syRtc 8c0b4244-8c0b42a6, syHw 8c0b4840-8c0b487a, syTmr
  8c0b4958-8c0b497e, pdLcd 8c0b6160-8c0b627c, syCfg 8c0bab98-8c0bacf0, pdVib 8c0bae40-8c0baed8
