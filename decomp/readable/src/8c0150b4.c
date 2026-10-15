#include "game.h"

/* Writes one corner of a quad: screen position (x, y) at depth, texture coordinates (u, v). */
static void write_corner(f32 x, f32 y, f32 depth, f32 u, f32 v, u32 argb, u32 pcw)
{
    TaVertexPos vertex;
    Vec2 uv;

    vertex.zero = 0.0f;
    vertex.pos.x = x;
    vertex.pos.y = y;
    vertex.pos.z = depth;
    uv.x = u;
    uv.y = v;
    /* 0xff000000 is the offset colour; pcw is the vertex parameter word (0xe0000000 = vertex, 0xf0000000 = end of strip) */
    PvrVertex_WriteTex(&vertex, &uv, argb, 0xff000000u, pcw);
}

/* Draws an axis-aligned textured quad as a four-vertex strip. Flip bits in the TSP word double the UV range. */
void Sprite_DrawRectTinted(PvrPolyHeader *header, SpriteTexture *tex, u32 argb, f32 x0, f32 y0, f32 x1, f32 y1, f32 depth)
{
    f32 scale_u;
    f32 scale_v;

    header->pcw |= PVR_PCW_TEXTURE;
    header->texture = tex;

    /* A texture without alpha (or no texture) ignores its alpha channel. */
    if (tex == NULL || tex->has_alpha == 0) {
        header->tsp |= PVR_TSP_IGNORE_TEX_ALPHA;
    } else {
        header->tsp &= ~PVR_TSP_IGNORE_TEX_ALPHA;
    }

    scale_u = (header->tsp & PVR_TSP_FLIP_U) ? 2.0f : 1.0f;
    scale_v = (header->tsp & PVR_TSP_FLIP_V) ? 2.0f : 1.0f;

    PvrHeader_Submit(header);

    write_corner(x0, y0, depth, 0.0f, 0.0f, argb, 0xe0000000u);
    write_corner(x1, y0, depth, scale_u, 0.0f, argb, 0xe0000000u);
    write_corner(x0, y1, depth, 0.0f, scale_v, argb, 0xe0000000u);
    write_corner(x1, y1, depth, scale_u, scale_v, argb, 0xf0000000u);
}
