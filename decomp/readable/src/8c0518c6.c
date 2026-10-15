#include "game.h"

/* Writes one corner of a sprite quad. The colours are white base and black offset, as the raw call passes them. */
static void Sprite_WriteVertex(f32 x, f32 y, f32 depth, f32 u, f32 v, u32 pcw)
{
    TaVertexPos vertex;
    Vec2 uv;

    vertex.zero = 0.0f;
    vertex.pos.x = x;
    vertex.pos.y = y;
    vertex.pos.z = depth;
    uv.x = u;
    uv.y = v;
    PvrVertex_WriteTex(&vertex, &uv, 0xffffffffu, 0xff000000u, pcw);
}

/* Snaps a screen coordinate to the nearest whole pixel. */
static f32 Sprite_SnapCoord(f32 c)
{
    return floorf(c + 0.5f);
}

/* Draws a textured sprite rectangle at the depth of its header, as a four-vertex strip. */
void Draw_TexturedRectNoDepth(SpriteTexture *tex, f32 x0, f32 y0, f32 x1, f32 y1, f32 u0, f32 v0, f32 u1, f32 v1)
{
    PvrPolyHeader *header;
    f32 *depth_base;
    f32 depth;
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;

    if (tex == NULL) {
        return;
    }

    if (tex->has_alpha != 0u) {
        header = &g_pvrHeaders[PVR_HEADER_TEXTURED | PVR_HEADER_NO_DEPTH | PVR_HEADER_ALPHA];
        depth_base = &g_spriteDepthAlpha;
    } else {
        header = &g_pvrHeaders[PVR_HEADER_TEXTURED | PVR_HEADER_NO_DEPTH];
        depth_base = &g_spriteDepthNoAlpha;
    }
    header->texture = tex;
    PvrHeader_Submit(header);
    depth = *depth_base;

    left = Sprite_SnapCoord(x0);
    top = Sprite_SnapCoord(y0);
    right = Sprite_SnapCoord(x1);
    bottom = Sprite_SnapCoord(y1);

    Sprite_WriteVertex(left, top, depth, u0, v0, 0xe0000000u);
    Sprite_WriteVertex(right, top, depth, u1, v0, 0xe0000000u);
    Sprite_WriteVertex(left, bottom, depth, u0, v1, 0xe0000000u);
    /* 0xf0000000: the last vertex of the strip */
    Sprite_WriteVertex(right, bottom, depth, u1, v1, 0xf0000000u);
}
