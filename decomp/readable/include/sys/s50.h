/* S50: display driver, colour depth and display mode enumeration (a desktop-style enumeration API on top of
 * Kamui). Lib_DisplayDriverEnum adds one device ("Kamui V%d"); Lib_DisplayModeEnum rebuilds the colour depth
 * list and g_displayModes (S05's DisplayModeInfo, DISPLAY_MODE_INFO_MAX) and picks g_displayModeIndex. */
#ifndef S50_H
#define S50_H

/* One display device (g_displayDevices, counted by S05's g_displayDeviceCount; g_displayDevice selects one). */
typedef struct LibDisplayDevice {
    char name[0x32];         /* 0x00: "Kamui V<version>" (g_strKamuiVersionFmt) */
    char description[0x32];  /* 0x32: a copy of name */
    s32 type;                /* 0x64: LIB_DISPLAY_DEVICE_KAMUI */
} LibDisplayDevice; /* 0x68 bytes */

#define LIB_DISPLAY_DEVICE_MAX 10
#define LIB_DISPLAY_DEVICE_KAMUI 2 /* Lib_DisplayModeEnum lists the Kamui modes only for this type */

/* One colour depth (g_libColorDepths): entry 0 is "ALL" (bits 0), the others are added by
 * Lib_ColorDepthListAdd with Text_FormatInt(bits) as the name. */
typedef struct LibColorDepth {
    char name[0x14];         /* 0x00 */
    s32 bits;                /* 0x14: bits per pixel; 0 = all */
} LibColorDepth; /* 0x18 bytes */

#define LIB_COLOR_DEPTH_MAX 10

/* Lib_DisplayModeListAddKamui: every mode is 16 bpp; the name (g_strDisplayModeFmt) ends in 'I' when the
 * table entry's flag is 1 (interlaced), else ' '. Only g_displayModeTable[0] is read (the loop ends after one
 * entry). */
#define LIB_DISPLAY_MODE_BPP 16
#define LIB_DISPLAY_MODE_INTERLACED 1
#define LIB_DISPLAY_MODE_CHAR_INTERLACED 'I'
#define LIB_DISPLAY_MODE_CHAR_PROGRESSIVE ' '
#define LIB_DISPLAY_MODE_NONE (-1) /* Lib_DisplayModeFindBest: no mode is large enough */

#endif
