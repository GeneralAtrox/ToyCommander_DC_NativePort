/* S46: engine library system (project.json extra_functions); designed by its designer.
 * The near-plane clipper for textured strips (float base and offset colours): the textured twin of S45, called
 * through g_clipVertexTexFn (S18) and ended by Lib_ClipStripEndTex. LibClipPos and the LIB_CLIP_BEHIND_* bits are
 * in s45.h. */
#ifndef S46_H
#define S46_H

/* A textured strip vertex's attributes as the handlers store them. */
typedef struct LibClipTexAttr {
    f32 offset_rgb[3];       /* 0x00: the offsetRgb argument */
    f32 base_rgb[3];         /* 0x0c: the baseRgb argument */
    f32 uv[2];               /* 0x18 */
    f32 alpha;               /* 0x20: base alpha (the alpha argument) */
} LibClipTexAttr; /* 0x24 bytes */

/* A textured TA vertex with float colours (vertex type 2, 64 bytes), as written at r14. */
typedef struct LibPvrVertexTexF {
    u32 pcw;                 /* 0x00: PVR_PCW_VERTEX or PVR_PCW_VERTEX_END (s16.h) */
    f32 x, y, z;             /* 0x04 */
    f32 u, v;                /* 0x10 */
    u32 unused_18[2];        /* 0x18: not written */
    f32 base_a, base_r, base_g, base_b; /* 0x20 */
    f32 offset_a, offset_r, offset_g, offset_b; /* 0x30: offset_a is Lib_VtxEmitTexF's offsetAlpha */
} LibPvrVertexTexF; /* 0x40 bytes */

/* The last three vertices of the textured strip being clipped (see LibClipColorStrip, s45.h). */
typedef struct LibClipTexStrip {
    LibClipTexAttr attr_slots[3]; /* 0x00 */
    LibClipTexAttr *attrs[3];     /* 0x6c: oldest, previous, newest */
    LibClipPos pos_slots[3];      /* 0x78 */
    LibClipPos *pos[3];           /* 0xa8: oldest, previous, newest */
    u32 behind_mask;              /* 0xb4: LIB_CLIP_BEHIND_* */
    u32 parity;                   /* 0xb8: strip winding of the newest triangle (0 or 1) */
} LibClipTexStrip; /* 0xbc bytes */

#endif
