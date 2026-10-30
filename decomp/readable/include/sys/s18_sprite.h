/* S18: 2D sprites and PowerVR polygon headers. */
#ifndef S18_SPRITE_H
#define S18_SPRITE_H

/* A PowerVR TA polygon/sprite global parameter: the four control words in front of a polygon's vertices. */
typedef struct PvrPolyHeader {
    u32 pcw; /* parameter control word */
    u32 isp; /* ISP/TSP instruction word */
    u32 tsp; /* TSP instruction word */
    struct SpriteTexture *texture; /* NULL = untextured; converted to a TCW when the polygon is sent */
} PvrPolyHeader;

#define PVR_PCW_GOURAUD 0x00000002u
#define PVR_PCW_UV16 0x00000004u
#define PVR_PCW_TEXTURE 0x00000008u
#define PVR_PCW_COLTYPE_MASK 0x00000030u
#define PVR_PCW_COLTYPE_FLOAT 0x00000010u

#define PVR_ISP_DEPTH_MASK 0xe0000000u
#define PVR_ISP_DEPTH_ALWAYS 0xe0000000u
#define PVR_ISP_ZWRITE_DISABLE 0x04000000u

#define PVR_TSP_USE_ALPHA 0x00100000u
#define PVR_TSP_IGNORE_TEX_ALPHA 0x00080000u
#define PVR_TSP_FLIP_U 0x00040000u
#define PVR_TSP_FLIP_V 0x00020000u
#define PVR_TSP_FILTER_MASK 0x00006000u /* 0 = point sampling */
#define PVR_TSP_FILTER_BILINEAR 0x00002000u /* in PVR_TSP_FILTER_MASK (glyph drawing switches to it and back) */

/* Texture coordinates of a sprite: the UV rectangle and the reciprocal texture size. */
typedef struct SpriteUv {
    f32 u0, v0, u1, v1;
    f32 inv_width, inv_height;
} SpriteUv;

/* A texture in PowerVR memory, created and filled by S05 (Texture_CreateSurface, Texture_Upload). */
typedef struct SpriteTexture {
    u32 tsp_size;     /* 0x00: TSP U/V size bits (bits 5..3 and 2..0) */
    u32 tcw;          /* 0x04: texture control word (S15's TEXTURE_IMAGE) */
    union {
        struct {
            u32 surface_kind;    /* 0x08 */
            u32 bpp_minus1;      /* 0x0c: bytes per pixel - 1 */
            u32 pixel_format;    /* 0x10 */
            u32 unknown_14[2];
            u32 surface_size;    /* 0x1c: memory size */
            u32 surface_flags;   /* 0x20: 0 = no surface */
            u32 surface_addr;    /* 0x24: texture address */
        };
        u8 surface[0x20]; /* 0x08: the KMSURFACEDESC kmCreateTextureSurface fills (S05's TEX_* macros):
                       * +0x0c bytes per pixel - 1, +0x10 pixel format, +0x1c memory size,
                       * +0x20 flags (0 = no surface), +0x24 texture address (S15's TEXTURE_IMAGE_24) */
    };
    f32 width;        /* 0x28 */
    f32 height;
    u32 mem_size;     /* 0x30: the surface size, added to g_textureMemUsed */
    u32 has_alpha;    /* 0x34: alpha bits (TEX_ALPHA_*); 0: the alpha channel is ignored when drawn */
    u32 load_flags;   /* 0x38: the flags it was created with */
} SpriteTexture; /* 0x3c bytes */

/* A sprite to draw: centre position and size in screen units. */
typedef struct SpriteInst {
    u32 unknown_00;
    f32 x;
    f32 y;
    f32 size;
} SpriteInst;

typedef struct SpriteSlotA {
    u32 active;
    u8 unknown_04[0x5c];
} SpriteSlotA; /* 0x60 bytes */

typedef struct SpriteSlotB {
    u32 active;
    u8 unknown_04[0x58];
} SpriteSlotB; /* 0x5c bytes */

/* The strip vertex writers Effects_Draw calls through g_clipVertexColorFn / g_clipVertexTexFn (the SDK's
 * Lib_ClipStripVertexColor and Lib_ClipStripVertexTex). */
typedef void (*ClipVertexColorFn)(const f32 *pos4, const f32 *rgb, f32 alpha);
typedef void (*ClipVertexTexFn)(const f32 *pos4, const f32 *uv, const f32 *base_rgb, const f32 *offset_rgb, f32 alpha);

/* A bitmap font: one texture holding up to 256 glyph cells, laid out row by row. */
typedef struct FontSheet {
    SpriteTexture *texture;
    PvrPolyHeader header;
    Vec2 glyph_uv[256];  /* top-left texture coordinate of each glyph */
    f32 cell_u, cell_v;  /* glyph size in texture coordinates */
    f32 glyph_w, glyph_h; /* glyph size in texels */
} FontSheet;

#endif
