#include "game.h"

/* Emits one vertex where the strip edge a->b crosses the near plane, with the colour lerped to the same
 * point, then a second vertex that carries the sprite parameter. */
void Lib_ClipStripColorEmitNear(const LibClipPos *a, const LibClipColor *colorA, const LibClipPos *b, const LibClipColor *colorB)
{
    u32 saved_r13;
    u32 saved_colorB;
    f32 saved_s;
    LibPvrVertexColorF *vertex;
    LibPvrVertexColorF *end_vertex;
    f32 depth_delta;
    f32 abs_delta;
    f32 near_z;
    f32 inv_near_z;
    f32 cut_t;
    f32 b_view_x;
    f32 x_delta;
    f32 b_view_y;
    f32 y_delta;
    f32 cut_x;
    f32 cut_y;

    *(u32 *)&saved_r13 = sh4_r(13);
    *(u32 *)&saved_colorB = (u32)(uintptr_t)colorB;

    depth_delta = a->depth - b->depth;
    near_z = g_nearZ;
    inv_near_z = g_invNearZ;

    /* Fraction along a->b where depth reaches the near plane; 1 when the edge is parallel to it. */
    abs_delta = depth_delta;
    if (depth_delta < 0.0f) {
        abs_delta = -depth_delta;
    }
    if (abs_delta > 1e-06f) {
        cut_t = (a->depth - near_z) / depth_delta;
    } else {
        cut_t = 1.0f;
    }

    vertex = (LibPvrVertexColorF *)(uintptr_t)sh4_r(14);
    *(f32 *)&vertex->pcw = near_z;
    vertex->z = inv_near_z;

    b_view_x = b->x * b->depth;
    x_delta = b_view_x - a->x;
    cut_x = a->x + cut_t * x_delta;
    vertex->x = cut_x * inv_near_z;

    b_view_y = b->y * b->depth;
    y_delta = b_view_y - a->y;
    cut_y = a->y + cut_t * y_delta;
    vertex->y = cut_y * inv_near_z;

    *(f32 *)&saved_s = cut_t;

    Lib_VtxLerpColorF(vertex, colorA, colorB, cut_t);

    end_vertex = (LibPvrVertexColorF *)(uintptr_t)sh4_r(14);
    end_vertex->pcw = PVR_PCW_VERTEX;
    end_vertex->a = g_spriteParamB;
    sh4_set_r(14, (u32)(uintptr_t)(end_vertex + 1));
}
