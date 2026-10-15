/* S45: engine library system (project.json extra_functions); designed by its designer.
 * The near-plane clipper for untextured (Gouraud, float colour) triangle strips. The game calls the vertex
 * handler through g_clipVertexColorFn (S18): each handler stores the vertex in g_clipColorStrip, writes TA
 * vertices at r14 and installs the handler for the next vertex. Lib_ClipStripEndColor ends the strip. */
#ifndef S45_H
#define S45_H

/* A strip vertex position as the game passes it (pos4). */
typedef struct LibClipPos {
    f32 depth;               /* 0x00: view z; an edge is cut where it equals g_nearZ */
    f32 x;                   /* 0x04: projected x (view x / depth) */
    f32 y;                   /* 0x08: projected y */
    f32 inv_w;               /* 0x0c: 1/depth, the TA z; negative = behind the near plane */
} LibClipPos; /* 0x10 bytes */

/* A strip vertex colour: the rgb the game passes, then the alpha argument. */
typedef struct LibClipColor {
    f32 rgb[3];              /* 0x00 */
    f32 alpha;               /* 0x0c */
} LibClipColor; /* 0x10 bytes */

/* A TA vertex with float colour (vertex type 1), as written at r14. */
typedef struct LibPvrVertexColorF {
    u32 pcw;                 /* 0x00: PVR_PCW_VERTEX or PVR_PCW_VERTEX_END (s16.h) */
    f32 x, y, z;             /* 0x04 */
    f32 a, r, g, b;          /* 0x10 */
} LibPvrVertexColorF; /* 0x20 bytes */

/* g_clipColorStrip.behind_mask: which of the last three vertices are behind the near plane. */
#define LIB_CLIP_BEHIND_OLDEST 0x1
#define LIB_CLIP_BEHIND_PREV 0x2
#define LIB_CLIP_BEHIND_NEWEST 0x4
#define LIB_CLIP_BEHIND_ALL 0x7

/* The last three vertices of the strip being clipped. Each new vertex is copied into the slot the oldest
 * pointer names, and the pointers rotate. */
typedef struct LibClipColorStrip {
    LibClipColor color_slots[3]; /* 0x00 */
    LibClipColor *colors[3];     /* 0x30: oldest, previous, newest */
    LibClipPos pos_slots[3];     /* 0x3c */
    LibClipPos *pos[3];          /* 0x6c: oldest, previous, newest */
    u32 behind_mask;             /* 0x78: LIB_CLIP_BEHIND_* (shifted right by one per vertex) */
    u32 parity;                  /* 0x7c: strip winding of the newest triangle (0 or 1) */
} LibClipColorStrip; /* 0x80 bytes */

#endif
