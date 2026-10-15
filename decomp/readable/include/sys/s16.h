/* S16: PowerVR vertex output, 2D rectangles and sprites, bitmap text, debug alerts and the scene bench. */
#ifndef S16_H
#define S16_H

struct Entity;

/* ---- Tile accelerator (TA) vertex output ----
 * r14 is the TA write pointer: each vertex is 0x20 bytes written at sh4_r(14), then r14 += 0x20
 * (readable code: sh4_r(14) / sh4_set_r(14, v)). A strip ends with a PVR_PCW_VERTEX_END vertex. */
#define PVR_PCW_VERTEX 0xe0000000u      /* parameter control word: a vertex inside a strip */
#define PVR_PCW_VERTEX_END 0xf0000000u  /* parameter control word: the last vertex of a strip */
#define PVR_VERTEX_SIZE 0x20u           /* bytes per TA vertex (the r14 step) */
#define PVR_OFFSET_ARGB_NONE 0xff000000u /* offset colour: opaque black, adds nothing */

/* A vertex position as the PvrVertex_Write* functions read it (S07's 8c051190 builds one). */
typedef struct TaVertexPos {
    f32 zero;                    /* 0x00: always 0.0f, not read */
    Vec3 pos;                    /* 0x04: screen x, y and depth (1/w) */
} TaVertexPos; /* 0x10 bytes */

/* A Gouraud (untextured, packed colour) TA vertex as written at r14. */
typedef struct PvrVertexColor {
    u32 pcw;                     /* 0x00: PVR_PCW_* */
    f32 x, y, z;                 /* 0x04 */
    u32 unused_10[2];            /* 0x10: not written */
    u32 argb;                    /* 0x18 */
    u32 unused_1c;               /* 0x1c: not written */
} PvrVertexColor; /* 0x20 bytes */

/* A textured (packed colour) TA vertex as written at r14. */
typedef struct PvrVertexTex {
    u32 pcw;                     /* 0x00: PVR_PCW_* */
    f32 x, y, z;                 /* 0x04 */
    f32 u, v;                    /* 0x10 */
    u32 base_argb;               /* 0x18 */
    u32 offset_argb;             /* 0x1c: PVR_OFFSET_ARGB_NONE when unused */
} PvrVertexTex; /* 0x20 bytes */

/* Colours and texture coordinates of one vertex, for PvrVertex_WriteTexAttr (stored in reverse of the output). */
typedef struct PvrTexAttr {
    u32 offset_argb;             /* 0x00 -> PvrVertexTex.offset_argb */
    u32 base_argb;               /* 0x04 -> PvrVertexTex.base_argb */
    f32 u;                       /* 0x08 */
    f32 v;                       /* 0x0c */
} PvrTexAttr; /* 0x10 bytes */

/* The rectangle functions pick g_pvrHeaders[] with S15's PVR_HEADER_* bits (s15.h). */

/* ---- Frame hooks ---- */

/* g_frameBeginFn, g_frameEndFn, g_frameIsOpenFn: render frame callbacks, NULL when unset. */
typedef s32 (*FrameHookFn)(void);

/* ---- Tick timer (S09's Timer_* functions) ---- */

/* A millisecond tick timer: Timer_Reset sets start; Timer_Lap returns ticks since start and restarts. */
typedef struct TickTimer {
    u32 start;                   /* 0x00: tick count at the last reset */
    s32 elapsed;                 /* 0x04: ticks measured by the last lap */
} TickTimer; /* 0x8 bytes */

/* ---- Text ----
 * Text_Draw draws with g_currentFont, g_textColor and g_textOutlineColor; glyph c uses glyph_uv[c - 32]. */
#define TEXT_CENTER (-32768.0f)        /* as the x (or y) of Text_Draw: centre the text on the screen */
#define TEXT_NO_OUTLINE 0xffffffffu    /* g_textOutlineColor: no outline */
#define TEXT_FIRST_GLYPH 32            /* the character of glyph_uv[0] (space) */
#define TEXT_COLOR_DEBUG 0xff00ff00u   /* green: Debug_DrawMeshNodePoints labels */
#define TEXT_PRINTF_BUFFER 1000        /* Text_Printf / Debug_Alertf format buffer (a local char array) */

/* ---- Radar blips (Hud_DrawRadarBlip) ----
 * blip 1..12: team = (blip - 1) / 3 (index into g_teamColors), shape = (blip - 1) % 3 + 1. */
#define RADAR_BLIP_PER_TEAM 3
#define RADAR_SHAPE_SQUARE 1
#define RADAR_SHAPE_CROSS 2
#define RADAR_SHAPE_TRIANGLE 3

/* ---- Debug ---- */

/* MeshNode (s17.h) fields not declared there yet (requested from S17). */
#define MESH_NODE_POINTS(n) (*(Transform **)((u8 *)(n) + 0x44))                    /* model points, posed */
#define MESH_NODE_POINT_COUNT(n) (*(const u32 *)((const u8 *)(n)->mesh + 0x40))    /* Mesh +0x40 */

#endif
