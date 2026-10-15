/* S02: files and resources (original sources ressGhq.c and loadscene.c). The generic file layer (File_*) over
 * three back ends: the GD-ROM file system (Fs_*, S32), the host link (HostFile_*, Lib_Low*) and a mounted HQR
 * pack (HqrFs_*, read through Lib_Stream*); the HQR container format (Hqr_*); the resource buffer (ResBuf_*);
 * the game resource file (.GHQ) loaded into a GameWorld (Ghq_*); the scene header applied to the world
 * (Scene_*); model (.BOD) and effect (.FXB) files; sound banks uploaded to sound RAM; text tables; screenshots.
 * GameWorld is S29's (s29_world.h, after this header): the WORLD_* macros below expand where used. */
#ifndef S02_H
#define S02_H

struct GameWorld;

/* ---- Files ----
 * A FileHandle is a GDFS (g_fsUseGdrom), a host file descriptor (Lib_LowOpen) or an HqrStream pointer
 * (g_fileFromHqr), as the back end in use gives it; 0 = the open failed. */
typedef s32 FileHandle;

#define FILE_MODE_READ 0         /* File_Open mode */
#define FILE_MODE_WRITE 1
#define FILE_MODE_RDWR 2
#define FILE_LOW_READ 0x200      /* Lib_LowOpen flags of each mode (host back end) */
#define FILE_LOW_WRITE 0x221
#define FILE_LOW_RDWR 0x202
#define FILE_HOST_CHUNK 0x8000   /* host reads and writes go in chunks of this size */

#define FILE_SEEK_SET 0          /* whence of the *_Seek functions */
#define FILE_SEEK_CUR 1
#define FILE_SEEK_END 2

/* g_fileError: why the last load failed (g_fileErrorText holds the message). */
#define FILE_ERR_NONE 0
#define FILE_ERR_NO_MEMORY 1
#define FILE_ERR_NOT_FOUND 2
#define FILE_ERR_BAD_ARGUMENTS 3
#define FILE_ERR_NOT_OBJECT 4    /* a model or effect file without its tags */
#define FILE_ERR_READ 7

/* File_IoCallback ops (the callback given to the SDK's loaders). */
#define FILE_IO_OPEN 0
#define FILE_IO_READ 1
#define FILE_IO_CLOSE 2
#define FILE_IO_SIZE 3
#define FILE_IO_LOAD 4
#define FILE_IO_REWIND 5

/* ---- HQR containers ----
 * An HQR file starts with a table of u32 entry offsets; the first offset / 4 - 1 is the entry count. Each entry
 * is a 10-byte header followed by its data: size bytes stored (HQR_MODE_STORED) or packed_size bytes of LZ data
 * whose shortest match is mode + 1 bytes (Hqr_Expand). */
#define HQR_MODE_STORED 0
#define HQR_MODE_LZ_SHORT 1
#define HQR_MODE_LZ_LONG 2
#define HQR_HEADER_READ_SIZE 10  /* bytes of an HqrEntryHeader read from the file */

typedef struct HqrEntryHeader {
    u32 size;                /* 0x00: unpacked bytes */
    u32 packed_size;         /* 0x04: bytes in the file */
    s16 mode;                /* 0x08: HQR_MODE_* */
    u16 pad_0a;
} HqrEntryHeader; /* 0x0c bytes in memory, 10 in the file */

typedef struct HqrFile {
    FileHandle file;         /* 0x00 */
    u32 *offsets;            /* 0x04: entry offsets (Hqr_Open) */
    s32 count;               /* 0x08: entries */
} HqrFile; /* 0x0c bytes */

/* ---- Mounted HQR pack (HqrFs_*) ----
 * HqrFs_Mount opens <name>.HQR and its name list <name>.LST: line i names entry i. A line starting with '#'
 * is skipped unless it is HQR_LST_EMPTY; so is a line whose first character is a control or space. Files
 * opened from the pack are read whole into an HqrStream (the layout Lib_Stream* use). */
#define HQR_LST_EMPTY "#EMPTY"
#define HQR_LIST_MAX_LINES 1000  /* Lib_TokenListCreate limit for the .LST */

typedef struct HqrFsEntry {
    u32 unknown_00;
    u32 size;                /* 0x04: unpacked bytes */
} HqrFsEntry; /* 0x08 bytes, one per .LST line */

/* An entry opened from the pack: the SDK's LibStream (sdk_lib.h; name, size, data from
 * Mem_AllocAligned(size + HQR_STREAM_SLACK), cur, ...). */
typedef LibStream HqrStream; /* 0x114 bytes */

#define HQR_STREAM_SLACK 0x805   /* extra bytes allocated after the data */

/* ---- Resource buffer ----
 * One block (ResBuf_Init) that resources are carved from in order: g_resBuf .. g_resBufCur is used, the rest up
 * to g_resBufEnd is free. Hqr_ReadEntryData reads packed data to the free end and expands it in place. */

/* ---- Game resource file (.GHQ) ----
 * An HQR whose entries are the tables of a world. Ghq_LoadTable loads an entry into the resource buffer; with
 * a fixup it is a count, then count byte offsets, each turned into a pointer and passed to the fixup. */
typedef void (*GhqFixupFn)(void *item);

#define GHQ_SCENE_DATA 0         /* SceneHeader (WORLD_SCENE_DATA) */
#define GHQ_TEXTURES 1
#define GHQ_SOUNDS 2             /* SoundBank, uploaded to sound RAM */
#define GHQ_TABLE_3 3            /* WORLD_TABLE_1D4, not relocated */
#define GHQ_MESHES 4             /* fixup Ghq_ResolveMesh */
#define GHQ_ANIMS 5              /* fixup Ghq_NoFixup */
#define GHQ_EFFECTS 6            /* fixup Ghq_ResolveEffect */
#define GHQ_SOUND_DEFS 7
#define GHQ_FONTS 8
#define GHQ_SYS_TEXTURES 9       /* in the system GHQ: the system texture pack */
#define GHQ_DEMO_50HZ 9          /* in a demo scene (scene group 10): demo data with g_displayAltMode */
#define GHQ_DEMO_60HZ 10
#define GHQ_OFFSET_COUNT 13      /* g_ghqOffsets */

/* ---- Scene header ----
 * The first GHQ entry. Its table offsets are relative to the header; Scene_ApplyHeader copies the counts and
 * the relocated pointers into the world (GameWorld offsets in comments). */
#define SCENE_VERSION 149

typedef struct SceneHeader {
    s32 version;             /* 0x00: SCENE_VERSION */
    u32 words[3];            /* 0x04: -> 0x000 (WORLD_HEADER_WORDS) */
    u32 word_10;             /* 0x10: -> 0x010 */
    s32 locator_count;       /* 0x14: -> 0x144 */
    u32 locators;            /* 0x18: -> 0x148 locators */
    s32 script_count;        /* 0x1c: -> 0x14c */
    u32 scripts;             /* 0x20: -> 0x150 scripts (an offset table, Reloc_Offsets) */
    s32 zone_count;          /* 0x24: -> 0x154 (grid_object_count) */
    u32 zones;               /* 0x28: -> 0x15c (WORLD_ZONES) */
    s32 var_count;           /* 0x2c: -> 0x160 */
    u32 var_offsets;         /* 0x30: -> 0x168; the initial values follow the var_count offsets */
    u32 vars_size;           /* 0x34: -> 0x164; bytes copied to global_vars */
    s32 layer_def_count;     /* 0x38: -> 0x170 */
    u32 layer_defs;          /* 0x3c: -> 0x174 */
    s32 script_blob_count;   /* 0x40: -> 0x178 */
    u32 script_blobs;        /* 0x44: -> 0x17c */
    s32 entity_count;        /* 0x48: -> 0x0a4 */
    u32 entity_descs;        /* 0x4c: -> 0x0a8 */
    s32 unit_def_count;      /* 0x50: -> 0x180 */
    u32 unit_defs;           /* 0x54: -> 0x184 */
    s32 weapon_def_count;    /* 0x58: -> 0x188 */
    u32 weapon_defs;         /* 0x5c: -> 0x18c */
    u32 occluder_block;      /* 0x60: -> 0x0c0 (mem.occluder_block) */
    u32 unknown_64;
    u32 value_68;            /* 0x68: -> 0x194 */
    u32 value_6c;            /* 0x6c: -> 0x190 */
    u32 value_70;            /* 0x70: -> 0x198 */
    u32 value_74;            /* 0x74: -> 0x1a4 */
    s32 sound_count;         /* 0x78: -> 0x1a8 */
    s32 texture_count;       /* 0x7c: -> 0x19c */
    s32 sys_texture_count;   /* 0x80: -> 0x1a0 */
    u32 value_84;            /* 0x84: -> 0x1ac */
} SceneHeader; /* 0x88 bytes */

#define OCCLUDER_BLOCK_HEADER 0x5c /* mem.occluders = occluder_block + this */
#define OCCLUDER_SIZE 0x174        /* mem.unknown_0c8 = occluders + count * this */

/* GameWorld words S29 has not declared (requests/S02.md). */
#define WORLD_SCENE_DATA(w) (*(SceneHeader **)((u8 *)(w) + 0xd4))  /* mem.unknown_0d4: GHQ entry 0 */
#define WORLD_HEADER_WORDS(w) ((u32 *)((u8 *)(w) + 0x00))          /* 3 words */
#define WORLD_WORD_10(w) (*(u32 *)((u8 *)(w) + 0x10))
#define WORLD_LOCATOR_COUNT(w) (*(s32 *)((u8 *)(w) + 0x144))
#define WORLD_SCRIPT_COUNT(w) (*(s32 *)((u8 *)(w) + 0x14c))
#define WORLD_VAR_COUNT(w) (*(s32 *)((u8 *)(w) + 0x160))
#define WORLD_VARS_SIZE(w) (*(u32 *)((u8 *)(w) + 0x164))
#define WORLD_VAR_OFFSETS(w) (*(u32 **)((u8 *)(w) + 0x168))
#define WORLD_LAYER_DEF_COUNT(w) (*(s32 *)((u8 *)(w) + 0x170))
#define WORLD_UNIT_DEF_COUNT(w) (*(s32 *)((u8 *)(w) + 0x180))
#define WORLD_WEAPON_DEF_COUNT(w) (*(s32 *)((u8 *)(w) + 0x188))
#define WORLD_VALUE_190(w) (*(u32 *)((u8 *)(w) + 0x190))
#define WORLD_VALUE_194(w) (*(u32 *)((u8 *)(w) + 0x194))
#define WORLD_VALUE_198(w) (*(u32 *)((u8 *)(w) + 0x198))
#define WORLD_TEXTURE_COUNT(w) (*(s32 *)((u8 *)(w) + 0x19c))
#define WORLD_SYS_TEXTURE_COUNT(w) (*(s32 *)((u8 *)(w) + 0x1a0))
#define WORLD_VALUE_1A4(w) (*(u32 *)((u8 *)(w) + 0x1a4))
#define WORLD_SOUND_COUNT(w) (*(s32 *)((u8 *)(w) + 0x1a8))
#define WORLD_VALUE_1AC(w) (*(u32 *)((u8 *)(w) + 0x1ac))
#define WORLD_TABLE_1D4(w) (*(void **)((u8 *)(w) + 0x1d4))          /* GHQ_TABLE_3 */

/* ---- Model and effect references ----
 * Model files (.BOD: tags BODY, MATS, TEXS) and effect files (.FXB: FXDT, FXDF, TEXS, VERS, BDYS, TOOL) hold
 * texture, material and model ids where pointers go. The resolvers turn each id into a pointer; an id that
 * resolves to 0 is reported to the error callback with g_fileError, except REF_ID_NONE and REF_ID_NONE_2.
 * Mesh_ResolveRefs walks the MeshGroups (Lib_MeshPartIter*): material and texture hold ids until resolved. */
typedef u32 (*RefResolveFn)(u32 id, void *arg);
typedef void (*RefErrorFn)(s32 code, void *item);

#define REF_ID_NONE 0xffffffffu
#define REF_ID_NONE_2 0xfffffffeu
#define MODEL_VERSION 5          /* BODY tag version */
#define EFFECT_VERSION_MIN 512   /* VERS tag */

/* EffectPart types and their reference: types 1 and 5 hold a texture id, type 2 a model id, type 4 none. The
 * id is the word at desc + 0x70 (inside FxEmitterDesc.unknown_6c; requests/S02.md). */
#define EFFECT_PART_TEXTURE 1
#define EFFECT_PART_MODEL 2
#define EFFECT_PART_PLAIN 4
#define EFFECT_PART_TEXTURE_B 5
#define EFFECT_PART_REF(p) (*(u32 *)((u8 *)&(p)->desc + 0x70))

/* ---- Sound banks ----
 * GHQ entry 2: count samples whose data offsets (from the bank) become sound-RAM addresses after the upload. */
typedef struct SoundBank {
    s32 count;               /* 0x00 */
    LibSoundSample samples[1]; /* 0x04: count samples, 0x18 bytes each */
} SoundBank;

/* ---- Text tables ----
 * A text file whose entries start with a pound sign (TEXT_TABLE_MARK) and a 3-digit index and colon
 * ("\xa3NNN:"); two marks end the file. */
#define TEXT_TABLE_MARK 0xa3
#define SCENE_LIST_MAX 88        /* GUTH.LST entries (g_sceneTable) */
#define SCENE_LIST_BUF_SIZE 0x2c00
#define TEXT_BUF_SIZE 0x19000    /* g_textBuf: the language text */

/* ---- Cutscenes and screenshots ---- */
#define CUTSCENE_BUMPER 0        /* "Bumper_LRTF.avi" */
#define CUTSCENE_INTRO 1         /* "Intro_LRTF.avi" */
#define CUTSCENE_FINAL 2         /* "Final_LRTF.avi" */
#define SCREENSHOT_BYTES 0xe1000 /* 640 x 480 x 3 */

#endif
