/* S05: the frame and display layer. Game_RunFrame (one game frame: pause, scene start, draw), the PowerVR
 * render passes and their five vertex lists, display modes and settings, fog, textures (surfaces, upload,
 * the texture cache callbacks), screen capture and the pause snapshot, movie frame hooks, the config stubs
 * left over from the PC version, and a few Kamui wrappers.
 * Later headers' types (TaVertexPos: s16.h) are used here by struct tag only. */
#ifndef S05_H
#define S05_H

struct TaVertexPos;

/* ---- g_gameFlags bits (S24's g_gameFlags) ----
 * Also used here: GAME_FLAG_SCENE_SET 0x04 and GAME_FLAG_SCENE_NONE 0x40 (s24.h), and 0x08 / 0x10, which
 * s06.h names GAME_FLAG_CHEAT_08 / GAME_FLAG_CHEAT_10: 0x08 = a scene is running, 0x10 = paused
 * (see requests/S05.md). */
#define GAME_FLAG_QUIT 0x01u            /* Game_RunFrame returns 1 at once */
#define GAME_FLAG_SHARED_WORLD 0x02u    /* the shared (menu) world runs instead of the active viewport */
#define GAME_FLAG_SCENE_STARTED 0x20u   /* set with 0x08 when a chosen scene (GAME_FLAG_SCENE_SET) starts */
#define GAME_FLAG_PAUSE_SNAPSHOT 0x200u /* the pause snapshot was taken (Snapshot_Take) */
#define GAME_FLAG_PAUSE_APPLIED 0x400u  /* the pause state was entered (default fog, pause callbacks) */

/* g_exitRequest: nonzero bits 1..2 make Game_RunFrame stop the game (bit 2 is set by S22's 8c04d53a). */
#define EXIT_REQUEST_MASK 0x6u

/* Debug_SetBorderColorForState: border colour by state value. */
#define BORDER_COLOR_STATE_2 0xffff0000u /* red */
#define BORDER_COLOR_STATE_3 0xff00ff00u /* green */
#define BORDER_COLOR_OTHER 0xffffff57u

/* ---- Config stubs ----
 * The PC version kept settings in the registry. Here every getter returns its default, getters of
 * strings return g_configValue (an empty string) and setters do nothing. */
#define CONFIG_VALUE_SIZE 260
#define CONFIG_INT_DEFAULT (-1)      /* Config_GetIntOrMinus1 */
#define CONFIG_FLOAT_DEFAULT (-1.0f) /* Config_GetFloatOrMinus1 */

/* ---- Display configuration ----
 * g_displayConfig points at the initial configuration in the data image (0x8c0a77a8). */
typedef struct DisplayConfig {
    u32 flags;                /* 0x00: DISPLAY_CFG_* (default 0x3b04) */
    s32 bpp;                  /* 0x04: 15, 16, 24 or 32 (default 16) */
    s32 width;                /* 0x08: 0 = 640 (Display_Init) */
    s32 height;               /* 0x0c: 0 = 480 (Display_Init) */
    u32 fog_color;            /* 0x10: ARGB of the default fog (0xff000000) */
    u32 value_14;             /* 0x14: 2 */
    s32 replay_frames;        /* 0x18: Pvr_RecordLists replays the recorded lists this many frames - 1 */
    u32 value_1c;             /* 0x1c: 1 */
    u32 value_20;             /* 0x20 */
    u32 border_color;         /* 0x24: ARGB (0xff000000) */
    u32 opaque_list_size;     /* 0x28: bytes (0x4e20) */
    u32 translucent_list_size; /* 0x2c: bytes (0x4e20) */
    u32 punch_list_size;      /* 0x30: bytes (0x2710) */
    u32 opaque_mod_list_size; /* 0x34: 0 = no opaque modifier list */
    u32 trans_mod_list_size;  /* 0x38: 0 = no translucent modifier list */
    u32 value_3c;             /* 0x3c: 0x400000 */
    u32 value_40;             /* 0x40: 0x400 */
    u32 value_44;             /* 0x44: 0x100 */
} DisplayConfig; /* 0x48 bytes */

/* DisplayConfig.flags: the frame buffer height (Display_SelectLines; none set = 496 lines). */
#define DISPLAY_CFG_LINES_560 0x00400000u
#define DISPLAY_CFG_LINES_544 0x00200000u
#define DISPLAY_CFG_LINES_528 0x00100000u
#define DISPLAY_CFG_LINES_512 0x00080000u
/* Other DisplayConfig.flags bits tested by Display_FindModeCode / Display_ApplyMode. */
#define DISPLAY_CFG_ALT_MODE 0x00020000u    /* Display_ApplyMode: passed as the alt argument */
#define DISPLAY_CFG_MODE_FLAG 0x00004000u   /* must equal DisplayModeEntry.flag (cable 1 ignores it) */
#define DISPLAY_CFG_MODE_OR_40 0x007c0000u  /* any set: Kamui modes 0x32, 0x36, 0x3a get bit 0x40 */
#define DISPLAY_CFG_MODE_CLEAR_8 0x00800000u /* with DISPLAY_CFG_MODE_FLAG clear: clear mode bit 0x08 */
#define DISPLAY_CFG_KM_ARG3 0x00000200u     /* passed (masked) as the 3rd argument of the Kamui mode call */
#define DISPLAY_CFG_KM_ARG4 0x00000400u     /* passed (masked) as the 4th argument */

#define DISPLAY_DEFAULT_WIDTH 640
#define DISPLAY_DEFAULT_HEIGHT 480

/* One entry of g_displayModeTable: the Kamui display mode for a resolution and cable. */
typedef struct DisplayModeEntry {
    u32 km_mode;             /* 0x00: Kamui display mode code */
    s32 width;               /* 0x04 */
    s32 height;              /* 0x08 */
    s32 cable;               /* 0x0c: g_videoCable value */
    u32 flag;                /* 0x10: compared with (DisplayConfig.flags & DISPLAY_CFG_MODE_FLAG) != 0 */
} DisplayModeEntry; /* 0x14 bytes */

#define DISPLAY_MODE_TABLE_SIZE 17
#define DISPLAY_MODE_NONE 0xffffffffu /* Display_FindModeCode: no entry matches */
#define VIDEO_CABLE_ALT 2 /* the only cable for which Display_SetAltMode switches modes */

/* One display mode filled by Lib_DisplayModeEnum (g_displayModes). */
typedef struct DisplayModeInfo {
    u8 unknown_00[0x34];
    f32 width;               /* 0x34 */
    f32 height;              /* 0x38 */
    s32 bpp;                 /* 0x3c */
} DisplayModeInfo; /* 0x40 bytes */

#define DISPLAY_MODE_INFO_MAX 50

/* The argument Kamui passes to the callback in slot 11 (Display_SelectLines). */
typedef struct KmLinesArg {
    u32 unknown_00;
    s32 line_mode;           /* 0x04: 0 (496 lines) .. 4 (560 lines) */
} KmLinesArg;

/* Kamui texture format from a bit depth (Display_BppToKmFormat). */
#define KM_FORMAT_BPP15 1
#define KM_FORMAT_BPP24 4
#define KM_FORMAT_BPP32 5
#define KM_FORMAT_DEFAULT 0

/* g_frameBufferFormat: the pixel format of the frame buffer. */
#define FB_FORMAT_RGB565 0
#define FB_FORMAT_RGB555 1
#define FB_FORMAT_ARGB1555 3
#define FB_FORMAT_RGB888 4
#define FB_FORMAT_ARGB8888 5

/* Hooks the SDK's Lib_GfxInstallHooks fills (with g_frameBeginFn, g_frameEndFn, g_frameIsOpenFn: s16.h). */
typedef s32 (*DisplaySetModeFn)(s32 width, s32 height, s32 bpp);
typedef void (*ClipRectFn)(s32 x0, s32 y0, s32 x1, s32 y1);

/* ---- Fog ----
 * The fog bits of a PvrPolyHeader TSP word (g_meshHeaders[0..4].tsp; the original changes only byte 2). */
#define PVR_TSP_FOG_MASK 0x00c00000u
#define PVR_TSP_FOG_TABLE 0x00000000u /* Fog_Apply: table fog */
#define PVR_TSP_FOG_NONE 0x00800000u  /* Fog_ApplyDefault */
#define MESH_HEADER_COUNT 5           /* g_meshHeaders */

/* ---- PowerVR lists ----
 * The five TA vertex lists of a render pass. Each holds the current write address (the TA store-queue
 * address of the next vertex): r14 holds the address of the list being written, and g_curListPtr points
 * at the PvrListPtrs field it is saved to. A field is 0 when the list is not in use. */
typedef struct PvrListPtrs {
    u32 opaque;              /* 0x00 */
    u32 translucent;         /* 0x04 */
    u32 punch_through;       /* 0x08 */
    u32 opaque_mod;          /* 0x0c */
    u32 trans_mod;           /* 0x10 */
} PvrListPtrs;

#define PVR_LIST_COUNT 5

/* Index of a list's start in the vertex buffer's start table (kmBeginPass order). */
#define PVR_PASS_LIST_OPAQUE 0
#define PVR_PASS_LIST_OPAQUE_MOD 1
#define PVR_PASS_LIST_TRANSLUCENT 2
#define PVR_PASS_LIST_TRANS_MOD 3
#define PVR_PASS_LIST_PUNCH 4

/* The list start table of a KMVERTEXBUFFDESC (its first word points at u32 starts[PVR_LIST_COUNT]).
 * A start XOR PVR_ADDR_XOR is the address to write vertices at. */
#define VB_LIST_START(vb, i) ((*(u32 *const *)(vb))[i])
#define PVR_ADDR_XOR 0x4c000000u
#define PVR_LIST_MARGIN 512u /* Pvr_CheckListOverflow: bytes kept free at the end of a list */

/* The PCW of the clip command written to each list by Pvr_SetClipRect. */
#define PVR_CLIP_PCW_OPAQUE 0xa0820000u
#define PVR_CLIP_PCW_TRANSLUCENT 0xa2820000u
#define PVR_CLIP_PCW_PUNCH 0xa4820000u
#define PVR_CLIP_PCW_OPAQUE_MOD 0x81820040u
#define PVR_CLIP_PCW_TRANS_MOD 0x83820040u
#define PVR_TILE_SHIFT 5 /* pixels to 32-pixel tiles */

/* Lists recorded once by Pvr_RecordLists and copied into later passes by Pvr_BeginSceneReplay. */
typedef struct PvrListRecord {
    PvrListPtrs start;       /* 0x00: where each list started */
    PvrListPtrs blocks;      /* 0x14: size of each list in 32-byte blocks */
    s32 replays_left;        /* 0x28 */
} PvrListRecord;

/* Kamui render status values. */
#define PVR_QUEUE_IDLE 0x101   /* Km_GetQueueStatus: nothing queued */
#define PVR_BUSY 0x78          /* returned by Pvr_TextureQueueBusy and the Pvr_BusyStub functions */
#define PVR_RENDER_DONE_MIN 0x67 /* Km_GetTextureStatus: 0x67..0x69 = the render finished */
#define PVR_RENDER_DONE_MAX 0x69

/* ---- Textures ----
 * SpriteTexture (s18_sprite.h, 0x3c bytes) declares every field now (tsp_size, tcw, surface, mem_size,
 * load_flags); prefer them. The accessors below stay for existing code and for the words inside the Kamui
 * surface (KMSURFACEDESC, 0x20 bytes used) at +0x08. */
#define SPRITE_TEXTURE_SIZE 0x3c
#define TEX_TSP_SIZE(t) (*(u32 *)((u8 *)(t) + 0x00))   /* TSP U/V size bits (bits 5..3 and 2..0) */
#define TEX_TCW(t) (*(u32 *)((u8 *)(t) + 0x04))        /* texture control word (S15's TEXTURE_IMAGE) */
#define TEX_SURFACE(t) ((KMSURFACEDESC *)((u8 *)(t) + 0x08))
#define TEX_SURFACE_TYPE(t) (*(u32 *)((u8 *)(t) + 0x08))
#define TEX_BPP_CODE(t) (*(u32 *)((u8 *)(t) + 0x0c))   /* bytes per pixel - 1 */
#define TEX_PIXEL_FORMAT(t) (*(u32 *)((u8 *)(t) + 0x10)) /* bits 27..29: TCW pixel format */
#define TEX_VRAM_SIZE(t) (*(u32 *)((u8 *)(t) + 0x1c))  /* bytes of texture memory */
#define TEX_SURFACE_FLAGS(t) (*(u32 *)((u8 *)(t) + 0x20)) /* bits 0xc6000000 go to the TCW; 0 = not created */
#define TEX_VRAM_ADDR(t) (*(u32 *)((u8 *)(t) + 0x24))  /* texture address (S15's TEXTURE_IMAGE_24) */
#define TEX_SIZE_COPY(t) (*(u32 *)((u8 *)(t) + 0x30))  /* TEX_VRAM_SIZE when created (g_textureMemUsed) */
#define TEX_LOAD_FLAGS(t) (*(u32 *)((u8 *)(t) + 0x38)) /* the flags it was created with (TexCache_Reload) */

#define TEX_PIXEL_FORMAT_MASK 0x38000000u
#define TEX_PIXEL_FORMAT_SHIFT 27
#define TEX_TCW_KEEP_MASK 0xc6000000u

/* SpriteTexture.has_alpha after Texture_CreateSurface: the alpha bits of the image. */
#define TEX_ALPHA_NONE 0 /* RGB565 */
#define TEX_ALPHA_1BIT 1 /* ARGB1555 */
#define TEX_ALPHA_4BIT 4 /* ARGB4444 */

/* Kamui texture type flags (Texture_CreateSurface). */
#define KM_TEXTYPE_TWIDDLED 0x900u     /* square power-of-two image */
#define KM_TEXTYPE_RECTANGLE 0xb00u    /* other sizes: also Km_SetFlag8Value(width) */
#define TEX_SIZE_MAX 0x400             /* largest edge (size code 7); 0x10 is code 1 */

/* g_texErrorCode */
#define TEX_ERR_NOT_ENOUGH_MEM 1
#define TEX_ERR_CANT_CREATE_SURFACE 8

/* LibImageInfo (sdk_lib.h) fields not named there yet: the bits per colour channel. The alpha bits are
 * LibImageInfo.punchThrough (+0x08); unknown_1c nonzero = a Kamui type, and the pixels are already in
 * texture format. */
#define IMAGE_RED_BITS(i) (*(s32 *)((u8 *)(i) + 0x0c))
#define IMAGE_GREEN_BITS(i) (*(s32 *)((u8 *)(i) + 0x10))
#define IMAGE_BLUE_BITS(i) (*(s32 *)((u8 *)(i) + 0x14))
#define IMAGE_INFO_SIZE 0x24

/* TexCache_Load mode: the name is a SpriteTexture already loaded. */
#define TEXCACHE_MODE_TEXTURE 2

/* Passed to TexCache_Reload in place of a file name: an image already in memory. */
typedef struct TexImageRef {
    u32 zero;                /* 0x00: 0 (a file name's first bytes are never 0) */
    const void *image;       /* 0x04 */
} TexImageRef;

/* ---- Screen capture and the pause snapshot ---- */
#define SCREEN_CAPTURE_WIDTH 640
#define SCREEN_CAPTURE_HEIGHT 480
#define SCREEN_CAPTURE_BYTES 0xe1000u     /* 640 x 480 x 3 */
#define SNAPSHOT_TEXTURE_SIZE 1024        /* the snapshot texture is 1024 x 1024 */
#define SNAPSHOT_BYTES_PER_LINE 1280.0f   /* heap needed per frame buffer line */
#define SNAPSHOT_DEPTH 9.99999941e-08f    /* g_spriteDepthNoAlpha while the snapshot is drawn */

/* ---- Movie frames ----
 * The object the SDK's Lib_MovieInit hands to its event callback (Movie_InstallHooks), which installs
 * the frame hooks in it. */
typedef struct MovieHooks MovieHooks;
typedef s32 (*MovieHookFn)(MovieHooks *hooks);

struct MovieHooks {
    u8 unknown_00[0x10];
    LibVideo *video;         /* 0x10 */
    u8 unknown_14[0x10];
    MovieHookFn free_frames; /* 0x24: Movie_FreeFrames */
    MovieHookFn hook_28;     /* 0x28: S09's 8c04c22c (returns 0) */
    MovieHookFn draw_frame;  /* 0x2c: Movie_DrawFrame */
    MovieHookFn alloc_frames; /* 0x30: Movie_AllocFrames */
};

#define MOVIE_FRAME_MAX 4
#define MOVIE_ERR_NO_FRAMES (-1982) /* Movie_AllocFrames */
#define OPERAND_CACHE_RAM 0xf4000000u /* Movie_DrawFrame clears 0x4000 bytes here (cache lines) */
#define OPERAND_CACHE_RAM_SIZE 0x4000u

/* ---- Misc ---- */
#define FPSCR_ENABLE_VZO 0x00000e00u /* Fpu_EnableExceptions: invalid, divide-by-zero, overflow */
#define CACHE_LINE_SIZE 32           /* Cache_WriteBack */

#endif
