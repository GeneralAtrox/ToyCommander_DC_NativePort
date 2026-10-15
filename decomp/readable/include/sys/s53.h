/* S53: sprite list files. A file is a run of chunks (LibChunkHeader); Lib_SpriteListLoad copies the 'SPRS'
 * chunk's records into a LibSpriteList (sdk_lib.h) and loads each record's texture by its index into the 'TEXS'
 * chunk's name list (Lib_StrListGet, Texture_Load), then moves the UVs by one texel (SpriteUv_FromTexture). */
#ifndef S53_H
#define S53_H

struct SpriteTexture;

/* A chunk of a sprite list file; size bytes of data follow. */
typedef struct LibChunkHeader {
    u32 id;                  /* LIB_SPRITE_CHUNK_* */
    u32 size;                /* bytes after this header */
} LibChunkHeader;

#define LIB_SPRITE_CHUNK_SPRS 0x53525053u /* 'SPRS': s32 count, then count LibSpriteRecord */
#define LIB_SPRITE_CHUNK_TEXS 0x53584554u /* 'TEXS': s32 count, then count NUL-terminated texture names */

/* One sprite (LibSpriteList.records): the first 7 words of a FontGlyph (s30.h). */
typedef struct LibSpriteRecord {
    union {
        s32 index;           /* in the file: the texture's name in the TEXS list; LIB_SPRITE_NO_TEXTURE = none */
        struct SpriteTexture *texture; /* after loading (NULL when the file has no TEXS chunk) */
    } tex;                   /* 0x00 */
    UvRect uv;               /* 0x04: u0, u1 += SpriteUv.inv_width; v0, v1 += inv_height after loading */
    f32 offset_x;            /* 0x14 */
    f32 offset_y;            /* 0x18 */
} LibSpriteRecord; /* 0x1c bytes */

#define LIB_SPRITE_NO_TEXTURE (-1)

#endif
