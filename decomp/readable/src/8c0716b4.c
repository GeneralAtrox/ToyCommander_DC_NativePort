#include "game.h"

/* Emits the vertex where the edge from a to the point colorA crosses the near plane: the screen vertex at r14
 * gets g_nearZ / g_invNearZ and the clipped y and z, Lib_VtxLerpPos interpolates b..colorB with the same t,
 * then the header word and g_vtxAlpha are stored and the vertex is sent; r14 moves past it. */
void Lib_ClipStripEmitNearRay(void *a, void *b, void *colorA, void *colorB)
{
    const Vec3 *from = (const Vec3 *)a;
    const Vec3 *to = (const Vec3 *)colorA;
    u32 savedR13 = sh4_r(13);
    f32 *vertex = (f32 *)(uintptr_t)sh4_r(14);
    f32 nearZ = g_nearZ;
    f32 invNearZ = g_invNearZ;
    f32 dx = from->x - to->x;
    f32 t;
    f32 dy;
    f32 dz;
    u32 *out;

    if ((dx < 0.0f ? -dx : dx) > 1e-06f)
        t = (from->x - nearZ) / dx;
    else
        t = 1.0f;

    vertex[0] = nearZ;
    vertex[3] = invNearZ;
    dy = to->y * to->x - from->y;
    dz = to->z * to->x - from->z;
    vertex[1] = sh4_fmac(t, dy, from->y) * invNearZ;
    vertex[2] = sh4_fmac(t, dz, from->z) * invNearZ;

    sh4_set_r(13, (u32)(uintptr_t)vertex);
    Lib_VtxLerpPos((s32)(uintptr_t)vertex, (u32)(uintptr_t)b, (u32)(uintptr_t)colorB, t);

    out = (u32 *)(uintptr_t)sh4_r(14);
    out[0] = 0xe0000000u;
    *(f32 *)(out + 4) = g_vtxAlpha;
    sh4_set_r(13, savedR13);
    sh4_set_r(14, (u32)(uintptr_t)(out + 8));
}
