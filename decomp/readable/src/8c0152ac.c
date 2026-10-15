#include "game.h"

/* Writes one vertex of the quad: position, texture coordinates and the vertex control word. */
static void draw_vertex(f32 px, f32 py, f32 pz, f32 u, f32 v, u32 argb, u32 pcw)
{
    TaVertexPos pos;
    Vec2 uv;

    pos.zero = 0.0f;
    pos.pos.x = px;
    pos.pos.y = py;
    pos.pos.z = pz;
    uv.x = u;
    uv.y = v;
    PvrVertex_WriteTex(&pos, &uv, argb, 0xff000000u, pcw);
}

/* Draws a quad the size of tex at (x, y). The header takes the texture; its flip bits make the far
 * texture coordinates 2 instead of 1. Vertex control word 0xf0000000 ends the strip. */
s32 Sprite_DrawTintedAt(PvrPolyHeader *header, SpriteTexture *tex, u32 argb, f32 x, f32 y, f32 depth)
{
    f32 right;
    f32 bottom;
    f32 scale_u;
    f32 scale_v;

    if (tex == NULL) {
        return 0;
    }

    right = x + tex->width;
    bottom = y + tex->height;

    header->pcw |= PVR_PCW_TEXTURE;
    header->texture = tex;
    if (tex->has_alpha == 0) {
        header->tsp |= PVR_TSP_IGNORE_TEX_ALPHA;
    } else {
        header->tsp &= ~PVR_TSP_IGNORE_TEX_ALPHA;
    }

    scale_u = (header->tsp & PVR_TSP_FLIP_U) ? 2.0f : 1.0f;
    scale_v = (header->tsp & PVR_TSP_FLIP_V) ? 2.0f : 1.0f;

    PvrHeader_Submit(header);

    draw_vertex(x, y, depth, 0.0f, 0.0f, argb, 0xe0000000u);
    draw_vertex(right, y, depth, scale_u, 0.0f, argb, 0xe0000000u);
    draw_vertex(x, bottom, depth, 0.0f, scale_v, argb, 0xe0000000u);
    draw_vertex(right, bottom, depth, scale_u, scale_v, argb, 0xf0000000u);

    return 1;
}
