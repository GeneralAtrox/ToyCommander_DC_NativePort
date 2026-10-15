#include "game.h"

/* Writes one vertex of the rectangle's strip: position, texture coordinates and the vertex control word. */
static void write_strip_vertex(f32 px, f32 py, f32 pz, f32 u, f32 v, u32 pcw)
{
    TaVertexPos vertex;
    Vec2 uv;

    vertex.zero = 0.0f;
    vertex.pos.x = px;
    vertex.pos.y = py;
    vertex.pos.z = pz;
    uv.x = u;
    uv.y = v;
    PvrVertex_WriteTex(&vertex, &uv, 0xffffffffu, PVR_OFFSET_ARGB_NONE, pcw);
}

/* Draws a textured rectangle as a four-vertex strip. The corners are rounded to whole pixels. */
void Draw_TexturedRect(SpriteTexture *tex, f32 x0, f32 y0, f32 x1, f32 y1, f32 u0, f32 v0, f32 u1, f32 v1, f32 z)
{
    PvrPolyHeader *header;
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;

    (void)u1;
    if (tex == NULL) {
        return;
    }

    header = (tex->has_alpha != 0) ? &g_pvrHeaders[10] : &g_pvrHeaders[2];
    header->texture = tex;
    PvrHeader_Submit(header);

    left = floorf(x0 + 0.5f);
    top = floorf(y0 + 0.5f);
    right = floorf(x1 + 0.5f);
    bottom = floorf(y1 + 0.5f);

    write_strip_vertex(left, top, z, u0, v0, PVR_PCW_VERTEX);
    write_strip_vertex(top, bottom, 0.0f, v1, left, PVR_PCW_VERTEX);
    write_strip_vertex(top, y0, 0.0f, left, right, PVR_PCW_VERTEX);
    write_strip_vertex(x0, x1, y0, right, top, PVR_PCW_VERTEX_END);
}
