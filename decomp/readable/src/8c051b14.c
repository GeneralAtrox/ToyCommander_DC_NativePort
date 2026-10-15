#include "game.h"

/* Writes one vertex of the rectangle: position (x, y, depth) and texture coordinates (u, v). */
static void write_rect_vertex(f32 x, f32 y, f32 z, f32 u, f32 v, u32 pcw)
{
    TaVertexPos vertex;
    Vec2 uv;

    vertex.zero = 0.0f;
    vertex.pos.x = x;
    vertex.pos.y = y;
    vertex.pos.z = z;
    uv.x = u;
    uv.y = v;
    PvrVertex_WriteTex(&vertex, &uv, 0xffffffffu, 0xff000000u, pcw);
}

/* Draws a textured screen rectangle as four vertices (top-left, top-right, bottom-left, bottom-right) with the
 * no-depth header of the texture's alpha kind. The corners are rounded to whole pixels. */
void Draw_TexturedRectUvNoDepth(SpriteTexture *tex, f32 x0, f32 y0, f32 x1, f32 y1, f32 u_tl, f32 v_tl, f32 u_tr, f32 v_tr, f32 u_br, f32 v_br, f32 u_bl, f32 v_bl)
{
    PvrPolyHeader *header;
    f32 depth;
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;

    if (tex == NULL) {
        return;
    }

    if (tex->has_alpha != 0) {
        header = &g_pvrHeaders[14];
        header->texture = tex;
        PvrHeader_Submit(header);
        depth = g_spriteDepthAlpha;
    } else {
        header = &g_pvrHeaders[6];
        header->texture = tex;
        PvrHeader_Submit(header);
        depth = g_spriteDepthNoAlpha;
    }

    left = floorf(x0 + 0.5f);
    top = floorf(y0 + 0.5f);
    right = floorf(x1 + 0.5f);
    bottom = floorf(y1 + 0.5f);

    write_rect_vertex(left, top, depth, u_tl, v_tl, 0xe0000000u);
    write_rect_vertex(right, top, depth, u_tr, v_tr, 0xe0000000u);
    write_rect_vertex(left, bottom, depth, u_bl, v_bl, 0xe0000000u);
    write_rect_vertex(right, bottom, depth, u_br, v_br, 0xf0000000u);
}
