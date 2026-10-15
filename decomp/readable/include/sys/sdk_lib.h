/* The developer's own library, linked after the game (0x8c06ae88-0x8c081370): sound loading, file streams,
 * caches, host I/O, sprites, render lists, windows/dialogs, collision tests. Included from sdk.h. */
#ifndef SDK_LIB_H
#define SDK_LIB_H

/* ---- sound and movie ---- */

/* A decoded AIFF/WAV sample (Lib_SoundLoadAiff / Lib_SoundLoadWav). */
typedef struct LibSoundSample {
    s32 format;        /* 0 = 16-bit, 1 = 8-bit */
    s32 sampleRate;
    s32 bitsPerSample;
    u32 dataBytes;
    u32 sampleCount;   /* AIFF: at most 0xfffc */
    void *data;        /* +0x14 */
} LibSoundSample;

/* Movie player context (Lib_MovieInit, Lib_MoviePlay). Movie_Play (S09) keeps one on the stack and sets path,
 * buffer_bytes and value_214 itself. */
typedef struct LibMoviePlayer {
    u8 unknown_000[0xbc];
    char path[0x100];        /* 0x0bc: the movie file (Movie_Play copies it with strcpy) */
    u8 unknown_1bc[0x8];
    s32 state;               /* 0x1c4: LIB_MOVIE_STATE_* */
    s32 width;               /* 0x1c8: 640 */
    s32 height;              /* 0x1cc: 480 */
    u8 unknown_1d0[0xc];
    u32 buffer_bytes;        /* 0x1dc: 2 MB by default; Movie_Play sets 0x100000 */
    u8 unknown_1e0[0x34];
    u32 value_214;           /* 0x214: Movie_Play sets 6 */
    u8 unknown_218[0x3c];
} LibMoviePlayer; /* 0x254 bytes */

#define LIB_MOVIE_STATE_IDLE 2002
#define LIB_MOVIE_STATE_DONE 2012
#define LIB_MOVIE_STATE_RESTART 2014

/* ---- animation ---- */

/* Motion playback controller, 0x938 bytes: +0x00 flags, +0x04 root-motion 3x4 matrix, +0x4c start time,
 * +0x5c motion, three 0x2f0-byte pose buffers from +0x60, +0x930 blend motion (Lib_AnimCtrl*Blend),
 * +0x934 f32 blend weight (1.0 at init). */
typedef struct LibAnimCtrl LibAnimCtrl;
/* Weighted mix of up to 6 poses (Lib_PoseMixerEvaluate adds them with the game's JointPoses_AddScaled). */
typedef struct LibPoseMixer {
    u8 pose[0x2e8];          /* 0x000: the output pose, a JointPose array (s04.h) */
    s32 track_count;         /* 0x2e8: joints in each pose (JointPoses_* joint_count) */
    u8 unknown_2ec[0x1178];
    f32 weights[6];          /* 0x1464 */
} LibPoseMixer; /* 0x147c bytes */

/* ---- images and fonts ---- */

/* Lib_ImageLoad output; Texture_GetScreenImageInfo (S05) clears and fills one for the frame buffer. */
typedef struct LibImageInfo {
    s32 width;
    s32 height;
    s32 punchThrough;  /* +0x08: alpha bits (0, 1, 4/5, 8); Texture_CreateSurface picks the format from it */
    s32 redBits;       /* +0x0c */
    s32 greenBits;     /* +0x10 */
    s32 blueBits;      /* +0x14 */
    u32 unknown_18;    /* cleared */
    u32 unknown_1c;    /* nonzero: a Kamui texture type, the pixels are already in texture format */
    u32 rawFlag;       /* +0x20: with unknown_1c set, the address of those pixels (Texture_LoadImage) */
} LibImageInfo; /* 0x24 bytes */

/* A font. The game's own fonts (TextFont, s20.h) are this record: encoding FONT_ENCODING_NONE (s20.h) means its
 * own glyph array, any other encoding a font whose glyphs the library caches (Lib_FontGlyphGet). */
typedef struct LibFont {
    u32 glyph_count;         /* 0x00 */
    struct FontGlyph *glyphs; /* 0x04: s30.h, 0x28 bytes each */
    s32 encoding;            /* 0x08: FONT_ENCODING_* (s20.h; 4 = multi-byte) */
    u32 color;               /* 0x0c: ARGB of the glyph vertices; Font_LoadBuiltin sets 0xffffffff */
    f32 scale;               /* 0x10: Font_SetScale */
    f32 line_height;         /* 0x14: the tallest glyph height at this scale (own glyphs only) */
    f32 gap;                 /* 0x18: pixels between two glyphs, unscaled */
    f32 space_width;         /* 0x1c: advance of a space (codes <= 32), unscaled */
    f32 gap_scaled;          /* 0x20: gap * scale */
    f32 space_scaled;        /* 0x24: space_width * scale */
} LibFont; /* 0x28 bytes */

/* What Lib_SpriteListLoad fills from a file's 'SPRS' chunk (its 'TEXS' chunk names the textures, loaded with
 * Texture_Load). Each record is 0x1c bytes: FontGlyph's first 7 words (texture, uv, offsets). The caller frees
 * records with Mem_FreeAligned. */
typedef struct LibSpriteList {
    s32 count;
    void *records;
} LibSpriteList;

/* ---- utility objects (only passed by pointer) ---- */

/* A file read whole into memory (Lib_StreamOpen). S02's HqrStream is this record. */
typedef struct LibStream {
    char name[0x100];        /* 0x000 */
    u32 size;                /* 0x100: data bytes */
    u8 *data;                /* 0x104 */
    u8 *cur;                 /* 0x108: read position */
    u32 flag_10c;            /* 0x10c: 1 when opened */
    u32 pos_110;             /* 0x110: 0 when opened */
} LibStream; /* 0x114 bytes */

/* The record Lib_HostFindFirst / Lib_HostFindNext fill (host debug file system). Fs_FindFirst copies it into a
 * FindData (s32.h): attrib, size, name. */
typedef struct LibHostFindData {
    u32 size;                /* 0x000: file bytes */
    u32 attrib;              /* 0x004 */
    char name[0x104];        /* 0x008 */
} LibHostFindData; /* 0x10c bytes */

/* Text split at delimiters (Lib_TokenListCreate). */
typedef struct LibTokenList {
    u32 unknown_00;
    char **tokens;           /* 0x04 */
    s32 count;               /* 0x08 */
    u32 max_len;             /* 0x0c: chars of the longest token */
} LibTokenList; /* 0x10 bytes */

/* A ref-counted cache. Lib_CacheAcquire looks a key up (compare), else allocates a node with keySize bytes
 * of key (copyKey) and loads its entry (load). An entry is what load returned; the Lib_Cache* functions
 * that take an entry find its node by it. */
typedef s32 (*LibCacheCompareFunc)(const void *nodeKey, u32 key);      /* 0 = equal */
typedef void (*LibCacheCopyKeyFunc)(void *nodeKey, u32 key);
typedef s32 (*LibCacheLoadFunc)(u32 key, u32 *userData, u32 arg);       /* the entry; 0 = failed */
typedef void (*LibCacheFreeFunc)(s32 entry);
typedef s32 (*LibCacheReloadFunc)(s32 entry, void *nodeKey, u32 *userData); /* the new entry */
typedef void (*LibCacheVisitFunc)(s32 entry);

typedef struct LibCacheNode {
    struct LibCacheNode *next;
    s32 entry;
    u32 userData;  /* written by load / reload */
    s32 refCount;  /* +0x0c */
    /* +0x10: the key (keySize bytes) */
} LibCacheNode;

typedef struct LibCache {
    LibCacheNode *head;
    s32 keySize;
    LibCacheCompareFunc compare;  /* +0x08; NULL: lookups never match */
    LibCacheCopyKeyFunc copyKey;  /* +0x0c */
    LibCacheLoadFunc load;        /* +0x10; NULL: nothing is loaded */
    LibCacheFreeFunc freeEntry;   /* +0x14: when the last reference goes */
    LibCacheReloadFunc reload;    /* +0x18: Lib_CacheReloadAll */
    LibCacheVisitFunc visit;      /* +0x1c: Lib_CacheForEach */
} LibCache; /* 0x20 bytes */

/* A video/movie stream object (functions next to the movie player). +0x07 flag bits (bit 7: valid, bit 3,
 * bit 6), +0x08 state (1 or 2: playing), +0x18 a value set by 8c06ddc0, handlers at +0x2c, +0x30, +0x4c. */
typedef struct LibVideo {
    u8 unknown_00[0x7];
    u8 flags;        /* +0x07: LIB_VIDEO_VALID */
    s32 state;       /* +0x08 */
    u8 unknown_0c[0x4];
    s16 x;           /* +0x10 */
    s16 y;
    s16 width;       /* +0x14 */
    s16 height;
} LibVideo;

#define LIB_VIDEO_VALID 0x80
#define LIB_VIDEO_ERR_INVALID (-1) /* Lib_VideoGetRect: the valid flag is clear */
#define LIB_VIDEO_ERR_NULL (-2)    /* Lib_VideoGetRect: NULL object */

/* A growable array used as a stack (Lib_DynArrayInit / Lib_DynArrayPush / Lib_DynArrayPop). A push onto a full
 * array grows it by one element. */
typedef struct LibDynArray {
    s32 capacity;            /* 0x00: elements allocated */
    s32 elem_size;           /* 0x04: bytes */
    s32 count;               /* 0x08 */
    void *data;              /* 0x0c: NULL until Lib_DynArrayInit allocates it */
} LibDynArray; /* 0x10 bytes */

/* A model's material descriptors (Lib_MaterialLoadFromList, the MATS resolver Model_LoadFile passes): index i
 * is loaded through g_libMaterialCache (Lib_CacheAcquire) from entries + i * LIB_MATERIAL_DESC_SIZE; index -1
 * or past count gives g_defaultMaterial (S17). */
typedef struct LibMaterialList {
    u8 *entries;
    s32 count;
} LibMaterialList;
#define LIB_MATERIAL_DESC_SIZE 0x34

/* ---- windows and dialogs ----
 * A window (LibWindow, 0x8c bytes) holds an array of items (0x54 bytes each).
 * Known item fields: +0x00..+0x0c rect (f32), +0x10 type, +0x14 style, +0x1c id, +0x20 data,
 * +0x38/+0x3c colours, +0x4c value. */
typedef struct LibWindow LibWindow;
typedef struct LibWinItem LibWinItem;
typedef void (*LibWindowFn)(LibWindow *window);                     /* LibWindow.resize_fn */
typedef void (*LibWindowEventFn)(LibWindow *window, s32 item_id);   /* LibWindow.event_fn */
struct LibWindow {
    LibWindow *next;         /* 0x00 */
    s32 item_count;          /* 0x04 */
    u8 unknown_08[0x8];
    s32 focus_id;            /* 0x10: focused item id */
    u8 unknown_14[0x4];
    u32 events;              /* 0x18: event bits of the last update (0x200, 0x800, 0x1000: FileDlg_WindowProc) */
    u8 unknown_1c[0x4];
    LibWinItem *items;       /* 0x20 */
    s32 cols;                /* 0x24 */
    s32 rows;                /* 0x28 */
    s32 size_limits[4];      /* 0x2c */
    f32 rect[4];             /* 0x3c: screen rectangle */
    u8 unknown_4c[0x10];
    u32 style;               /* 0x5c */
    u32 state;               /* 0x60 */
    u8 unknown_64[0x10];
    SdkProc move_fn;         /* 0x74 */
    LibWindowFn resize_fn;   /* 0x78: lays the items out again (FileDlg_Layout, FileDlg_FitBackground) */
    LibWindowEventFn event_fn; /* 0x7c: called with the item id of an event (FileDlg_HandleEvent) */
    u8 unknown_80[0xc];
}; /* 0x8c bytes (FileDlg_Create allocates a popup window of 0x8c; g_fileDlgWindow) */
/* List-box state (Lib_ListBoxCreate; LibFileBrowser.list). */
typedef struct LibListView {
    u8 unknown_00[0xc];
    s32 count;               /* 0x0c: entries */
    s32 selected;            /* 0x10: selected entry; -1 = none */
    u8 unknown_14[0x24];
} LibListView; /* 0x38 bytes */
/* A directory list control (Lib_FileBrowserCreate). */
typedef struct LibFileBrowser {
    u8 unknown_000[0x200];
    s32 item_count;          /* 0x200: entries listed (FileDlg shows it as "%4d files") */
    u8 unknown_204[0x8];
    s32 entry_count;         /* 0x20c: entries selectable in the list (list->selected stays below it) */
    u8 unknown_210[0xc];
    u32 flags;               /* 0x21c: Lib_FileBrowserCreate's flags; FileDlg_Refresh copies bit 0x20 */
    u32 unknown_220;
    s32 selection;           /* 0x224: Lib_FileBrowserSetSelection's index */
    s32 id;                  /* 0x228: Lib_FileBrowserCreate's id */
    LibWindow *window;       /* 0x22c: the owner window */
    LibListView *list;       /* 0x230: the list item it creates; the item's word 0x34 points back here */
    u8 unknown_234[0x24];
} LibFileBrowser; /* 0x258 bytes */

#define LIB_ITEM_TEXT 0x2
#define LIB_ITEM_VALUE 0x8
#define LIB_ITEM_FIELD 0x80
#define LIB_ITEM_SCROLLBAR 0x800
#define LIB_ITEM_LISTBOX 0x1000
#define LIB_ITEM_STYLE_FOCUSABLE 0x80000000u

/* ---- sprites and fog ---- */

/* A 2D sprite (Lib_SpriteInit allocates one when given NULL). */
typedef struct LibSprite {
    f32 u0, v0, u1, v1; /* UV rectangle */
    f32 width;
    f32 height;
    f32 pivotX;
    f32 pivotY;
    u32 argb;
    struct SpriteTexture *texture; /* +0x24 (S18) */
    u8 renderState[0x10];   /* +0x28, set up by 8c05514c / 8c0552a0 */
} LibSprite; /* 0x38 bytes */

#define LIB_SPRITE_ALIGN_CENTER_X 0x1
#define LIB_SPRITE_ALIGN_CENTER_Y 0x2
#define LIB_SPRITE_ALIGN_RIGHT 0x8
#define LIB_SPRITE_ALIGN_BOTTOM 0x20

/* Fog table parameters (Lib_FogComputeTable). */
typedef struct LibFogParams {
    s32 mode; /* LIB_FOG_* */
    u8 unknown_04[0x4];
    f32 density;
    u8 unknown_0c[0x8];
    f32 farZ;  /* +0x14 */
    f32 nearZ; /* +0x18 */
    f32 table[128]; /* +0x1c, values 0..1 */
} LibFogParams; /* 0x21c bytes */

#define LIB_FOG_NONE 0
#define LIB_FOG_LINEAR 1
#define LIB_FOG_EXP 2
#define LIB_FOG_EXP2 3

/* ---- collision ---- */

/* Result of the contact tests. Boxes are passed as f32[8][3] corners (0 and 6 opposite) and f32[6][3]
 * face normals. */
typedef struct LibContact {
    f32 point[3];
    f32 normal[3];
    f32 depth; /* +0x18 */
} LibContact;

/* ---- demo-disc launcher (manifest) ---- */

#define LIB_MANIFEST_EXIT_REQUESTED 0xe /* Lib_ManifestPollExit: the launcher asks the game to quit */
/* Lib_ManifestMapCddaTrack: a CddaTrackMapFn (s24.h) Launcher_Init installs as g_cdda.map_track; it maps a game
 * track to the disc's: track + the launcher's track base - 4, kept in 4..0x5f. */

/* Iterator over a mesh's parts (Lib_MeshPartIterBegin / Next). */
typedef struct LibMeshPartIter {
    s32 remaining; /* primitives left */
    void *part;    /* current part */
    void *mesh;
} LibMeshPartIter;

#endif
