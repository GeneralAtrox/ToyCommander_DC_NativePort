#include "game.h"

/* Fills one strip vertex: the position (x, y, z) and the texture coordinates (u, v). */
static void set_strip_vertex(TaVertexPos *vertex, Vec2 *uv, f32 x, f32 y, f32 z, f32 u, f32 v)
{
    vertex->zero = 0.0f;
    vertex->pos.x = x;
    vertex->pos.y = y;
    vertex->pos.z = z;
    uv->x = u;
    uv->y = v;
}

/* Draws a textured screen rectangle as a four-vertex strip. The corners are rounded to whole pixels. */
void Draw_TexturedRect(SpriteTexture *tex, f32 x0, f32 y0, f32 x1, f32 y1, f32 u0, f32 v0, f32 u1, f32 v1, f32 z)
{
    PvrPolyHeader *header;
    TaVertexPos vertex;
    Vec2 uv;
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;

    if (tex == NULL) {
        return;
    }

    /* textured headers with alpha are g_pvrHeaders[10], the others g_pvrHeaders[2] */
    if (tex->has_alpha != 0) {
        header = &g_pvrHeaders[10];
    } else {
        header = &g_pvrHeaders[2];
    }
    header->texture = tex;
    PvrHeader_Submit(header);

    left = floorf(x0 + 0.5f);
    top = floorf(y0 + 0.5f);
    right = floorf(x1 + 0.5f);
    bottom = floorf(y1 + 0.5f);

    set_strip_vertex(&vertex, &uv, left, top, z, u0, v0);
    PvrVertex_WriteTex(&vertex, &uv, 0xffffffffu, PVR_OFFSET_ARGB_NONE, PVR_PCW_VERTEX);

    set_strip_vertex(&vertex, &uv, right, top, z, u1, v0);
    PvrVertex_WriteTex(&vertex, &uv, 0xffffffffu, PVR_OFFSET_ARGB_NONE, PVR_PCW_VERTEX);

    set_strip_vertex(&vertex, &uv, left, bottom, z, u0, v1);
    PvrVertex_WriteTex(&vertex, &uv, 0xffffffffu, PVR_OFFSET_ARGB_NONE, PVR_PCW_VERTEX);

    set_strip_vertex(&vertex, &uv, right, bottom, z, u1, v1);
    PvrVertex_WriteTex(&vertex, &uv, 0xffffffffu, PVR_OFFSET_ARGB_NONE, PVR_PCW_VERTEX_END);
}
