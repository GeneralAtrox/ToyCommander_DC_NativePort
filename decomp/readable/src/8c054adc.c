#include "game.h"

/* Sets one vertex position. The vertex writer does not read the zero word. */
static void Vertex_Set(TaVertexPos *v, f32 x, f32 y, f32 z)
{
    v->zero = 0.0f;
    v->pos.x = x;
    v->pos.y = y;
    v->pos.z = z;
}

/* Draws the line (x0, y0)-(x1, y1) as a quad: each end gets a vertex on either side of the line,
 * g_lineWidth away along the normal. The four vertices go to the vertex writer in order. */
void Draw_Line2D(u32 color, f32 x0, f32 y0, f32 x1, f32 y1)
{
    f32 normal_x = y0 - y1;
    f32 normal_y = x1 - x0;
    f32 offset_x;
    f32 offset_y;
    f32 scale;
    f32 length_sq;
    f32 depth = g_spriteDepthNoAlpha;
    TaVertexPos verts[4];
    u32 index;

    if (normal_y == 0.0f) {
        if (normal_x == 0.0f) {
            return;
        }
        offset_x = g_lineWidth;
        offset_y = 0.0f;
    } else if (normal_x == 0.0f) {
        offset_x = 0.0f;
        offset_y = g_lineWidth;
    } else {
        length_sq = sh4_fmac(normal_x, normal_x, normal_y * normal_y);
        scale = g_lineWidth * sh4_fsrra(length_sq);
        offset_x = normal_x * scale;
        offset_y = normal_y * scale;
    }

    Vertex_Set(&verts[0], x0 - offset_x, y0 - offset_y, depth);
    Vertex_Set(&verts[1], x1 - offset_x, y1 - offset_y, depth);
    Vertex_Set(&verts[2], x0 + offset_x, y0 + offset_y, depth);
    Vertex_Set(&verts[3], x1 + offset_x, y1 + offset_y, depth);

    /* The writer advances the TA pointer r14 itself on each call. */
    for (index = 0; index < 4; index++) {
        PvrVertex_WriteColor(&verts[index], color, PVR_PCW_VERTEX);
    }

    /* The last vertex written ends the strip; read the TA pointer after the calls. */
    *(u32 *)(uintptr_t)(sh4_r(14) - PVR_VERTEX_SIZE) = PVR_PCW_VERTEX_END;
}
