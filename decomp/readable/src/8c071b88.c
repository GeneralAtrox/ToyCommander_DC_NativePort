#include "game.h"

/* fabs for the magnitude test on dx. */
static f32 absf_(f32 x)
{
    return (x < 0.0f) ? -x : x;
}

/* True for an address in the store-queue window (0xe0000000..0xe3ffffff). */
static int sq_in_window(u32 addr)
{
    return addr - 0xe0000000u < 0x04000000u;
}

/* The pref on the 32-byte store-queue block at `block`. The words from `first` on were not stored by this
 * function, so they keep the block sent 0x40 bytes earlier (the same queue buffer), when that block is in the
 * window. Does nothing outside the window. */
static void sq_pref_fill(u32 block, u32 first)
{
    u32 *dst;
    u32 *src;
    u32 k;

    if (!sq_in_window(block) || !sq_in_window(block - 0x40u)) {
        return;
    }
    dst = (u32 *)(uintptr_t)block;
    src = (u32 *)(uintptr_t)(block - 0x40u);
    for (k = first; k < 8u; k++) {
        dst[k] = src[k];
    }
}

/* Writes one textured TA vertex at the write pointer, with its colour and texture attributes lerped between
 * the two clip attributes at parameter t (the clip-plane intersection with g_nearZ). */
void fn_8c071b88(u32 param_1, u32 param_2, u32 param_3, u32 param_r5)
{
    const Vec3 *a = (const Vec3 *)(uintptr_t)param_1;
    const Vec3 *b = (const Vec3 *)(uintptr_t)param_2;
    u32 saved_r13 = sh4_r(13);
    u32 vtx_addr = sh4_r(14);
    LibPvrVertexTexF *out = (LibPvrVertexTexF *)(uintptr_t)vtx_addr;
    f32 dx = a->x - b->x;
    f32 t;
    f32 yDiff;
    f32 zDiff;
    f32 yLerp;
    f32 zLerp;

    if (absf_(dx) > 1e-6f) {
        t = (a->x - g_nearZ) / dx;
    } else {
        t = 1.0f;
    }

    *(f32 *)&out->pcw = g_nearZ;
    out->z = g_invNearZ;

    yDiff = b->y * b->x - a->y;
    yLerp = sh4_fmac(t, yDiff, a->y);
    out->x = yLerp * g_invNearZ;

    zDiff = b->z * b->x - a->z;
    zLerp = sh4_fmac(t, zDiff, a->z);
    out->y = zLerp * g_invNearZ;

    sh4_set_r(13, vtx_addr);
    Lib_VtxLerpTexAttr(out,
                       (const LibClipTexAttr *)(uintptr_t)param_r5,
                       (const LibClipTexAttr *)(uintptr_t)param_3,
                       t);
    out = (LibPvrVertexTexF *)(uintptr_t)sh4_r(14);

    out->pcw = PVR_PCW_VERTEX;
    sq_pref_fill((u32)(uintptr_t)out & 0xffffffe0u, 4u);

    out->base_a = g_vtxAlpha;
    sq_pref_fill(((u32)(uintptr_t)out + 0x20u) & 0xffffffe0u, 1u);

    sh4_set_r(13, saved_r13);
    sh4_set_r(14, (u32)(uintptr_t)out + 0x40u);
}
