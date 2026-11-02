#include "game.h"

/* |x| by clearing the sign bit (the SH-4 fabs). */
static f32 abs_bits(f32 x)
{
    union { u32 u; f32 f; } v;
    v.f = x;
    v.u &= 0x7fffffffu;
    return v.f;
}

/* Emits the strip vertex where the edge a-b crosses the near plane: position at depth g_nearZ, attributes
 * interpolated by Lib_VtxLerpTexAttrAlpha, base alpha g_vtxAlpha. */
void Lib_ClipStripTexEmitNear(const LibClipPos *a, const LibClipTexAttr *attrA, const LibClipPos *b, const LibClipTexAttr *attrB)
{
    u32 savedR13 = sh4_r(13);
    LibPvrVertexTexF *vtx = (LibPvrVertexTexF *)(uintptr_t)sh4_r(14);
    const LibPvrVertexTexF *prev;
    f32 nearZ;
    f32 invNearZ = g_invNearZ;
    f32 depthDelta = a->depth - b->depth;
    f32 t;
    f32 dx;
    f32 dy;
    f32 ay;

    nearZ = g_nearZ;
    if (abs_bits(depthDelta) > 1e-06f) {
        t = (a->depth - nearZ) / depthDelta;
    } else {
        t = 1.0f;
    }
    /* depth in the pcw slot (overwritten below), 1/depth in z */
    *(f32 *)&vtx->pcw = nearZ;
    vtx->z = invNearZ;
    dx = b->x * b->depth - a->x;
    ay = a->y;
    dy = b->y * b->depth - ay;
    vtx->x = sh4_fmac(t, dx, a->x) * invNearZ;
    vtx->y = sh4_fmac(t, dy, a->y) * invNearZ;

    sh4_set_r(13, (u32)(uintptr_t)vtx);
    Lib_VtxLerpTexAttrAlpha(vtx, attrA, attrB, t);

    vtx = (LibPvrVertexTexF *)(uintptr_t)sh4_r(14);
    vtx->pcw = PVR_PCW_VERTEX;
    vtx->base_a = g_vtxAlpha;
    if ((u32)(uintptr_t)vtx - 0xe0000000u < 0x04000000u) {
        /* written through the store queues: the words not written here go out as the queues hold them, from
         * the vertex before */
        prev = vtx - 1;
        vtx->unused_18[0] = prev->unused_18[0];
        vtx->unused_18[1] = prev->unused_18[1];
        vtx->offset_a = prev->offset_a;
    }
    sh4_set_r(13, savedR13);
    sh4_set_r(14, (u32)(uintptr_t)(vtx + 1));
}
