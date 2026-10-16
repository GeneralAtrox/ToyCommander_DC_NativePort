/* S32: memory, string and path utilities, the gdFs file layer with its directory cache, the Anim.c chunk
 * reader, the current strip head and the texture pool, and a debug file dialog. */
#ifndef S32_H
#define S32_H

struct SpriteTexture;

/* ---- Memory ----
 * Mem_AllocAligned/Mem_AllocAligned32 round the heap block up to 4/32 bytes and store the distance to the real
 * block start in the byte just before the returned pointer; Mem_FreeAligned subtracts it again. */
#define MEM_ALIGN_SMALL 4
#define MEM_ALIGN_LARGE 32
#define MEM_COPY_SQ_XOR 0x6c000000u /* Mem_CopyBlocks32 xors the source address with this */

/* ---- Strings and paths ----
 * Path_Split(path, drive, dir, fname, ext) fills the parts that are not NULL; ext is its 5th argument, passed
 * on the stack (raw C does not show it). The Path_Get* helpers return one part in g_pathResult:
 *   Path_GetBaseName: Path_Split(path, NULL, NULL, g_pathResult, NULL)
 *   Path_GetExt:      Path_Split(path, NULL, NULL, NULL, g_pathResult)
 *   Path_GetFileName, Path_GetDir: split into locals, then Path_Make(g_pathResult, ...). */
#define PATH_MAX_LEN 0x100   /* g_pathResult and the path buffers on the stack */
#define PATH_LIST_SEP ';'    /* separator of Str_NextListItem lists */
#define CTYPE_LOWER 0x02     /* g_ctypeTable bit: lower-case letter */

/* A table of strings separated by control characters (bytes below 0x20), used by StrList_Get. */
typedef struct StrList {
    const char *data;
    s32 size; /* bytes */
} StrList;

/* ---- gdFs file layer ---- */

/* One entry of a gdFs directory record. */
typedef struct FsDirEntry {
    u8 unknown_00[0x8];
    u8 flags;            /* FS_DIRENT_DIRECTORY */
    u8 unknown_09;
    char name[0x22];
} FsDirEntry; /* 0x2c bytes */

#define FS_DIRENT_DIRECTORY 0x02

/* A gdFs directory record (GDFS_DIRREC): its size for n entries is 16 + n * 0x2c. */
typedef struct FsDirRec {
    s32 count;           /* entries read */
    u8 unknown_04[0xc];
    FsDirEntry entries[1]; /* count entries */
} FsDirRec;

#define FS_DIRREC_SIZE(n) (16 + (n) * 0x2c)
#define FS_MAX_OPEN 8
#define FS_MAX_DIRENT 0x400
#define FS_WORK_SIZE 0x1374
#define FS_READ_BUF_SIZE 0x2000
#define FS_INIT_RETRIES 200
#define FS_SECTOR_SIZE 0x800

/* A cached directory: one node per directory, read once at start-up (see DirCache_AddTree). */
typedef struct DirCacheNode {
    struct DirCacheNode *next;
    FsDirRec *dirrec;
    char path[0x100];
    void *dirbuf;        /* the block dirrec was created in */
} DirCacheNode; /* 0x10c bytes */

/* Result of Fs_FindFirst/Fs_FindNext and the Fs_DirFind* functions (the _finddata_t layout). */
typedef struct FindData {
    u32 attrib;
    u8 unknown_04[0xc];
    u32 size;
    char name[0x100];
} FindData;

/* ---- Anim.c chunk files (.A5D) ----
 * After the header come block_count blocks, each a 12-byte AnimBlock header and its data. */
typedef struct AnimFile {
    u32 node_count;      /* entries per pose record */
    u32 block_count;
} AnimFile;

typedef struct AnimBlock {
    u32 size;            /* bytes, header included: the next block starts at block + size */
    u32 info_a;
    u32 info_b;
} AnimBlock; /* data follows */

/* Record types inside a block: Anim_RecordSize gives the record size (in bytes) for each. */
#define ANIM_REC_POSE 1
#define ANIM_REC_BITS 2
#define ANIM_REC_FLAGS 100
#define ANIM_REC_200 200
#define ANIM_REC_202 202
#define ANIM_REC_203 203

typedef void (*AnimRecordFn)(AnimFile *anim, u32 block, const u32 *record, void *ctx);

/* g_animEventResolver: Anim_LoadA5D turns an event's name into its id with it (code ANIM_EVENT_EFFECT for
 * an effect, ANIM_EVENT_SOUND for a sound; s10.h); NULL leaves the ids unset. */
typedef u32 (*AnimEventResolveFn)(s32 code, const char *name);

/* Anim_ReadFrame output: node_count + 1 JointPose follow the header. ANIM_REC_POSE copies full poses;
 * ANIM_REC_BITS packs a per-node mask (ANIM_BITS_*); ANIM_REC_FLAGS sets ANIM_FRAME_HAS_FLAGS.
 * This is the header only: a caller's buffer is a LibAnimPoseBuf (s43.h, 0x2f0 bytes), never a bare AnimFrame. */
typedef struct AnimFrame {
    u32 info_a;          /* the block's info_a */
    u32 flags;           /* ANIM_FRAME_*; Anim_DispatchEvents adds 0x20/0x40/0x80 for records 202/200/203 */
} AnimFrame;

#define ANIM_FRAME_HAS_FLAGS 0x1
#define ANIM_BITS_ZERO_ROT 0x1
#define ANIM_BITS_ZERO_POS 0x2
#define ANIM_BITS_UNIT_SCALE 0x4

/* A growable u32 array tagged with two keys; AnimTrackList holds them. */
typedef struct AnimTrack {
    u32 key0;
    u32 key1;
    u32 count;
    u32 capacity;
    u32 *values;
} AnimTrack; /* 0x14 bytes */

typedef struct AnimTrackList {
    u32 count;
    u32 capacity;
    AnimTrack *items;
} AnimTrackList; /* 0xc bytes */

#define ANIM_GROW_STEP 8

/* ---- Strip head: the render state of a textured strip (Kamui), ending with the PVR global parameters.
 * The same layout as the SDK's LibSprite (texture at 0x24). Mouse_DrawCursor draws g_curStripHead at
 * g_mouseX/g_mouseY while g_mouseCursorOn is set and g_mouseCursorHidden is 0. ---- */
typedef struct StripHead {
    u8 unknown_00[0x10];
    f32 tex_width;       /* 16.0 when no texture was loaded */
    f32 tex_height;
    u8 unknown_18[0xc];
    struct SpriteTexture *texture; /* NULL: the head is not valid */
    u32 pcw;
    u32 isp;
    u32 tsp;
    u32 tcw;
} StripHead; /* 0x38 bytes */

/* A texture pool key: an 8-character name, or {0, id} when the S05 flag at 0x8c0fce00 is set. */
typedef union TextureKey {
    char name[8];
    struct {
        u32 zero;
        u32 id;
    } by_id;
} TextureKey;

/* One chunk read by Object_LoadMalloc from an .O5D file ({u32 tag; u32 size; data} records). */
typedef struct ObjectChunk {
    char tag[4];
    void *data;          /* allocated with Mem_Alloc */
    u32 size;
} ObjectChunk;

/* Polled by the main loop: non-zero asks the game to exit (see g_exitPollFn). */
typedef u32 (*ExitPollFn)(void);

/* An object together with the texture it holds; released by TexturedObject_Release. */
typedef struct TexturedObject {
    void *object;
    struct SpriteTexture *texture;
} TexturedObject;

/* ---- Debug file dialog ---- */
#define FILEDLG_PANE_ID 0x70000008u  /* widget ids passed to the GUI library */
#define FILEDLG_PANE2_ID 0x70000009u

typedef struct FileDialog {
    char full_path[0x200]; /* 0x000: dir + name, built by FileDlg_BuildPath */
    char ext_list[0x100];  /* 0x200: extension filters, ';'-separated */
    char name[0x100];      /* 0x300 */
    char dir[0x100];       /* 0x400 */
    char status_text[0x50]; /* 0x500: "%4d files" (g_strFileCountFmt) */
    LibWindow *window;     /* 0x550 */
    LibWindow *popup;      /* 0x554: 0x8c-byte popup window, created by FileDlg_Create */
    u8 unknown_558[0x8];
    LibFileBrowser *browser;  /* 0x560: file list pane */
    LibFileBrowser *browser2; /* 0x564: second pane */
    LibListView *list;     /* 0x568: the popup's list box (Lib_ListBoxCreate); list->selected */
    LibWinItem *list_item; /* 0x56c: its window item (Lib_WindowFindItemByType(popup, id, 0x1000)) */
    s32 split_cols;        /* 0x570 */
    f32 split_pos;         /* 0x574 */
    s32 col;               /* 0x578: grid rect from FileDlg_LayoutGrid */
    s32 row;               /* 0x57c */
    s32 cols;              /* 0x580 */
    s32 rows;              /* 0x584 */
    f32 split_rect[4];     /* 0x588: FileDlg_UpdateSplitter */
    u32 focus_id;          /* 0x598: FILEDLG_PANE_ID or FILEDLG_PANE2_ID */
    u32 flags;             /* 0x59c: FILEDLG_SINGLE_PANE */
    s32 id;                /* 0x5a0 */
    char **filters;        /* 0x5a4 */
    u32 preview_on;        /* 0x5a8: the preview texture is loaded (FileDlg_ReleasePreview clears it) */
} FileDialog; /* 0x5ac bytes */

#define FILEDLG_SINGLE_PANE 0x8
#define FILEDLG_MUST_EXIST 0x2
#define FILEDLG_CONFIRM_OVERWRITE 0x4

#endif
