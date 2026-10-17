/* SDK libraries: SHC C runtime, Audio64, Kamui2, Shinobi (sy/pd/gd/bu) and the developer's own library.
 * Types used through the library functions' parameters only. The developer library is in sdk_lib.h. */
#ifndef SDK_H
#define SDK_H

/* A code pointer whose signature is not known; callers cast their function to it. */
typedef void (*SdkProc)(void);

/* ---- SHC C runtime ---- */

/* Result of the SHC div() helper (Shc_Div), written through a hidden pointer on the stack. */
typedef struct ShcDivResult {
    s32 quot;
    s32 rem;
} ShcDivResult;

#define SHC_ERRNO_INF 1100   /* errno: result out of range (Inf) */
#define SHC_ERRNO_NAN 1101 /* errno: result is NaN */
#define SHC_ERRNO_DIV0 1102 /* errno: division by zero */

/* qsort's element comparison: < 0, 0 or > 0. */
typedef s32 (*ShcCompareFn)(const void *a, const void *b);

/* ---- Audio64 (ac* = AICA commands, am* = manager) ---- */

/* This 1999 library's acDigiPlayWithParameters is R10's without directLevel: the last two arguments are the loop
 * start and end in frames (read from its command 0xad), and its loop flags are AC_LOOP_ON 0xff / AC_LOOP_OFF 0.
 * Volume (0..15) and pan (0..31, AM pan >> 2) go to the driver as they are. */
#define AM_DRIVER_AUDIO64 1 /* amSelectDriver: audio64.drv */
#define AM_DRIVER_MIDIDA 2  /* amSelectDriver: MidiDa.drv */

/* ---- Kamui2 (PowerVR) ---- */

/* Kamui2's own structures (the surface is only passed by pointer). */
typedef struct KMSURFACEDESC KMSURFACEDESC;               /* texture / frame buffer surface (a
                                                           * SpriteTexture holds 0x20 bytes of it) */
typedef struct KMVERTEXBUFFDESC KMVERTEXBUFFDESC;         /* vertex buffer of a render pass */
typedef struct KMSYSTEMCONFIGSTRUCT KMSYSTEMCONFIGSTRUCT; /* display / buffer configuration */

/* One render pass of a KMSYSTEMCONFIGSTRUCT (kmEndPass steps KMVERTEXBUFFDESC.pass by 0x38). */
typedef struct KmPassInfo {
    u8 unknown_00[0x10];
    f32 list_buffer_pct[5];  /* 0x10: share of the vertex buffer per list (PVR_PASS_LIST_* order), percent */
    u8 unknown_24[0x14];
} KmPassInfo; /* 0x38 bytes */
#define KM_PASS_MAX 8

/* The vertex buffer of a render pass (g_vertexBuffer). Kamui reads words 0x00 / 0x08 / 0x18 only; the size is
 * the room up to the next global (g_beginSceneArg). */
struct KMVERTEXBUFFDESC {
    u32 *list_starts;        /* 0x00: u32[PVR_LIST_COUNT], set by kmBeginPass (VB_LIST_START) */
    u32 unknown_04;
    void *state;             /* 0x08: Kamui's pass state */
    u8 unknown_0c[0xc];
    KmPassInfo *pass;        /* 0x18: the current pass (kmBeginScene: config passes[0]; kmEndPass: + 1) */
    u32 unknown_1c;
}; /* 0x20 bytes */

/* Kamui's system configuration (g_kmConfig, initialised data; kmBeginScene / kmEndScene). */
struct KMSYSTEMCONFIGSTRUCT {
    u32 size;                       /* 0x00: sizeof, 0x1f8 */
    u32 flags;                      /* 0x04 */
    KMSURFACEDESC **frame_buffers;  /* 0x08 */
    u32 frame_buffer_count;         /* 0x0c: 2 */
    u8 unknown_10[0x14];            /* 0x10: texture memory 0x400000, texture struct counts 0x1000 / 0x400 */
    KMVERTEXBUFFDESC *vertex_buffer_desc; /* 0x24: &g_vertexBuffer */
    u32 vertex_bank_count;          /* 0x28: 2 */
    void *vertex_buffer;            /* 0x2c: allocated by Pvr_SetDisplayMode, freed by Display_Shutdown */
    u32 vertex_buffer_size;         /* 0x30: bank size * vertex_bank_count */
    u32 pass_count;                 /* 0x34: 1 */
    KmPassInfo passes[KM_PASS_MAX]; /* 0x38 */
}; /* 0x1f8 bytes */

/* Km_GetVersionInfo's result block: it writes all three words (callers reserve the 12 bytes). */
typedef struct KmVersionInfo {
    u32 size;            /* 0x00: 0x10 (what "Kamui V%d" prints) */
    u32 kamui_version;   /* 0x04: 0x03000000 */
    u32 library_version; /* 0x08: 0x08000000 */
} KmVersionInfo; /* 0x0c bytes */

/* Called from Kamui's interrupt handlers (Km_SetCallback). */
typedef void (*KmCallbackFunc)(void *arg);

#define KM_CALLBACK_SLOT_8 8   /* the game installs its frame callback here */
#define KM_CALLBACK_SLOT_11 11 /* Km_SetCallback11 */

/* Kamui's driver state (g_kmDriverState, 0x8c10f52c; used by Kamui code 8c06bd80..8c06cfdc). Only the words
 * the game writes are declared. */
typedef struct KmDriverState {
    u8 unknown_000[0x754];
    s32 vsync_wait;          /* 0x754: frames - 1 between frame flips (Gfx_SetVsyncInterval) */
    u8 unknown_758[0x34];
    s32 vsync_wait_neg;      /* 0x78c: written for frames <= 0 only: 1 - frames */
} KmDriverState;

/* ---- Shinobi: gdFs (GD-ROM file system) ---- */

typedef struct GdfsHandle *GDFS;          /* an open file */
typedef struct GdfsDirRec *GDFS_DIRREC;   /* a directory record: header + 0x2c bytes per entry */

#define GDD_SEEK_SET 0
#define GDD_SEEK_CUR 1
#define GDD_SEEK_END 2

#define GDFS_ERR_NOT_OPEN (-10) /* returned for a NULL / closed handle */
#define GDFS_ERR_BUSY (-13)    /* drive busy: the game retries */
#define GDFS_ERR_ALIGN (-14)   /* gdFsReqRd32: the buffer is not 32-byte aligned */

/* gdFsGetDrvStat values. */
#define GDD_DRVSTAT_BUSY 0
#define GDD_DRVSTAT_PAUSE 1
#define GDD_DRVSTAT_STANDBY 2
#define GDD_DRVSTAT_PLAY 3
#define GDD_DRVSTAT_SEEK 4
#define GDD_DRVSTAT_SCAN 5
#define GDD_DRVSTAT_OPEN 6
#define GDD_DRVSTAT_NODISC 7
#define GDD_DRVSTAT_RETRY 8
#define GDD_DRVSTAT_ERROR 9

/* ---- Shinobi: bu (backup memory / VMU) ---- */

/* A file time stamp. */
typedef struct BUS_TIME {
    u16 year;
    u8 month;
    u8 day;
    u8 hour;
    u8 minute;
    u8 second;
    u8 dayOfWeek;
} BUS_TIME; /* 8 bytes */

/* What buGetFileInfo fills (the SDK's BUS_FILEINFO). */
typedef struct BuFileInfo {
    u32 fileSize;   /* bytes: blocks * block size */
    u16 blocks;
    u8 unknown_06;  /* a flag compared with a constant */
    u8 unknown_07;
    u16 unknown_08;
    BUS_TIME time;  /* +0x0a */
} BuFileInfo;
typedef BuFileInfo BUS_FILEINFO; /* the SDK's name (the port kit's memory card module uses it) */

/* What buGetDiskInfo fills (the SDK's BUS_DISKINFO, from the memory card's system block). */
typedef struct BuDiskInfo {
    u8 volumeLabel[0x20];
    u16 totalBlocks;      /* +0x20: last block + 1 */
    u16 unknown_22;       /* u16 block counts */
    u16 unknown_24;
    u16 freeBlocks;       /* +0x26 (Vmu code reads it) */
    u16 unknown_28;
    u16 unknown_2a;
    u16 blockSize;        /* +0x2c: bytes per block */
    u16 unknown_2e;
    BUS_TIME time;        /* +0x30: format time */
} BuDiskInfo; /* 0x38 bytes */
typedef BuDiskInfo BUS_DISKINFO; /* the SDK's name */

#define BU_DRIVE_BUSY (-1) /* buStat, buExit, buGetDiskInfo */
#define BU_ERR_DISK_NOT_READY (-0xff) /* buGetDiskInfo: no usable disk (BUD_ERR_NO_DISK) (the game handles it apart) */

/* ---- Shinobi: system ---- */

/* syCblCheck values. */
#define SYE_CBL_VGA 0

/* syRtcGetDate output. */
typedef struct SYS_RTC_DATE {
    u16 year;
    u8 month;
    u8 day;
    u8 hour;
    u8 minute;
    u8 second;
    u8 dayOfWeek; /* computed from the date */
    u8 ageOfMoon; /* computed from the date */
    u8 unknown_09;
} SYS_RTC_DATE; /* 10 bytes */

/* Sy_CfgGetLanguage values. */
#define SY_CFG_LANG_JAPANESE 0
#define SY_CFG_LANG_ENGLISH 1
#define SY_CFG_LANG_GERMAN 2
#define SY_CFG_LANG_FRENCH 3
#define SY_CFG_LANG_SPANISH 4
#define SY_CFG_LANG_ITALIAN 5

/* ---- Shinobi: peripherals ---- */

/* pdVibMxStart parameter (vibration pack). */
typedef struct PDS_VIBPARAM {
    u8 unit;   /* vibration unit number (1) */
    u8 flag;   /* bit 0: continuous */
    s8 power;  /* -7..7 */
    u8 freq;
    u8 inc;
    u8 unknown_05[3];
} PDS_VIBPARAM; /* 8 bytes */

#include "sdk_lib.h"

#endif
