#include "game.h"

/* fabs: only clears the sign bit, so compare-based magnitude is exact for the fcmp use below. */
static f32 absf_(f32 x)
{
    return (x < 0.0f) ? -x : x;
}

/* The pref on a store-queue slot: the words from `first` on were never stored to, so they keep
 * the block sent 0x40 bytes earlier (the same queue buffer). Does nothing outside the queue window. */
static void sq_fill(u32 addr, u32 first)
{
    u32 *dst;
    u32 *src;
    u32 k;

    if ((addr & 0xfc000000u) != 0xe0000000u) {
        return;
    }
    dst = (u32 *)(uintptr_t)addr;
    src = dst - 16;
    for (k = first; k < 8u; k++) {
        dst[k] = src[k];
    }
}

/* Writes one textured TA vertex at the write pointer, with its colour and texture attributes
 * lerped between the two clip attributes at parameter t (the clip-plane intersection with g_nearZ). */
void fn_8c071b88(u32 param_1, u32 param_2, u32 param_3, u32 param_r5)
{
    u32 e14 = sh4_r(14);
    const Vec3 *a = (const Vec3 *)(uintptr_t)param_1;
    const Vec3 *b = (const Vec3 *)(uintptr_t)param_2;
    LibPvrVertexTexF *out = (LibPvrVertexTexF *)(uintptr_t)e14;
    f32 dx = a->x - b->x;
    f32 t;
    f32 yStep;
    f32 zStep;
    f32 yLerp;
    f32 zLerp;

    if (absf_(dx) > 1e-6f) {
        t = (a->x - g_nearZ) / dx;
    } else {
        t = 1.0f;
    }

    *(f32 *)&out->pcw = g_nearZ;
    out->z = g_invNearZ;
    yStep = t * (b->y * b->x - a->y);
    yLerp = yStep + a->y;
    out->x = yLerp * g_invNearZ;
    zStep = t * (b->z * b->x - a->z);
    zLerp = zStep + a->z;
    out->y = zLerp * g_invNearZ;

    Lib_VtxLerpTexAttr(out,
                       (const LibClipTexAttr *)(uintptr_t)param_r5,
                       (const LibClipTexAttr *)(uintptr_t)param_3,
                       t);

    out->pcw = PVR_PCW_VERTEX;
    sq_fill(e14, 4u);
    out->base_a = g_vtxAlpha;
    sq_fill(e14 + PVR_VERTEX_SIZE, 1u);
    sh4_set_r(14, e14 + 0x40u);
}
