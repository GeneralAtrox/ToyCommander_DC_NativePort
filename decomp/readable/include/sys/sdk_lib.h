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

/* Movie player context (Lib_MovieInit clears 0x250 bytes and fills the defaults; Lib_MoviePlay runs it).
 * Movie_Play (S09) keeps one on the stack and sets path, buffer_bytes and value_214 itself. S05's MovieHooks
 * is the same record (a typedef). The movie library's own objects (reader, file, streams) stay opaque. */
typedef struct LibMoviePlayer LibMoviePlayer;
typedef struct LibMovieAudioRing LibMovieAudioRing;     /* s37.h */
typedef struct LibMovieAudioSource LibMovieAudioSource; /* s37.h */
typedef s32 (*LibMovieHookFn)(LibMoviePlayer *player);  /* nonzero = error or skip */
typedef s32 (*LibMovieUpdateFn)(LibMoviePlayer *player, s32 samples);
struct LibMoviePlayer {
    void *reader;            /* 0x000: buffered file reader (8c09932e(buffer_bytes, 0)) */
    void *file;              /* 0x004: the opened movie file (8c099098(path, reader)) */
    void *video_stream;      /* 0x008: 8c09913c(file, 0, 1, 2) */
    void *decode_handle;     /* 0x00c: released by 8c08e4ba (Lib_MovieFreeDecoder) */
    struct LibVideo *video;  /* 0x010 */
    void *audio_stream;      /* 0x014: 8c09913c(file, 0, 1, 1) */
    LibMovieAudioRing *audio_ring;     /* 0x018: 0x9000 samples, 8 blocks */
    LibMovieAudioSource *audio_source; /* 0x01c */
    LibMovieHookFn open;     /* 0x020: Lib_MovieInit's eventCallback (Movie_InstallHooks) */
    LibMovieHookFn close;    /* 0x024: Movie_FreeFrames */
    LibMovieHookFn frame_begin; /* 0x028: nonzero skips the frame */
    LibMovieHookFn draw_frame;  /* 0x02c */
    LibMovieHookFn start;    /* 0x030: Movie_AllocFrames */
    LibMovieHookFn audio_init;  /* 0x034: Lib_MovieInit's userCallback (Lib_MovieInstallUserHooks) */
    LibMovieHookFn audio_shutdown; /* 0x038 */
    LibMovieHookFn audio_open;  /* 0x03c */
    LibMovieHookFn audio_close; /* 0x040 */
    LibMovieUpdateFn audio_update; /* 0x044 */
    LibMovieHookFn audio_start; /* 0x048 */
    LibMovieHookFn audio_stop;  /* 0x04c */
    LibMovieHookFn get_time;    /* 0x050: frames elapsed by the audio clock */
    u32 unknown_054;
    s32 audio_rate;          /* 0x058: Hz */
    s32 audio_channels;      /* 0x05c */
    u8 unknown_060[0x10];
    s32 audio_chunk;         /* 0x070: -1 = none */
    s32 video_chunk;         /* 0x074 */
    u32 audio_chunk_size;    /* 0x078 */
    u32 video_chunk_size;    /* 0x07c */
    void *audio_chunk_data;  /* 0x080 */
    void *video_chunk_data;  /* 0x084 */
    void *extra_alloc;       /* 0x088: Mem_Alloc(extra_bytes + 0x20) */
    u32 extra_bytes;         /* 0x08c */
    s32 frames_skipped;      /* 0x090 */
    s32 audio_feed_bytes;    /* 0x094: 0x1000 */
    u8 unknown_098[0x8];
    s32 fps;                 /* 0x0a0 */
    s32 video_width;         /* 0x0a4: Lib_VideoGetRect (Lib_MovieSeekStart) */
    s32 video_height;        /* 0x0a8 */
    s32 frames_drawn;        /* 0x0ac */
    u32 unknown_0b0;
    u32 unknown_0b4;         /* cleared */
    u8 sync_flags;           /* 0x0b8: LIB_MOVIE_SYNC_* */
    u8 end_flags;            /* 0x0b9: LIB_MOVIE_END_STOP */
    u8 mode_flags;           /* 0x0ba: LIB_MOVIE_MODE_* */
    u8 clock_flags;          /* 0x0bb: LIB_MOVIE_CLOCK_FREE */
    char path[0xf8];         /* 0x0bc: the movie file (Movie_Play copies it with strcpy) */
    s32 position;            /* 0x1b4: frame */
    s32 frame_limit;         /* 0x1b8: -1 = whole movie */
    s32 start_frame;         /* 0x1bc */
    s32 frame;               /* 0x1c0 */
    s32 state;               /* 0x1c4: LIB_MOVIE_STATE_* */
    s32 width;               /* 0x1c8: 640 */
    s32 height;              /* 0x1cc: 480 */
    s32 unknown_1d0;         /* 2 */
    s32 unknown_1d4;         /* 1 */
    s32 read_mode;           /* 0x1d8: 0 */
    u32 buffer_bytes;        /* 0x1dc: 2 MB by default; Movie_Play sets 0x100000 */
    s32 prefetch;            /* 0x1e0: bytes read before starting; -1 = 3/4 of buffer_bytes */
    u8 unknown_1e4[0x24];
    s32 skip_to_frame;       /* 0x208 */
    s32 max_lag;             /* 0x20c: frames behind before skipping (3) */
    void *extra;             /* 0x210: extra_alloc aligned to 32 */
    u32 value_214;           /* 0x214: reader parameter (Lib_MovieReaderSetParam); Movie_Play sets 6 */
    s32 audio_pending;       /* 0x218 */
    s32 audio_block;         /* 0x21c: 0..8 */
    void *audio_buf[2];      /* 0x220: left/right, aligned to 32 */
    void *audio_buf_alloc[2]; /* 0x228: Mem_Alloc(0x12020) each */
    u8 unknown_230[0x8];
    s8 channel[2];           /* 0x238: sound channels (left, right) */
    u8 unknown_23a[0x2];
    u32 sound_ram_left;      /* 0x23c: AICA ring (0x10000 bytes) */
    u32 sound_ram_right;     /* 0x240 */
    s32 samples_played;      /* 0x244 */
    u32 samples_written;     /* 0x248 */
    u32 last_read_pos;       /* 0x24c: last AICA read position */
}; /* 0x250 bytes */
/* sync_flags..clock_flags (0x0b8..0x0bb) as the u32 bit-field word Shc_BitfieldStore updates. */
#define LIB_MOVIE_FLAGS_WORD(p) ((u32 *)((u8 *)(p) + 0xb8))

#define LIB_MOVIE_STATE_IDLE 2002    /* playing */
#define LIB_MOVIE_STATE_PAUSED 2003
#define LIB_MOVIE_STATE_STARTED 2011
#define LIB_MOVIE_STATE_DONE 2012    /* stopped */
#define LIB_MOVIE_STATE_CLOSED 2013
#define LIB_MOVIE_STATE_RESTART 2014 /* reached the end */
#define LIB_MOVIE_STATE_OPENED 2015

/* ---- animation ---- */

/* Motion playback controller, 0x938 bytes: the struct is in s43.h. */
typedef struct LibAnimCtrl LibAnimCtrl;
/* Weighted mix of up to 6 poses: the struct is in s44.h. */
typedef struct LibPoseMixer LibPoseMixer;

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
    u32 unknown_1c;    /* nonzero: a PVRT format word (Lib_ImageDecodePvr), pixels already in texture format */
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
 * Texture_Load). Each record is 0x1c bytes (LibSpriteRecord, s53.h): FontGlyph's first 7 words (texture, uv,
 * offsets). The caller frees records with Mem_FreeAligned. */
typedef struct LibSpriteList {
    s32 count;
    struct LibSpriteRecord *records;
} LibSpriteList;

/* ---- utility objects (only passed by pointer) ---- */

/* A file read whole into memory (Lib_StreamOpen). S02's HqrStream is this record. */
typedef struct LibStream {
    char name[0x100];        /* 0x000 */
    u32 size;                /* 0x100: data bytes */
    u8 *data;                /* 0x104 */
    u8 *cur;                 /* 0x108: read position */
    u32 flag_10c;            /* 0x10c: owns data (Lib_StreamClose frees it); 1 when opened */
    u32 pos_110;             /* 0x110: the open mode; 1 = write (Lib_StreamClose saves the data) */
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
 * A window (LibWindow, 0x8c bytes) holds an array of items (LibWinItem, s39.h, 0x54 bytes each). Windows are
 * linked from g_libWindowList (bottom) to g_libWindowTop. Styles LIB_WINDOW_STYLE_*, states LIB_WINDOW_STATE_*
 * (s39.h). */
typedef struct LibWindow LibWindow;
typedef struct LibWinItem LibWinItem;
typedef void (*LibWindowFn)(LibWindow *window);                     /* LibWindow.resize_fn */
typedef void (*LibWindowEventFn)(LibWindow *window, s32 item_id);   /* LibWindow.event_fn */
struct LibWindow {
    LibWindow *next;         /* 0x00 */
    s32 item_count;          /* 0x04 */
    s32 pressed_index;       /* 0x08: item under a held button; -1 = none */
    s32 hover_index;         /* 0x0c: item under the mouse */
    s32 focus_id;            /* 0x10: focused item id */
    u32 repeat_time;         /* 0x14: g_gameTime of the next auto-repeat */
    u32 events;              /* 0x18: event bits of the last update (0x200, 0x800, 0x1000: FileDlg_WindowProc) */
    u32 last_events;         /* 0x1c: the last nonzero events */
    LibWinItem *items;       /* 0x20 */
    s32 cols;                /* 0x24 */
    s32 rows;                /* 0x28 */
    s32 size_limits[4];      /* 0x2c: min cols, min rows, max cols, max rows */
    f32 rect[4];             /* 0x3c: screen rectangle */
    f32 width;               /* 0x4c */
    f32 height;              /* 0x50 */
    f32 depth[2];            /* 0x54: z range of the window's items */
    u32 style;               /* 0x5c */
    u32 state;               /* 0x60 */
    s32 dragging;            /* 0x64 */
    u32 color;               /* 0x68 */
    s32 key_handler_count;   /* 0x6c */
    struct LibWindowKeyHandler *key_handlers; /* 0x70: s39.h */
    SdkProc move_fn;         /* 0x74 */
    LibWindowFn resize_fn;   /* 0x78: lays the items out again (FileDlg_Layout, FileDlg_FitBackground) */
    LibWindowEventFn event_fn; /* 0x7c: called with the item id of an event (FileDlg_HandleEvent) */
    u32 unknown_80[3];       /* cleared by Lib_WindowCreate */
}; /* 0x8c bytes (FileDlg_Create allocates a popup window of 0x8c; g_fileDlgWindow) */
/* List-box state (Lib_ListBoxCreate; LibFileBrowser.list). */
typedef struct LibListView {
    LibWindow *window;       /* 0x00: the owner window */
    const char **texts;      /* 0x04: one string per entry */
    u32 *text_colors;        /* 0x08: ARGB per entry; NULL = the item's color2 */
    s32 count;               /* 0x0c: entries */
    s32 selected;            /* 0x10: selected entry; -1 = none */
    s32 cursor;              /* 0x14: drawn in black with item style 0x8000 */
    s32 first_visible;       /* 0x18: top entry drawn (Lib_WindowDrawListBox); the scroll bar's target */
    s32 visible_count;       /* 0x1c: columns * rows, at most count (Lib_ListBoxLayout) */
    s32 columns;             /* 0x20: 1 unless the item has LIB_ITEM_STYLE_COLUMNS (s57.h) */
    s32 rows;                /* 0x24: entries per column */
    f32 bar_width;           /* 0x28: width of the selection bar (a column's width) */
    u32 bar_color;           /* 0x2c: selection bar (with item style 0x10000) */
    u32 selected_text_color; /* 0x30 */
    struct LibFileBrowser *owner; /* 0x34: the file browser that made it; NULL for a plain list box */
} LibListView; /* 0x38 bytes */
/* A growable array (LibFileBrowser): Lib_FileBrowserAddEntry grows it in 4 KB steps. */
typedef struct LibGrowBuf {
    void *data;              /* 0x00: Mem_AllocAligned */
    s32 elem_size;           /* 0x04: bytes */
    s32 capacity;            /* 0x08: elements allocated */
} LibGrowBuf; /* 0x0c bytes */
/* A directory list control (Lib_FileBrowserCreate). Entries are the files, then the directories ("<name>"),
 * then any others; flags are LIB_FILEBROWSER_* (s56.h). */
typedef struct LibFileBrowser {
    char dir[0x100];         /* 0x000: the directory listed (Lib_FileBrowserSetPath) */
    char patterns[0x100];    /* 0x100: file patterns, a list for Str_NextListItem; "" = "*.*" */
    s32 item_count;          /* 0x200: entries listed (FileDlg shows it as "%4d files") */
    s32 unknown_204;         /* cleared by Lib_FileBrowserSetPath */
    s32 dir_count;           /* 0x208: directory entries (after the files) */
    s32 entry_count;         /* 0x20c: file entries (the first ones) */
    u32 color_210;           /* 0x210: 0xff00ff00, not read here */
    u32 dir_color;           /* 0x214: text colour of a directory (Lib_FileBrowserCreate's color2) */
    u32 file_color;          /* 0x218: text colour of a file (black) */
    u32 flags;               /* 0x21c: Lib_FileBrowserCreate's flags; FileDlg_Refresh copies bit 0x20 */
    u32 names_used;          /* 0x220: bytes used in names (the next name's offset) */
    s32 selection;           /* 0x224: the entry selected last (Lib_FileBrowserOnEvent compares it) */
    s32 id;                  /* 0x228: Lib_FileBrowserCreate's id */
    LibWindow *window;       /* 0x22c: the owner window */
    LibListView *list;       /* 0x230: the list item it creates; list->owner points back here */
    LibGrowBuf names;        /* 0x234: the entry names, each NUL-terminated (elem_size 1) */
    LibGrowBuf entries;      /* 0x240: const char * per entry (list->texts); a name offset while scanning */
    LibGrowBuf colors;       /* 0x24c: u32 text colour per entry (list->text_colors) */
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

#endif
