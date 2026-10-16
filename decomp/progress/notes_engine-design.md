# Engine designer notes (session engine-design), newest first

## 2026-10-15: the leftovers (user's list)

**Late: raw_ret s32 for Lib_MovieStop / Lib_MovieClose (tooling-b28 approved; engine-blockers' request).**
- S36.json: 8c08d48c and 8c08d540 are now `s32 ... (LibMoviePlayer *player)` with `"raw_ret": "s32"`.
- Applied with the stage's sig_override, which could not rewrite the matched C. r0 at `rts` is a constant (the
  stored state), not a tail call's result.
- Hand fix: the matched files return 0x7dc / 0x7dd, and both pass. The readable files return
  LIB_MOVIE_STATE_DONE / _CLOSED, and Lib_MovieClose casts its Lib_MovieStop call to (void).
- Caller 8c08d638 (engine-blockers') matched passes, and its callee records were adopted. 4 readable files verify.
- `refine.py requests` is empty.
- Tooling idea: sig_rewrite could also handle "r0 = constant at rts" (append `return K;`).

**Tooling (stage C:/Projects/DecompPipeline_stage30, not deployed).** STAGE_REPORT_batch30.md has the details.
- sig_rewrite now accepts a trailing comment.
- stack_uninit counts a frame address passed in a callee's own registers (r0 / r1) as an escape. Over TC packets
  this drops the uninit-read list from 14 to 12 functions (8c04ce18, 8c04dc3c).
- names entries can carry `"was": [old names]`, and sync-names renames those old names.
- sync drops `(void)` in front of a call whose callee became void.
- Tests: 247/247 (10 new). Live is untouched because tooling-b28's pilots use ghidra.py and stack_uninit.
  The user decided that the coordinator deploys it after those pilots.

**8c01c6d0.** S03 ScriptOp_SelfNearestInCone gets `"raw_ret": "s32"`, applied with the stage's sig_override. The
matched file passes and the readable file verifies. The 5 batch 27 global renames got `"was"` keys (S17, S18, S21,
S32 x2).

**Movie middleware.** 21 SDK.json prototypes, so coverage S34..S60 is clean (0 callees and 0 data uses without a
prototype).
- Names: Lib_VideoCreate / Decode / OutputFrame / Destroy, Lib_CacheFreeBlock, Shc_F32ToU32 (8c09ac00, f32 in fr0;
  storage cannot say fr0, so it is `(void)`), Shc_U32ToF32 (8c09ac20, storage r0), and Sdk_MovieStream* /
  Sdk_MovieReader* / Sdk_MovieSystemInit / Shutdown / Sdk_MovieFileClose.
- LibMoviePlayer gained video_width / video_height (0x0a4 / 0x0a8).
- Callers: 10 synced. The round-trip casts were collapsed by hand in 5 of them.
- Lib_MovieSeekStart (8c097534) and Lib_MovieDecodeFrame (8c09774c) were rewritten by hand on the struct fields.
- All 11 users verify. engine-blockers' 8c08d638 / 8c0923e0 have no readable file; they can use the names now.

**Field requests.**
- S32 8c058dca: the record is the FileDialog, and 0x5a8 is preview_on. Fixed by hand, passes; its stale
  `redo_failed` was cleared.
- S36 8c08d48c: +0x24 / +0x1c4 are already LibMoviePlayer.close / .state. The raw_ret s32 request (engine-blockers)
  for 8c08d48c / 8c08d540 was sent to tooling-b28, which owns 8c08d48c. Nothing of theirs was changed.
- `refine.py requests` now lists only that S36 entry. It clears when 8c08d48c becomes readable.

**Also.** 5 old readable files still used raw names of functions named since (8c06b6a8, 8c0701cc, 8c0707d4,
8c074dca, 8c0770de). Stage sync synced all 5. 8c06dc28 (tooling-b28's) still has 2 such names.

## 2026-10-15: batch 27 follow-ups (engine designer)

**1. 8c04f7b0 raw ret.** S32 `Str_CompareNoCase` gets `"raw_ret": "s32"` (it returns Str_Compare's r0 after
popping its frame, so it is not a tail call and ret_use could not list it). `sig_override --apply`: matched C
passes; its 11 callers pass (8c075928 Lib_FileBrowserCompareNames among them; it already had raw_ret s32 and
tail-calls 8c04f7b0, so it is not a candidate any more). 12 readable files verify.

**2. raw_ret candidates (TC 164 at the start).** Rule used: apply when a caller reads the result register,
or the function is a script-op table handler (Script_EvalInt / EvalFloat return the handler's r0 / fr0), or the
designer's prototype already returns a value; keep the raw ret when the tail value is incidental (void
prototype, no caller reads it). f32_unread: void only when fr0 is a leftover (the fmac multiplier register).
- Applied 77 overrides in 3 rounds (all matched C pass, 28 callers pass):
  - callers read r0 (10): 8c016ff0 (Projectile_Hit returns the next projectile, Projectiles_Update stores it),
    8c022562, 8c0268a2 (Scene_LoadFile; Menu_InitWorld tests it), 8c0286fe, 8c028704, 8c04e516, 8c04e520,
    8c053a90 (Display_SelectMode; Display_Init returns it), 8c05698a, 8c07389c;
  - script ops (45): 8c01bfcc..8c01c0a0 (9 f32), 8c01c576..8c01c9ce (31 int), then 5 chained ones
    (8c01c74c, 8c01c79e, 8c01c8e4, 8c01c8f8, 8c01c912) once their callees returned values;
  - getters / menu runners whose prototypes return a value (9): 8c023102, 8c0235f8, 8c023602, 8c02360a,
    8c02362c, 8c0286f8, 8c04aec4, 8c05cc40, 8c0566e6 (TexturePool_GetKey now returns `void *`);
  - f32 -> void (4, fr0 = fmac leftover): 8c01276c CamAngles_Lerp, 8c050c48 JointPose_Lerp,
    8c074f18 Lib_VtxLerpTexAttrAlpha, 8c07b0c8 Lib_WindowDraw.
- New prototypes: Projectile_Hit returns `Projectile *`, Scene_LoadFile `u32`, Display_SelectMode `s32`,
  TexturePool_GetKey `void *`, the four f32 -> void above.
- Not applied, with reasons:
  - 8c01c6d0 ScriptOp_SelfNearestInCone: real (script op), but core/sig_rewrite cannot rewrite its matched C
    (the last `tc_call(...)` line ends in a `/* ... */` comment, which `_tail_to_value` rejects). **Tooling:**
    let `_tail_to_value` accept a trailing comment; then add `"raw_ret": "s32"` in S03.json and apply.
  - 36 tail / 35 tail_unknown with void prototypes: the tail value is incidental (Mem_Zero / Mem_Copy / kmXxx /
    Sound / Hud draw results); no caller reads r0. Includes the 4 address-taken frame / load callbacks.
  - f32_unread kept f32: 8c04ad6c SoundHandle_SetPitch (returns the pitch or -1), 8c05ddee / 8c05e074
    Shape_RayHit* (hit distance, g_floatMax on a miss): meaningful values the callers happen to ignore.
  - 8c061210 / 8c061216 / 8c061238 VecAcc_*: fr12..fr14 functions, tooling-b28's.
- Candidates left after the rounds: 88 (all decided above).

**3. Uninitialized stack (13 functions).** Pinned 3 real reads; 10 not pinned (false positives).
- Pinned, re-prepared (48/48 + 48/48), matched C and readable pass:
  - 8c01f3cc Entity_GetCenterX: model == NULL returns the unwritten centre word;
  - 8c0437cc GridNode_GetCellRange: a light whose grid_on is not 1..3 leaves the box unwritten;
  - 8c04916a Entity_StartSplineTrack: the pose centre is unwritten for a mesh body without a model.
- Not pinned:
  - correlated paths (the slot is written exactly when a register / flag that guards the read is set):
    8c017040 (PROJECTILE_MINE re-read after the draw call), 8c017248, 8c021cba, 8c046b2a, 8c046c6c (best hit
    written with best != NULL), 8c033c2e, 8c033d1c (best_prev written with best), 8c073c52 (slot written with
    r11 != 0);
  - frame buffer passed in r0 to Shc_StrCpyUnaligned (8c067e88, storage r0/r1): 8c04ce18 Path_Make,
    8c04dc3c. **Tooling:** core/stack_uninit should count a frame address in a callee's non-standard argument
    registers (names "storage") as an escape.

**4. MISSING FIELDS.**
- LibPadDevice (s59.h): held 0x08, trigger_b 0x18, trigger 0x1a, stick_x 0x1c, stick_y 0x1e (caps 0x04 and
  type 0x30 were already there); PAD_STICK_* and PAD_RESET_COMBO defines; SDK 0x8c0b3784 named
  `LibPadDevice *pdGetPeripheral(u32 port)` (S59's request); global 0x8c0ad744 `PadSlot *g_padResetSlot`.
- PIC header: LibPicHeader already existed (s52.h); the prototype now takes it:
  `u32 *Lib_ImageDecodePic(LibPicHeader *pic, LibImageInfo *info)`.
- player+0xb8: `LIB_MOVIE_FLAGS_WORD(p)` (sdk_lib.h, 391 lines): the four flag bytes as the u32 bit-field word
  Shc_BitfieldStore updates.
- `refine.py header`: headers OK. The 6 readable files these touch verify (sync renamed the calls).

**5. Requests S34..S60** (a "Status (designer, 2026-10-15)" section in each answered file).
- SDK.json: 32 names. ldexpf, qsort (new `ShcCompareFn` typedef in sdk.h), Lib_StrCaseCmp, Lib_HostOpen,
  Lib_HostFindClose, Lib_VtxRepeatPrevTex, Sdk_BiosFont* (5), Km_GetVersionInfo, Km_StripContextPrepare /
  Commit, Km_SetBackgroundPlane, Sdk_Movie* (6, S36), Sdk_MovieSnd* (9, S37), Gd_StreamGetStat / Gd_ServerTick
  (8c0b2db8 / 8c0b315c sit in the gdFs library); global `const u32 g_hugeVal[2]` (0x8c0a3888). Descriptive
  prefixes where the real SDK name is not confirmed. Prototype order follows register storage (8c099098 is
  (path, reader); qsort is (base, count, size, compare)). 18 caller files synced and pass. 8c0703f4's
  `(void)fn_8c075850()` was changed by hand to `Lib_VtxRepeatPrevTex();`, because sync refuses a `(void)` cast on a
  void callee.
- Renames (all users renamed word by word in readable/src; sync does not rename designer renames, only raw
  names): g_fileDlgPreviewIndex -> g_libCaptureItemId, g_fileDlgPreviewPvr -> g_libWindowSkin0Pvr (S32),
  g_spriteParamB -> g_vtxAlpha (S18; wider than the clipper's near vertex), g_meshGroupState -> g_meshTriFacing
  (S17), g_sharedWorldHead -> g_ambientLight (S21, kept u32[3]: a ColorRgbF type means redoing 8 files).
- New globals: S05 0x8c0fce3c / 0x8c0fce5c `g_frameBuffer0Addr` / `g_frameBuffer1Addr`.
- Fields / types: s05.h `typedef LibMoviePlayer MovieHooks` (+ MovieHookFn = LibMovieHookFn; Movie_InstallHooks'
  field names changed by hand), DisplayModeInfo `char name[0x34]`, s30.h FontGlyph `s32 code` (3 S48 files changed by
  hand), s20.h `FONT_ENCODING_PLAIN 6`.
- Already answered: FontSheet 0x820 is `glyph_h`; 0x8c0fce00 is S02's g_texImageInMemory; S39's two raw signature
  fixes were applied in batch 27.
- Declined (optional, each needs a readable redo): S43 / S44 macro -> field switches in S03 / S07, S54's ColorRgbF
  type, S58 LIB_BOX_* -> HULL_*.
- Plus 3 more movie-sound names for 8c06d604's redo: 8c08e672 Sdk_MovieGetStreamInfo, 8c08e59c
  Sdk_MovieSndDecoderOpen, 8c08e1d0 Sdk_MovieSndRingSetup (8c06d604 synced and passes).
- Checks: `refine.py header` OK (2760 functions, 923 globals at the end); 80 affected readable files: 79 pass, 8c053a90 STALE
  (already on the redo list).

**6. Readable redo (Haiku, 2 bounded chunks of 8, 8 workers; weekly usage 98% before and after).** 16 of 16
readable, and they re-verify 16/16. 8c075258 uses g_libBg*, 8c0811fe / 8c080f10 the LibPadDevice fields, 8c06d604
LIB_MOVIE_FLAGS_WORD. The list: 8c016ff0, 8c0268a2, 8c053a90, 8c0566e6 (new prototypes); 8c01c764,
8c01c934, 8c05698a (returned 0 / the buffer instead of the callee's result: the stricter judge now compares
r0); 8c01276c, 8c050c48, 8c074f18, 8c07b0c8 (f32 -> void); 8c0811fe, 8c080f10, 8c0905f0, 8c06d604 (still
use raw offsets for the new fields).

**7. Checks.** `refine.py header`: headers OK (2760 functions, 923 globals). `coverage S34..S60`: every function has
a prototype and every global a name; 21 callees and 11 functions used as data still have no prototype (see leftovers).

**Files written:** readable/names (SDK, S01..S33, S40, S46, ...: raw_ret keys, protos, renames), readable/include
(sdk.h, sdk_lib.h, s05.h, s20.h, s30.h, s47.h, s54.h, s59.h), readable/requests (17 status sections), oracle/hints
(3 pins), matched/ + harness metas (sig_override), readable/src (the 16 redone files, the synced callers, the word
renames). No file of tooling-b28's or engine-blockers' functions was redone; sync renamed calls only.

**Leftovers.**
- Tooling: (1) core/sig_rewrite `_tail_to_value` should accept a trailing comment, then `"raw_ret": "s32"` for
  8c01c6d0 in S03.json and apply it; (2) core/stack_uninit should count a frame address in a callee's non-standard
  argument storage (Shc_StrCpyUnaligned's r0 / r1) as an escape; (3) sync-names renames raw names only: a designer
  rename of a named global (old name -> new name) has to be applied to readable/src by hand (done here word by
  word); a rename map in the registry would let sync do it; (4) sync refuses `(void)callee()` when the callee is
  now void (8c0703f4 was fixed by hand); it could drop the cast.
- Unnamed movie middleware (coverage S34..S60): 21 callees without a prototype and 11 used as data. Users:
  8c097534, 8c097452, 8c0974d8, 8c08d4ac, 8c08d540, 8c06ea36, 8c09774c, and the engine-blockers functions
  8c08d638 / 8c0923e0 (8c0923e0 can now use g_frameBuffer0Addr / g_frameBuffer1Addr).
- Open field requests (`refine.py requests`): S32 8c058dca, the record Lib_WindowItemGetValue returns (word 0x5a8);
  S36 8c08d48c (tooling-b28's) object +0x24 callback / +0x1c4.
- Optional redos, declined for usage: 8c06ae88 could read g_hugeVal; S43 / S44 field switches in S03 / S07;
  S54's ColorRgbF type for g_ambientLight (8 S21 files).
