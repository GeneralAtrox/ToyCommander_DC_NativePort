/* S52: image loading. Lib_ImageLoad loads a file (File_LoadMalloc, unless g_texImageInMemory says the name is
 * already the data) and tries the decoders in turn: PVRT texture (Lib_ImageDecodePvr: the pixels stay in the
 * file, LibImageInfo.unknown_1c / rawFlag point at them), BMP (Lib_ImageDecodeBmp), Softimage PIC
 * (Lib_ImageDecodePic). BMP and PIC return new ARGB8888 pixels (Mem_AllocAligned). A failed decode sets
 * S02's g_fileError and formats g_fileErrorText. */
#ifndef S52_H
#define S52_H

/* g_fileError values set here (S02's FILE_ERR_NO_MEMORY is 1). */
#define LIB_IMAGE_ERR_NO_MEMORY 1       /* g_strImageNoMemory */
#define LIB_IMAGE_ERR_UNKNOWN_FORMAT 9  /* g_strImageUnknownFormat, only when g_fileError is still 0 */

/* Lib_ImageLoad's alpha scan: the top byte of each ARGB8888 pixel. */
#define LIB_IMAGE_ALPHA_MASK 0xff000000u
#define LIB_IMAGE_RGB_MASK 0x00ffffffu

/* ---- PVRT texture files ---- */

#define LIB_PVR_GBIX_ID 0x58494247u /* 'GBIX': an optional global index chunk before the PVRT chunk */
#define LIB_PVR_PVRT_ID 0x54525650u /* 'PVRT' */

/* A PVRT chunk header; the pixels follow it. */
typedef struct LibPvrtHeader {
    u32 id;                  /* 0x00: LIB_PVR_PVRT_ID (for GBIX: the chunk id) */
    u32 size;                /* 0x04: bytes after this word (GBIX: skip size + 8 bytes) */
    u32 format;              /* 0x08: pixel format (bits 0-7) and data format (bits 8-15) */
    u16 width;               /* 0x0c */
    u16 height;              /* 0x0e */
} LibPvrtHeader; /* 0x10 bytes */

#define LIB_PVR_PIXEL_MASK 0xffu
#define LIB_PVR_PIXEL_ARGB1555 0   /* 1 alpha bit, 5 bits per colour */
#define LIB_PVR_PIXEL_RGB565 1
#define LIB_PVR_PIXEL_ARGB4444 2
#define LIB_PVR_PIXEL_4 4          /* accepted with all channel bits 0 */
#define LIB_PVR_DATA_MASK 0xff00u
/* Data formats Lib_ImageDecodePvr refuses (returns 0). */
#define LIB_PVR_DATA_05 0x500u
#define LIB_PVR_DATA_06 0x600u
#define LIB_PVR_DATA_07 0x700u
#define LIB_PVR_DATA_08 0x800u
#define LIB_PVR_DATA_0B 0xb00u

/* ---- BMP files (read byte by byte: the headers are not aligned) ---- */

#define LIB_BMP_ID 0x4d42           /* 'BM' */
#define LIB_BMP_INFO_HEADER_SIZE 40 /* BITMAPINFOHEADER */
#define LIB_BMP_CORE_HEADER_SIZE 12 /* BITMAPCOREHEADER */
#define LIB_BMP_PALETTE_MAX 256

/* ---- Softimage PIC files (big-endian: Lib_ImageDecodePic swaps the header in place) ---- */

typedef struct LibPicHeader {
    u32 magic;               /* 0x00: swapped, not checked */
    u32 version;             /* 0x04: an f32, swapped as a word */
    char comment[0x50];      /* 0x08 */
    char id[4];              /* 0x58: "PICT" (g_strPicId) */
    u16 width;               /* 0x5c */
    u16 height;              /* 0x5e */
    u32 ratio;               /* 0x60: an f32, swapped as a word */
    u16 fields;              /* 0x64: LIB_PIC_FIELDS_FULL, compared unswapped */
    u16 pad;                 /* 0x66 */
} LibPicHeader; /* 0x68 bytes; the channel records follow */

#define LIB_PIC_FIELDS_FULL 0x0300 /* 3 (both fields) as read before the swap */

/* A channel record; the last one has chained == 0, and the pixel data follows it. */
typedef struct LibPicChannel {
    u8 chained;              /* nonzero: another record follows */
    u8 size;                 /* bits per channel: only 8 is decoded */
    u8 type;                 /* LIB_PIC_TYPE_RLE set: run-length coded */
    u8 channels;             /* LIB_PIC_CHANNEL_* */
} LibPicChannel;

#define LIB_PIC_CHANNEL_SIZE 8
#define LIB_PIC_MAX_CHANNEL_RECORDS 2
#define LIB_PIC_TYPE_RLE 0x2
#define LIB_PIC_CHANNEL_RED 0x80
#define LIB_PIC_CHANNEL_GREEN 0x40
#define LIB_PIC_CHANNEL_BLUE 0x20
#define LIB_PIC_CHANNEL_ALPHA 0x10

#endif
