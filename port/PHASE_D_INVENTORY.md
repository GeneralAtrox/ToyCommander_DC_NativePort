# Toy Commander phase D inventory (read-only scan of decomp/readable/src, 2541 files)

Legend: "sites" = identifier occurrences in readable/src outside the function itself (direct calls plus any
address-taken use). "stub #n" = called through a STUB in port/build/run/port.log. Guest address = file name in
readable/src. SDK names come from names/SDK.json (227 functions, 8c068030..8c0c1374).
The catalog (decomp/state/catalog.json) has 4174 functions; 2541 have readable C, 1633 do not (1393 of those unnamed).

====================================================================================================
0. GLOBAL FACTS THE PORT NEEDS
====================================================================================================
- The game never calls the Kamui strip/vertex submit API. It writes TA parameter words itself into the Kamui
  vertex buffer in RAM (r14 = write pointer). Kamui only does begin/end pass, begin/end scene and kmRender.
- r14 is a program-wide register variable (sh4_r(14)); it is the TA write pointer of the current list.
  r14 = list_start ^ PVR_ADDR_XOR (0x4c000000), set in Pvr_BeginPass. On hardware that is a store-queue address
  (0xe0......); the port km_scene.c picks list starts so the XOR gives the cached RAM address (0x8c......).
- Display default is 640x480 (DISPLAY_DEFAULT_WIDTH/HEIGHT; Display_Init writes g_screenWidth/g_screenHeight as f32).
- Km_GetVersionInfo is only checked for != 0 (Lib_DisplayDriverEnum). Kamui version in the binary: 16.3.0.
- Hardware-excluded (no readable source, catalog tier "excluded"): Pvr_SetDisplayMode 8c056e60,
  Display_InitHardware 8c056bb8, Lib_ScreenReadPixel 8c0923e0, Sys_Init 8c04e8ce, Sys_Shutdown 8c04e9e0
  (the port re-implements the first two in port/src/display_hw.c). Also no source: Mem_Fill/Zero/Copy/CopyBlocks32
  (8c04edec/8c04eed8/8c04efa8/8c04f090), Cache_WriteBack 8c0611f0, SoundRam_Write 8c049e1c,
  Sound_InitDriver 8c04a0f2, Lib_MsgBoxRun 8c077c30.

====================================================================================================
1. KAMUI 2 CALLS (every km*/Km_* the game references)
====================================================================================================
Format: Name(args) | addr | sites | main callers | argument meaning
--- display / device ---
kmSetDisplayMode(mode,bpp,dither,aa) | 8c06bf7c | 2 | Display_ApplyMode 8c056d40, Display_SetAltMode 8c056db4 |
   mode = Kamui code from g_displayModeTable via Display_FindModeCode(w,h,altflag); bpp code 0=565 (16/default), 1=555 (15), 4=888 (24), 5=8888 (32);
   dither = cfg.flags&0x200, aa = cfg.flags&0x400. [stub #3]
Km_InitDevice(flags) | 8c06be60 | 0 | (inside excluded Pvr_SetDisplayMode) | [stub #1]
Km_SetCallback11(fn) | 8c06bd70 | 0 | (excluded code) | slot 11 callback gets KmLinesArg; Display_SelectLines 8c056b56 is that fn
   (picks 496/512/528/544/560 line mode from cfg.flags, sets g_frameBufferHeight, g_frameBufferYScale = H/cfg.height). [stub #2]
Km_SetCallback(slot,fn,arg) | 8c06bd24 | 1 | Frame_SetVblankCallback 8c04c00c (Game_Main) | slot 8 = vblank callback = Debug_SetBorderColorForState, arg &g_frameCallbackState. [stub #22]
kmSetBorderColor(argb) | 8c06bd4c | 1 | Gfx_SetBorderColor 8c04c06c | ARGB border colour (cfg.border_color default 0xff000000). [stub #4]
Km_AdjustDisplayPosition(x,y) | 8c06ba24 | 1 | Display_SetPositionVSync 8c04c024 | screen shift, called after Km_WaitVSync
Km_WaitVSync() | 8c06c090 | 4 | Display_SetPositionVSync, Fs_Init, Screen_ReadFrameBuffer 8c056a0a, Pvr_CheckListOverflow | blocks until the next vblank
Km_GetVersionInfo(info) | 8c087df4 | 1 | Lib_DisplayDriverEnum 8c0734a0 | fills version info, game only tests != 0. [stub #6]
Km_StubNotImplemented(flag,out) | 8c06bd88 | 1 | Pvr_SetOption 8c058012 (Game_RunFrame, arg group9_on) | no-op in Kamui, result ignored
Km_GetFrameBufferSurface(KMSURFACEDESC*) | 8c06bd98 | 1 | Screen_ReadFrameBuffer | surface of the displayed buffer; Km_ReadSurface then copies it out (screenshot)
--- scene / pass / render ---
kmBeginScene(&g_kmConfig) | 8c06c278 | 1 | Pvr_BeginScene 8c057514 (= g_frameBeginFn; also Pvr_BeginSceneFullClip/Replay/DrawRenderTexture) |
   returns 0 = ok, then Pvr_BeginPass runs. g_kmConfig (8c0a79d4, 0x1f8 bytes): 2 frame buffers, 4 MB texture memory (0x400000), 0x1000/0x400 texture structs, 2 vertex banks, 1 pass.
kmBeginPass(&g_vertexBuffer) | 8c06c11c | 1 | Pvr_BeginPass 8c0574a0 | fills KMVERTEXBUFFDESC.list_starts[5]; game stores start^0x4c000000 into g_listPtrs
kmEndPass(&g_vertexBuffer) | 8c06c444 | 3 | Pvr_CheckListOverflow, Pvr_EndPass 8c0579ce, Pvr_EndSceneToTexture | pass++; Pvr_EndPass first stores each list final write ptr back into the buffer words (top 6 bits kept)
kmRender(flip) | 8c06cc48 | 4 | Frame_End 8c057a5c (passes 0), Frame_Finish 8c057a86 (passes present==0), Pvr_CheckListOverflow (1) | returns a render id -> g_lastRenderId; Pvr_WaitRenderDone polls Km_GetTextureStatus(id)
kmEndScene(&g_kmConfig) | 8c06ca60 | 4 | Frame_End, Frame_Finish, Pvr_CheckListOverflow, Pvr_EndSceneToTexture | ends the scene (port: next vertex bank)
Km_SetClipRect(x0,y0,x1,y1) | 8c06cb80 | 1 | Pvr_SetClipRect 8c058466 (callers Pvr_BeginPass 0,0,0x280,0x1e0; Viewport_UpdateCamera; Hud_DrawSpareViewport; Pvr_BeginSceneFullClip) |
   pixel rect, y scaled by g_frameBufferYScale; the game ALSO writes TA user-tile-clip commands (section 2). [stub #7, 2762 calls]
Km_GetQueueStatus(id) / Km_GetFrameCounter() | 8c06bbfc / 8c06bbf0 | 1 each | Pvr_TextureQueueBusy 8c04bfe0 (7 callers: Texture_ReadPixels, Texture_Upload, Frame_BeginWithSnapshot, Movie_DrawFrame ...) | busy-wait until the render queue is idle
Km_GetTextureStatus(id) | 8c06cbe4 | 3 | Movie_DrawFrame 8c04c230, Pvr_WaitRenderDone 8c057ac0 (Splash_Show, Movie_PlayCutscene, Ghq_FreeScene), Pvr_DrawRenderTexture | polls a render/texture id until done
Km_RenderToTexture(surf,mode=1) | 8c06ccc4 | 1 | Pvr_EndSceneToTexture 8c057dd2 | render-to-texture; that wrapper has 0 callers (dead in this build)
--- textures ---
kmCreateTextureSurface(surf,w,h,type) | 8c06cf44 | 1 | Texture_CreateSurface 8c0585fc | type = formatCode | 0x900, or | 0xb00 for non power-of-two; formatCode 1=565 (no alpha), 0=1555 (1 bit), 2=4444; or the PVRT header word (LibImageInfo.unknown_1c) for .pvr files. [stub #11, 705 calls]
Km_SetFlag8Value(width) | 8c06cb9c | 1 | Texture_CreateSurface | stride width, set right before kmCreateTextureSurface for non-pow2 images
kmLoadTexture(surf,pixels) | 8c06d144 | 4 | Texture_Upload 8c058abc, Texture_LoadImage 8c0589cc, Texture_UploadArgb 8c058b48 | pixels already in the surface format (Texture_ConvertPixels makes 565/1555/4444 from ARGB8888; PVRT data uploaded as stored); Cache_WriteBack first. [stub #12, 705 calls]
kmFreeTexture(surf) | 8c06cff0 | 1 | Texture_FreeSurface 8c058d26 | [stub #16]
Km_ReadSurface(dst,surf) | 8c06d028 | 2 | Screen_ReadFrameBuffer, Texture_ReadPixels 8c058bd8 | readback (screenshots / texture pixels)
--- fog ---
kmSetFogTable(f32 *table) | 8c06b9ac | 2 | Fog_Apply 8c052218, Fog_ApplyDefault 8c052196 | density table built by Fog_BuildTables (Lib_FogComputeTable uses powf). [stub #13]
kmSetFogTableColor(0,0,0,0,argb) | 8c06ba08 | 2 | same | fog colour ARGB (default 0xff000000); 667 calls in the log. [stub #14]
kmSetFogDensity(reg) | 8c06b994 | 2 | same | FogSetup.density_reg. [stub #15]
   Fog bits in the TSP: PVR_TSP_FOG_TABLE 0x0 (Fog_Apply) / PVR_TSP_FOG_NONE 0x00800000 (Fog_ApplyDefault), patched into g_meshHeaders[0..4].
--- background plane / strip context ---
Km_StripContextPrepare(ctx) | 8c08cdec | 1 | Lib_GfxResetWithBgColor 8c075258 (= g_gfxResetFn; Game_Main passes 0xff000000) | builds a strip context for the background plane. [stub #8]
Km_StripContextCommit(ctx) | 8c0898d8 | 1 | same | [stub #9]
Km_SetBackgroundPlane(&g_libBgPlane,0) | 8c089a04 | 1 | same | background plane (colour from the ARGB arg), flags 0. [stub #10]
--- NOT used by the game (checked) ---
   kmSetPaletteMode/Data or any palette call, kmSetUserClip, kmProcessVertexRenderState, kmStartStrip/kmSetVertex*, kmSetTextureSurface, kmSetWaitVsyncMode.
   The vsync interval goes through the game own Gfx_SetVsyncInterval 8c04c048, which writes g_kmDriverState.vsync_wait = frames-1 directly
   (sites: Game_RunFrame x3, Game_RequestRestart, Game_ResetExitState).
Display mode table g_displayModeTable 8c0a7880 (17 x 5 words: km_mode,w,h,cable,flag):
   0x31 640x480 c1 | 0x00 320x240 c0 | 0x04 320x240 c0 f1 | 0x10 640x240 c0 | 0x14 640x240 c0 f1 | 0x34 640x480 c0 f1 |
   0x02 320x240 c2 | 0x06 320x240 c2 f1 | 0x12 640x240 c2 | 0x16 640x240 c2 f1 | 0x28 320x480 c0 | 0x24 320x480 c0 f1 |
   0x38 640x480 c0 | 0x2a 320x480 c2 | 0x26 320x480 c2 f1 | 0x36 640x480 c2 f1 | 0x3a 640x480 c2.
   flag = cfg.flags & 0x4000 (cable 1 ignores it); cfg.flags 0x7c0000 OR 0x40 into modes 0x32/0x36/0x3a; 0x800000 clears bit 0x08.
DisplayConfig defaults (0x48 bytes at g_displayConfig): bpp 16, size 0 -> 640x480, fog 0xff000000, border 0xff000000,
   list sizes opaque 0x4e20, translucent 0x4e20, punch 0x2710 (mod lists 0 = off). Port log: vertex buffer 8c147284, 2 banks of 2,144,416 bytes.

====================================================================================================
2. TA PARAMETER WRITERS (PowerVR direct) AND WRITE-POINTER TRACKING
====================================================================================================
2.1 Pointer discipline
- r14 = write address of the active list. g_listPtrs (PvrListPtrs: opaque 0x00, translucent 0x04, punch_through 0x08, opaque_mod 0x0c, trans_mod 0x10;
  0 = list unused) holds each list saved pointer; g_curListPtr points at the field of the list r14 belongs to.
- Pvr_BeginPass 8c0574a0: g_listPtrs.{translucent,opaque,punch} = VB_LIST_START(i)^0x4c000000 (mod lists only if cfg size != 0);
  r14 = opaque; g_curListPtr = &g_listPtrs.opaque; then Pvr_SetClipRect(0,0,640,480).
- Lib_VtxListSelect{Opaque 8c07552c, Translucent 8c07553c, PunchThrough 8c07554c, OpaqueMod 8c07555c, TransMod 8c07556c}:
  *g_curListPtr = r14; g_curListPtr = &g_listPtrs.X; r14 = g_listPtrs.X. Callers: Mesh_SetupGroupHeader, PvrHeader_Submit, Pvr_SetClipRect.
- Pvr_EndPass 8c0579ce stores r14 into the active list field, runs Pvr_CheckOverflows (512 byte margin), then kmEndPass.
- Many writers are "r14 frame" style: r14 is both input and output (sh4_set_r(14, r14+size)); readable C re-asserts it with sh4_set_r(14, sh4_r(14)).
  Frame sizes: 0x20 bytes for most vertices/headers, 0x40 for float textured vertices and modvol triangles, 0xc0 for the clip block.
- Pvr_EmitListClip 8c058402 and PvrVertex_WriteColor 8c058360 build blocks AT/BELOW r14 and write only selected words, so stale words
  of earlier blocks stay in the 32-byte slots (hazard for a TA parser that does not clear them).
- Lib_VtxRepeatPrevTex 8c075850 (SDK.json name, no readable source): reads the previous 0x40-byte vertex at r14-0x60 THROUGH r14^0x6c000000
  (store-queue form -> cached 0x8c mirror), copies it to r14-0x40..r14 and r14 += 0x40 (repeats a vertex to restart a clipped strip).
  In the port r14 is already cached, so ^0x6c000000 would land in the SQ area: this routine needs a port override.

2.2 Writers (name | addr | sites | callers | TA words written)
PCW constants: 0xe0000000 vertex, 0xf0000000 vertex end-of-strip, 0x20000000 user tile clip. Header PCW comes from PvrPolyHeader.
g_pvrHeaderTemplate 8c0a782c = {pcw 0x808e0000, isp 0xc0000000, tsp 0x948824c0, tex 0}; g_meshHeaders 8c0a7708 = 5 headers
(FLAT_OPAQUE, FLAT_TRANSLUCENT, TEX_OPAQUE, TEX_PUNCHTHROUGH, TEX_TRANSLUCENT); g_pvrHeaders = NO_DEPTH/ALPHA/GOURAUD variants built by PvrHeaders_InitAll.
Polygon headers (0x20-byte frame):
 PvrHeader_Submit 8c0553fc | 58 sites/50 fns (Effects_Draw, Lib_WindowDrawItemFrame, Draw_TexturedRectUvNoDepth ...) | chooses the list from alpha class (blend, texture has_alpha, shading), sets PCW list bits, Lib_VtxListSelect*, Lib_PolyHeaderEmit
 Lib_PolyHeaderEmit 8c07557c | 2 | Mesh_SetupGroupHeader, PvrHeader_Submit | ta[0]=pcw, ta[1]=isp, ta[2]=tsp (texture tsp_size bits OR-ed in), ta[3]=tcw only when PCW texture bit set; r14 += 0x20
 PvrHeader_Init* 8c0550c8..8c05530c (13 variants Flat/Gouraud/Textured/Alpha x NoDepth, ~25 sites; PvrHeaders_InitAll) | fill a PvrPolyHeader from the template (ISP depth mode/zwrite, TSP alpha/filter, PCW gouraud/texture)
 Mesh_SetupGroupHeader 8c05355a | 1 | MeshNode_DrawGroups | edits PCW colour-type bits (0 packed for emit set 3, 1 float for sets 0-2; spec 0x1a02), TSP filter/flip/alpha, dst blend 1 (additive) or 5 (inv src alpha), shadow bit 0x80
Vertices (para type 7):
 PvrVertex_WriteColor 8c058360 | 22 sites/19 fns | type 0 packed untextured: pcw,x,y,z,..,argb at +0x18; r14 += 0x20
 PvrVertex_WriteTex 8c0583a6 | 23/20 | type 3 textured packed: pcw,x,y,z,u,v,base argb,offset argb (floats copied as bits); r14 += 0x20 (PVR_VERTEX_SIZE)
 PvrVertex_WriteTexAttr 8c0583d2 | 0 direct (via set-3 emitters) | same layout, pcw fixed 0xe0000000, attr words (offset,base,u,v)
 Draw_PutLineVertex 8c058382 | 4/1 | Draw_LineProjected | type 0 line vertex: 0xe0000000,x,y,w(inv depth),..,color at +0x18
 Lib_VtxEmitColorF 8c075768 | 4/1 | Effects_Draw (+ emitters) | type 1 float colour: pcw,x,y,z,a(g_vtxAlpha),r,g,b
 Lib_VtxEmitColorAF 8c07579c | 8/4 | Lib_ClipStripColor* | type 1: pcw,x,y,inv_w,a,r,g,b (screen space)
 Lib_VtxEmitTexF 8c075810 | 10/4 | Lib_ClipStripTex* | 0x40 bytes: pcw,x,y,inv_w,u,v,pad,pad, base a,r,g,b, offset a,r,g,b (float colours)
 Lib_VtxEmitTexQuad 8c075898 | 3/2 | Sprite_DrawQuad 8c066388, Sprite_DrawQuadRotated 8c0661f4 | textured quad strip
 PvrVertex_Send{Color,ColorEnd,Tex,TexEnd}[Copy] 8c014d28..8c0555b8 | ~13 | Hud_*, Draw_GouraudRectAlpha, Text_DrawOutlined | wrappers choosing pcw 0xe0000000 or 0xf0000000
 Lib_SpriteDraw 8c074c0c, Lib_DrawStrip4/6/Triangle 8c08ff2c/8c08fd64/8c08ffca, Lib_DrawColorVertex(End) 8c08f196/8c08f1c4 | 4/6-vertex strips via PvrVertex_WriteTex/WriteColor (window, bevel, msgbox, FPS code)
Modifier volumes (opaque_mod / trans_mod lists):
 Pvr_EmitModifierTriangle 8c058562 | 1 | Lib_ModVolEmitPoly 8c072fa8 | [0]=0xf0000000, a at +4, b at +0x10, c at +0x1c (3 floats each); r14 += 0x40
 Lib_ModVolBegin 8c0755aa / Lib_ModVolEnd 8c07564c | 1 / 2 | MeshNode_DrawModVol 8c05cf50 | header (pcw,isp,tsp[,tcw]) to the opaque_mod list (and trans_mod when used); End moves the last 2 triangles up one block, writes the header before them, copies to opaque_mod (Mem_CopyBlocks32)
Clip commands:
 Pvr_EmitListClip 8c058402 | 5/1 | Pvr_SetClipRect | pcw + 3 zero words, then 0xf0000000 + float constants (-1.5,-1,0.1,-0.5,-1,0.1,-0.5,-0.5,0.1,-1.5,-0.5) as a dummy triangle, then 0x20000000 (user tile clip) at +0xa0 with x0,y0,x1,y1 at +0xb0..+0xbc; r14 += 0xc0
 Pvr_SetClipRect 8c058466 | 4/4 | Viewport_UpdateCamera, Hud_DrawSpareViewport, Pvr_BeginPass, Pvr_BeginSceneFullClip | one clip command per list in use (Lib_VtxListSelect* each) plus Km_SetClipRect
Strip clipping against the near plane: Lib_ClipStripColor*/Tex* 8c06fd38..8c0707d4 (17 fns; entry via Effects_Draw: Lib_ClipStripEndColor/EndTex) with Lib_VtxLerp{ColorF,TexAttr,TexAttrAlpha} 8c074e3c/8c074e84/8c074f18.
2D helpers feeding these writers (screen pixels): Draw_FlatRect 8c0511a2 (27 sites/13 fns), Draw_RectStrip 8c0512d0 (10/7), Draw_GouraudRect 4/2, Draw_TexturedRect* 3, Sprite_DrawAtLayer 11/6, Font_Draw* 13, Text_Draw 3, Draw_Line2D 11/6, Draw_Line3D 26/4, Draw_Disc 4.
Vertex types seen: 0 packed untextured (lines, flat rects, HUD), 1 float colour untextured (lit meshes, clipped strips), 3 packed textured (sprites, text, HUD, set 3 meshes), 5 = 0x40-byte float colour textured (clipped 3D strips).
Not found: intensity vertices (PVR types 7/8), sprite parameters (types 15/16), 16-bit UV vertices (types 4/6) (PVR_PCW_UV16 0x4 is really the Offset bit).

====================================================================================================
3. INDIRECT MESH EMITTERS fn_8c071742, fn_8c071c18, fn_8c0721d8, fn_8c0728c8 (NO READABLE SOURCE, NO NAME)
====================================================================================================
Table: g_meshEmitSets 8c0a7758 (const MeshEmitSet[4], each {untextured, textured, textured_alt}); the 12 words read from 1GUTH.BIN:
  set0 (mode&3==0): 8c070bbe , 8c071130 , 8c071130
  set1 (mode&3==1): 8c071742 , 8c071c18 , 8c0721d8
  set2 (mode&3==2): 8c07270c , 8c0728c8 , 8c0728c8
  set3 (mode&3==3): 8c072ae8 , 8c072c24 , 8c072df4
  index = MeshNode_DrawGroups mode & 3 (bit 0 = MESH_DRAW_LIT, bit 1 comes from node->flags bitfield spec 0x1c02).
  So the four asked-for functions are 4 of 10 distinct emitter entry points; the other six are equally missing.
Selection: Mesh_SetupGroupHeader stores one into out_fn: untextured when the group has no texture; textured when g_meshLightTexFn == Lib_MeshLightTexAlt, else textured_alt.
  MeshIter_NextGroup 8c060cc4 (callers MeshNode_DrawGroups, MeshNode_LightVertices, MeshNode_DrawModVol, MeshNode_GetScratchSize, Menu_DrawLevelEntry) calls it once per polygon.
Callers (indirect only; catalog callers = 0): MeshNode_DrawGroups 8c05ce7c <- MeshNode_Draw 8c05d42c (10 sites/8 fns: Entity_DrawBody, WorldObject_Draw, Projectile_Draw,
  World_UpdateFrame, MeshNode_DrawShared ...) and MeshNode_DrawPrelit 8c05d386 (Entity_DrawBody). MeshNode_DrawShared 8c028f6a has 38 sites in 19 front-end/HUD fns.
Calling contract (MeshPolyFn): void fn(const MeshVertRef *verts, const f32 *uvs, s32 count)
  verts = u16 pos_index, u16 normal_index per vertex; uvs = 2 f32 per vertex or NULL (group without MESH_GROUP_UV); count = 3, 4 or n.
  Globals the emitters read: g_meshScreenPoints 8c0fc390 (screen points, w = inv depth), g_meshPositions 8c0fc38c, g_meshNormals 8c0fc394, g_meshScratchBase 8c0fc39c
  (prelit colour words), g_meshColorFn 8c1127e4 (UV/colour rewrite hook), g_meshVertexFns[3] (Lib_MeshTriTest0/1/2 or the Store variants), g_vtxAlpha, g_curMaterial.
  They write float-colour vertices with Lib_VtxEmitColorF / 8c0757c8 / Lib_VtxEmitTexF (sets 0-2) or PvrVertex_WriteTexAttr / Draw_PutLineVertex (set 3, packed colour);
  restart clipped strips with Lib_VtxRepeatPrevTex 8c075850, interpolate with Lib_VtxLerpTexAttr 8c074e84; end strips with 0xf0000000.
Evidence per function (size, callee/global references from jsr targets):
  8c070bbe 1172 B  g_meshScreenPoints, Lib_VtxEmitColorF, Lib_VtxLerpTexAttr   (set0 untextured)
  8c071130 1306 B  g_meshScreenPoints, g_meshColorFn, 8c0757c8, RepeatPrevTex   (set0 textured + alt)
  8c071742 1026 B  g_meshScratchBase, Color_UnpackRgb, Lib_VtxEmitColorF        (set1 untextured, prelit colours)
  8c071c18 1222 B  g_meshNormals, Color_UnpackRgb, 8c0757c8, RepeatPrevTex     (set1 textured)
  8c0721d8 1230 B  g_meshScreenPoints, Color_UnpackRgb, 8c0757c8, RepeatPrevTex (set1 textured_alt)
  8c07270c  414 B  g_meshPositions, Lib_VtxEmitColorF                            (set2 untextured)
  8c0728c8  510 B  g_meshPositions, g_meshColorFn, 8c0757c8                      (set2 textured + alt)  hot: 257,610 stub calls in the port log
  8c072ae8  296 B  Draw_PutLineVertex, g_meshScratchBase                         (set3 untextured, line vertices)
  8c072c24  436 B  PvrVertex_WriteTexAttr, g_meshColorFn, g_meshNormals          (set3 textured)
  8c072df4  408 B  PvrVertex_WriteTexAttr, g_meshColorFn                         (set3 textured_alt)
Port log: stub #35 8c0728c8 (257,610 calls), #36 8c0721d8 (8,022), #37 8c071c18 (8,064), #38 8c071742 (996). The other six were not yet hit in that run.
Neighbouring names in 8c070000-8c073000 (all with readable source): Lib_ClipStripColorVertex3 8c07004e .. Lib_ClipStripEndTex 8c07086c (12 fns), Lib_MeshTriTest1 8c0708d8,
  Lib_MeshTriTest2 8c070934, Lib_MeshTriTest0Store 8c070a4e, Lib_MeshTriTest1Store 8c070a6e, Lib_MeshTriTest2Store 8c070a7e, Lib_MeshTriTest0 8c070ac0, then a GAP of 15 functions
  8c070b30 8c070bbe 8c0710a0 8c071130 8c0716b4 8c071742 8c071b88 8c071c18 8c072148 8c0721d8 8c07270c 8c0728c8 8c072ae8 8c072c24 8c072df4
  (8c070b30/8c0710a0/8c0716b4/8c071b88/8c072148 are 142-144 B with 1 caller each = small helpers of their big neighbour), then Lib_ModVolEmitPoly 8c072fa8 (readable).
  Related unnamed leaf 8c0757c8 (62 B, pure FPU, 4 callers) sits beside Lib_VtxEmit*; 8c075850 Lib_VtxRepeatPrevTex is in SDK.json without source.
  None of these are listed in OPEN_FUNCTIONS.md: nothing calls them directly, they are reachable only through g_meshEmitSets.

====================================================================================================
4. TEXTURE FORMAT / TCW BUILDING AND PALETTE RAM
====================================================================================================
Palette RAM (0xa05f9000): NO writes anywhere in readable/src (grep for 0xa05f.. = 0 hits; the only 0xa0.. literal is a window colour in Lib_MsgBoxAsk).
  No palettised textures are used: Lib_ImageDecodePvr 8c092220 accepts pixel types ARGB1555(0), RGB565(1), ARGB4444(2) and 4 (accepted with 0 channel bits),
  and rejects data formats 05,06,07,08,0B. (Bmp_Load4bpp 8c033600 is VMU icon code, not PVR.)
Texture path:
  Texture_LoadImage 8c0589cc / Texture_UploadArgb 8c058b48 -> decoded LibImageInfo -> Texture_CreateSurface -> kmLoadTexture.
  Lib_ImageDecodePvr: optional GBIX chunk skipped (data[1]+8), PVRT header at +8: low byte = pixel format, next byte = data format,
    width/height u16 at +4/+6, pixels stay in the file (info.rawFlag points at them); info.punchThrough = alpha class (0 none, 1 one bit, 4 four bit),
    info.unknown_1c = the whole header word (becomes the Kamui texture type).
  Texture_ConvertPixels 8c05881e: ARGB8888 -> 16 bit (alpha_bits 0 = 565 masks f800/07e0/001f, 1 = 1555 8000/7c00/03e0/001f, else 4444 f000/0f00/00f0/000f).
  Texture_CreateSurface 8c0585fc builds the words in SpriteTexture:
    formatCode: punchThrough 0 -> 1 (RGB565, has_alpha NONE); 1 -> 0 (ARGB1555, 1BIT); else 2 (ARGB4444, 4BIT)
    type = formatCode | 0x900 (KM_TEXTYPE_TWIDDLED), or the PVRT header word when present; non pow2 size: type |= 0xb00 and Km_SetFlag8Value(width)
    (macro names are swapped vs Kamui KM2ENUM: 0x900 is the RECTANGLE (linear) type, 0xb00 the STRIDE type; twiddled/VQ data only arrives through the PVRT header word)
    tex.tsp_size: u size code (Texture_SizeCode: 16..1024 px -> 1..7; 0 otherwise) stored with Shc_BitfieldStore spec 0x1a03 (bits 5:3) and v code with 0x1d03 (bits 2:0)
    tex.tcw = surface.flags & 0xc6000000 (mip, VQ, scan order, stride bits)
              | pixel format (surface word +0x10, bits 29:27) in TCW bits 29:27 (spec 0x203)
              | vram address >> 3 in bits 20:0 (spec 0xb15; TEX_VRAM_ADDR = surface+0x24)
    TCW pixel format values used: 0 ARGB1555, 1 RGB565, 2 ARGB4444 (no YUV422, no bump, no pal4/pal8).
  KMSURFACEDESC lives at SpriteTexture+0x08 (TEX_SURFACE); mem_size = surface+0x1c; g_textureMemUsed accumulates it. Texture memory is a 4 MB Kamui-managed area (cfg 0x400000).
  The only places TCW and tsp_size enter the TA stream: Lib_PolyHeaderEmit, Lib_ModVolBegin, Lib_ModVolEnd (header word 2 gets texture->tsp_size spliced in, word 3 = texture->tcw).
  Other TSP bit stores in Mesh_SetupGroupHeader (specs 0x1404 filter/flip, 0xc01 keep list, 0xd04, 0xb01 use-alpha) are plain TSP field edits.
  Render-to-texture: Pvr_EndSceneToTexture / Pvr_DrawRenderTexture 8c057f20 / Pvr_FreeRenderTexture have 0 callers. Movie path: Movie_DrawFrame 8c04c230 uploads a decoded frame
  and draws a 640x480 textured 4-vertex strip (UV max g_movieUMax/g_movieVMax), waiting with Km_GetTextureStatus.

====================================================================================================
5. MAPLE / PERIPHERAL
====================================================================================================
Name | addr | sites | callers | meaning
 pdInitPeripheral(logic,recv,send) | 8c0b3288 | 0 | (excluded Sys_Init) | [stub #5]
 pdExecPeripheralServer() | 8c0b367e | 2 | Pad_PollAll 8c066ada, Lib_InputInit | maple server tick, once per poll; [stub #17, 2740 calls]
 pdGetPeripheral(port) | 8c0b3784 | 3 | Lib_PadRefresh 8c080f10, Lib_PadReadSlot 8c0811fe, Lib_PadGetName 8c08133a | port ids g_padPortIds = 0,6,12,18 (Maple A..D); returns PDS_PERIPHERAL* or NULL; [stub #18, 21,916 calls]
 pdExitPeripheral() | 8c0b37a8 | 0
 pdVibMxIsReady(port) | 8c0bae40 | 6 | Rumble_DetectPorts, Rumble_CheckPort, Rumble_Start, Rumble_Update | port = unit values 1/2, 7/8, 0x0d/0x0e, 0x13/0x14 (the two jump-pack sockets of each controller); [stub #23, 21,920 calls]
 pdVibMxStart(port,PDS_VIBPARAM*) | 8c0baeaa | 3 | Rumble_Start 8c066cb8, Rumble_StartPreset, Rumble_Update | param {unit = 1 (RUMBLE_VIB_UNIT), flag 0, power s8, freq u8, inc 0}; start_time = g_gameTime + g_rumbleDelay (0x64 at boot)
 pdVibMxStop(port) | 8c0baed8 | 1 | Rumble_Stop 8c066e1a (from Players_UpdateControls, Rumble_StopPorts); Rumble_StopAll 8c049820 (Game_EnterPause, Game_ResetExitState, Game_Shutdown, Game_RunFrame)
 pdVmsLcdIsReady(port) | 8c0b627c | 2 | VmuLcd_PollPorts 8c0671b0 | [stub #20, 21,912 calls]
 pdVmsLcdGetDirection(port) | 8c0b6160 | 1 | VmuLcd_GetRotation 8c06717e | LCD rotation
 pdVmsLcdWrite(port,bitmap,rotation) | 8c0b61cc | 2 | VmuLcd_UpdateAll 8c06736a (Menu_UpdateVmuLcds 8c028726, Save_Init) | one LCD bitmap per socket (port_a else port_b)
 Backup/VMU files: buInit 8c0b0780 (Vmu_Init; stub #19), buFindFirstFile/NextFile, Bu_FindFile/GetFileInfo/GetFileSize/CheckBusy/GetDiskInfo, buLoadFile 8c0b113c, buSaveFile 8c0b1194,
   Bu_DeleteFile, Bu_FileOp10: all through Vmu_* 8c0670f4..8c067a00 and Save_*.
 syCblCheck() | 8c0b0758 | 3 | ScreenMargins_SetDefaults 8c027ef4, Sys_ReadConfig | VGA cable test: margins 4 px (VGA) else 0x12/0x22
 Sy_Cfg* (sound mode, country, language, broadcast) | Sys_ReadConfig, Sound_SetStereo
 Not used: pdKbd*, pdMouse* (Mouse_Update 8c054df8 is a pad-driven cursor), pdTmr*, pdVibIsReady/pdVibStart (only the Mx easy API).
PDS_PERIPHERAL fields the game READS (LibPadDevice in s59.h). dreamcast-docs sg_pad.h layout for reference: id@0 support@4 on@8 off@c press@10 release@14 r@18 l@1a x1@1c y1@1e x2@20 y2@22 old@24 info*@28.
 +0x04 caps (copied to PadSlot.caps)                  [sg_pad support]
 +0x08 held button mask                               [sg_pad on]; press/release (+0x10/+0x14) are NOT read: Pad_PollSlot derives pressed/released from held before/after
 +0x18 trigger_b u16 0..255 -> PadSlot.trigger_b      [sg_pad r]
 +0x1a trigger u16 0..255 -> PadSlot.trigger          [sg_pad l]
 +0x1c stick_x s16 -128..127, +128 -> Math_LerpProgress -1..1   [x1]
 +0x1e stick_y s16, flipped (1 up .. -1 down)         [y1]
 +0x24 name char* -> Lib_PadGetName
 +0x30 type: u32* , *type copied to PadSlot.type (0 = none) in Lib_PadRefresh, Pad_IsCompatible
 x2/y2 (+0x20/+0x22) not read.
 MISMATCH: the game wants a name pointer at +0x24 and a type pointer at +0x30; sg_pad.h of dreamcast-docs has old@0x24 and info*@0x28 (struct 0x2c bytes).
   The port pdGetPeripheral must fill the layout the game reads (record at least 0x34 bytes), not the public header.
 Stick digital bits added to held: LEFT 0x40000000, RIGHT 0x80000000, UP 0x10000000, DOWN 0x20000000 (|axis| > 2/3).
 Soft reset combo B|A|START|Y|X sets g_exitRequest bit 0 (g_padResetSlot).
 Per frame: App_RunFrame -> Clock_Update -> App_PollRunning (g_padsPolled=0; Mouse_Update; Gd_RefreshDriveStatB; exit poll) -> Game_RunFrame -> Rumble_Update -> Input_UpdatePlayers
   (Pad_GetStatus; Pad_PollAll -> pdExecPeripheralServer + g_padReadFn = Lib_PadReadSlot per present slot). 4 pad slots (PAD_SLOT_COUNT); type bit 0x80000000 = absent, not polled.
 Other counts: Lib_PadRefresh 2 sites, Pad_PollAll 7, Pad_GetStatus 2, Rumble_Start 6 (Collision_RumbleOnImpact, Unit_RumbleOnDamage, Unit_RumbleBonusTime, Unit_RumbleTap ...), Rumble_StopAll 4.

====================================================================================================
6. TIMING / SIMULATION TICK / MAIN LOOP
====================================================================================================
Main loop: Game_Main 8c02796a (Sys_Init, Launcher_Init, Display_Init, Splash_Show, World_InitAll, Sound/Cdda init, Menu_InitWorld, Clock_Update) ->
  g_mainLoopFn(Game_RunFrame) = App_MainLoopEntry 8c058002 -> App_MainLoop 8c04f258:
     while (quit == 0) { while (App_RunFrame(g_mainLoopFrameFn) == 0) {} quit = App_ConfirmQuit(); }
  App_RunFrame 8c04f21a: Clock_Update(); running = App_PollRunning(); if (frames on) frame(running); returns 1 when the frame function returns 1 (Game_RunFrame returns 1 to quit).
  App_Idle 8c04f1fe also calls Clock_Update. Clock_Update callers: Splash_Show, Game_Main, Menu_FadeOutLoadingScreen, App_Idle, App_RunFrame, Clock_Resume.
  Game_RunFrame(f32 step, u32 passthrough) 8c0271f0: `step` is in practice the `running` value (1) from App_RunFrame, NOT a time delta; it is only passed down
  (Scene_Update -> Units_UpdateTrackBodies / World_StepPhysics -> Unit_UpdateKind10/11/12). The real dt is the global g_timeStep.
The simulation tick is a VARIABLE timestep in milliseconds, not locked to the vblank count:
  Clock_Tick 8c04f380: Sy_TimerGetCount() (8c0b497e, SH4 TMU) -> g_clockMs; CLOCK_TIMER_HZ = 781250 (1.28 us/tick) with g_timerRemainder carry;
     every CLOCK_FPS_WINDOW_MS (1000 ms) g_fps = window / frames (g_frameCount incremented in Frame_Finish/Frame_End); g_blinkOn toggles every g_blinkPeriod (400 ms).
  Clock_Update 8c04f42e (skipped while g_clockPauseCount != 0): g_frameTicks = g_clockMs - g_lastFrameMs (u32 ms); g_timeStep = (f32)g_frameTicks; g_gameTime += g_frameTicks.
  Clock_Init calls Sy_TimerStart + Sy_TimerGetCount; Clock_Pause/Resume/Save/Restore keep a 5 deep stack of {game_time, frame_ticks}; Timer_Reset/Lap/TicksToSeconds are helpers.
  Pacing: Kamui vsync wait via the game own Gfx_SetVsyncInterval(n) = driver->vsync_wait = n-1: n=2 while a scene runs (Game_RunFrame: scene set; leaving pause) = 30 Hz,
  n=1 while paused (60 Hz). Set in Game_RunFrame (3 sites), Game_RequestRestart, Game_ResetExitState, only when g_renderMode == RENDER_MODE_PVR. kmBeginScene / kmRender provide the blocking.
  So dt is about 33 ms in gameplay and about 16 ms in pause/menus; the game is dt driven and tolerates any rate within the substep rule below.
Consumers (my scan): g_timeStep 38 uses/15 fns (RigidDynamics_Integrate 12, Demo_PlayFrame 6, World_StepPhysics 3, Level_Begin, Unit_AnimateTreads, Entity_StabilizeBody, Anim_DispatchEvents, Mouse_Update, Scene_Update (1/dt for Doppler), ...);
  g_frameTicks 18 uses/10 fns (Projectiles_Update 4, World_StepPhysics 4, Level_Begin, Demo_PlayFrame, Scene_Update, Game_RunFrame (Cdda_Update only when != 0), Clock_*);
  g_gameTime 223 uses/113 fns (menu/HUD/AI/pickup timers, rumble start_time, demo time).
  World_StepPhysics 8c03767e splits the frame: frame_ticks <= 24 ms -> 8 ms substeps, count = frame/8; else 3 substeps of frame/3 ms; leftover kept in g_substepRemainder;
     g_timeStep /= substep_count and g_frameTicks = frame/count while stepping (restored after); Physics_UpdateListB / Units_UpdateListB / Units_ControlListB / World_CollideListB run once per substep.
  Demos (Demo_PlayFrame 8c040bf6, game mode 2) replace the clock: g_timeStep is READ from the demo stream (DemoFrame_ReadFloat); after the recording ends the frame is fixed (FIXED_FRAME_MS = 8).
  Scene_Update 8c01910c: srand(13) when g_gameMode != 0 (demo/attract); runs Slots_RunScripts, World_RunEntityFrames, Units_UpdateTrackBodies, World_StepPhysics, ... Projectiles_Update, Tracers_Update;
     sound/HUD animation only when g_frameTicks != 0.
Port implication: Sy_TimerGetCount/Sy_TimerStart (no readable source) must return a monotonic 781250 Hz counter. The port maps Km_WaitVSync / Km_GetFrameCounter to port_wait_vblank (60 Hz host clock);
  honouring vsync_wait (30 Hz in gameplay) is optional because the game is dt driven, but physics substeps assume dt in ms (8 ms or more gives 1+ substeps, 24 ms gives 3).

====================================================================================================
7. DISPLAY SIZE: 640x480 AND THE SCREEN GLOBALS
====================================================================================================
Globals: g_screenWidth 8c0fc430, g_screenHeight 8c0fc434 (f32). Single writer: Display_Init 8c053b8c (cfg.width/height, 0 -> 640/480). Reads: g_screenWidth 63 refs/43 fns, g_screenHeight 42 refs/37 fns.
2D / HUD / front end (screen pixels, y down):
  Users of g_screenWidth/Height: Fade_Draw 8c051fd8 (full-screen rect and clip 0..w-1/h-1), Pvr_BeginSceneFullClip 8c057534, Pvr_DrawRenderTexture, Frame_BeginWithSnapshot 8c01096e,
  Text_Draw / Text_DrawOutlined / Font_DrawText / Font_GetTextQuad (clip), Menu_DrawGradient, Menu_DrawOverlay, Menu_DrawShadowText, Menu_DrawMainMenu, Menu_DrawSlotBody(+Caption),
  Menu_DrawBodySequence, Menu_DrawExtraModel, Menu_DrawLevelResult, Screen_WipeOpen, Splash_Show, OverlayAnim_Step, Lib_Window* (Place, ClampToScreen, Minimize, SetSizeLimits, Draw*),
  FileDlg_Build/Run, Lib_MsgBoxShow/Ask, Debug_Alert, Mouse_Update (cursor clamp), Hud_DrawMarginEditor 8c028114 / Hud_DrawMarginPreview, Texture_GetScreenImageInfo,
  Viewport_Layout 8c03ded8, Camera_SetEntity, World_InitDefaultProjection 8c018ec8, World_SetupDefaultProjection 8c027b0c, Display_SetMode, Lib_DisplayModeEnum.
  Hard-coded 640 / 480 literals: Pvr_BeginPass (clip 0,0,0x280,0x1e0), Movie_DrawFrame (640x480 quad), Screen_CaptureRgb 8c05683e, Menu_DrawActorScreen 8c02a810,
  Menu_DrawLevelRecordBodies 8c029a04 (5 + 5 hits in 4 fns).
  Hard-coded half-screen 320 / 240 literals: 30 and 13 hits in about 20 fns (Menu_DrawLevelResult, Menu_DrawActorInfo, Menu_DrawVmuFileList, Hud_DrawMarginEditor, Menu_DrawLoadingScreen,
  Menu_FadeOutLoadingScreen, FrontEnd_Command x3, Menu_DrawHelpPage, Menu_DrawLevelEntry/Select/Info; some 320.0f hits are physics constants, e.g. Viewports_DropEntity, Player_DriveK11).
  => 2D layout is mostly absolute 640x480 coordinates with screen-size based centring in the window/menu library; a wider mode needs a review of the list above.
  Viewport_Layout: 1 view = full screen; 2 views split the width (split_mode 0) else the height; 3-4 views quarter the screen (w/2 - 1, h/2 - 1, 1 px gap);
  hud_rect = viewport inset by g_screenMargins[4] (left, top, right, bottom; defaults 4 px on VGA, 0x12/0x22 on TV via syCblCheck; demo mode uses 18/34 px; 4 px between quarters).
  Hud_DrawMarginEditor edits g_screenMarginsEdit.
3D projection:
  Projection_SetPerspective 8c061070 (6 callers: World_InitDefaultProjection, World_SetupDefaultProjection, Camera_SetEntity, Menu_SetPerspective, Viewport_Layout, Viewport_SetupProjections 8c03e8be):
     scale_y = 2*tan(fov/2) (fov = 16-bit angle, default PROJ_DEFAULT_FOV 9000 = 49.4 deg vertical), scale_x = scale_y * aspect * width/height; near 10.0, far 1,000,000.
     Rect (x,y,w,h) comes from the viewport; Viewport_SetupProjections also builds an inset projection (128x128 square centred horizontally, top at the HUD rect y).
  aspect = g_pixelAspect: 1.0, or WIDESCREEN_ASPECT 1.3333333 when the option is on. Display_ApplyWidescreen 8c018f42 (callers FrontEnd_Command, Menu_DrawHelpPage, Menu_HandleInput, Save_LoadSettings):
     on: g_pixelAspect = 4/3, Viewports_ScaleAspect(4/3) and shared/level world proj.scale_x *= 4/3; off: x0.75. The 2D HUD/menus are NOT rescaled.
  Projection_Apply 8c060f04 (7 callers: World_InitDefaultProjection, Camera_ApplyProjection, Menu_SetPerspective, Unit_UpdateGunPitch, Viewport_UpdateCamera, Hud_DrawDirectionArrow ...):
     g_screenCenterX = x + w/2 - 0.5, g_screenCenterY = y + h/2 - 0.5 (viewport-local, so split-screen offsets are baked in);
     g_screenScaleX = w / scale_x (= h / (2 tan(fov/2) * aspect), pixels per unit), g_screenScaleY = h / scale_y; their inverses; g_nearZ, g_farZ, g_invNearZ; frustum slopes = scale/2.
  Projection formula (Camera_ProjectPoint, Vec3_ProjectToScreen, Xmtrx_ProjectPoints(+KeepView), VecAcc_ProjectToScreen, Lib_MeshTriTest2): sx = (cx*z - x*scaleX) / z; sy likewise with y; w = 1/z;
     a point behind the near plane gets w = SCREEN_POINT_BEHIND. Consumers: g_screenCenterX/Y 7 fns, g_screenScaleX/Y 9 fns (also Sprite_DrawQuadRotated, MeshNode_CullToFrustum).
  Frame buffer lines: g_frameBufferHeight and g_frameBufferYScale (= height / cfg.height, 496..560 line modes) only scale the Kamui clip rect y; TA vertex coordinates are not rescaled.
Hor+ potential: the aspect is one multiplier on scale_x and g_screenWidth/Height do not depend on the render mode, so a wider cfg.width (e.g. 854x480) widens the 3D view at the same vertical fov;
  Viewport_Layout then spans the wider rectangle, but the 2D menu code listed above (and the 640 clip in Pvr_BeginPass) must be reviewed.

====================================================================================================
8. OTHER FINDINGS WORTH ACTING ON
====================================================================================================
- Port log (last run): watchdog stop after 2763 vblanks, 38 distinct stubs, 357,181 stub calls, 72% = fn_8c0728c8 (mesh emitter set 2); pdVibMxIsReady, pdGetPeripheral and
  pdVmsLcdIsReady are each called ~21,900 times (8 per frame).
- Highest value missing pieces for rendering: (1) the 10 mesh emitters (section 3) plus 8c0757c8; (2) Lib_VtxRepeatPrevTex; (3) the Kamui texture, fog, clip and background stubs (section 1).
- Mislabelled macros to watch in the texture path: KM_TEXTYPE_TWIDDLED 0x900 = Kamui RECTANGLE, KM_TEXTYPE_RECTANGLE 0xb00 = STRIDE; PVR_PCW_UV16 0x4 is the Offset bit.
- PDS_PERIPHERAL layout mismatch (section 5) and the r14 XOR conventions 0x4c000000 / 0x6c000000 (section 2) are the two easiest ways to break the port silently.
