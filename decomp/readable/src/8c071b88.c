#include "game.h"

/* Magnitude of a float; only clears the sign bit. */
static f32 abs_f32(f32 x)
{
    return (x < 0.0f) ? -x : x;
}

/* Emits a clipped TA vertex at r14: the point where the segment from `from` toward `to` crosses
 * x = g_nearZ, with its attributes lerped from param_r5 toward param_3. Advances r14 by two vertices. */
void fn_8c071b88(u32 param_1, u32 param_2, u32 param_3, u32 param_r5)
{
    Vec3 *from = (Vec3 *)(uintptr_t)param_1;
    Vec3 *to = (Vec3 *)(uintptr_t)param_2;
    LibPvrVertexTexF *vtx = (LibPvrVertexTexF *)(uintptr_t)sh4_r(14);
    f32 dx = from->x - to->x;
    f32 t = 1.0f;
    f32 y_base;
    f32 y_delta;
    f32 y_lerp;
    f32 z_base;
    f32 z_delta;
    f32 z_lerp;

    if (abs_f32(dx) > 1e-6f) {
        t = (from->x - g_nearZ) / dx;
    }

    /* The vertex is first written as floats; pcw is set after the lerp call. */
    *(f32 *)&vtx->pcw = g_nearZ;
    vtx->z = g_invNearZ;

    y_base = to->y * to->x;
    y_delta = y_base - from->y;
    y_lerp = t * y_delta + from->y;
    vtx->x = y_lerp * g_invNearZ;

    z_base = to->z * to->x;
    z_delta = z_base - from->z;
    z_lerp = t * z_delta + from->z;
    vtx->y = z_lerp * g_invNearZ;

    Lib_VtxLerpTexAttr(vtx,
                       (const LibClipTexAttr *)(uintptr_t)param_r5,
                       (const LibClipTexAttr *)(uintptr_t)param_3,
                       t);

    vtx->pcw = PVR_PCW_VERTEX;
    vtx->base_a = g_vtxAlpha;
    sh4_set_r(14, (u32)(uintptr_t)(vtx + 1));
}
