#include "game.h"

/* |x| by clearing the sign bit (fabs). */
static f32 abs_f32(f32 x)
{
    union { u32 u; f32 f; } bits;
    bits.f = x;
    bits.u &= 0x7fffffffu;
    return bits.f;
}

/* Emits the textured vertex where an edge crosses the near plane: the cut point's position at the TA write pointer
 * (r14), then its attributes lerped by Lib_VtxLerpTexAttr, then the vertex control word and base alpha. */
void Lib_VtxEmitNearTex(const LibClipPos *posA, const LibClipPos *posB, const LibClipTexAttr *attrB, const LibClipTexAttr *attrA)
{
    f32 nearZ;
    f32 invNearZ;
    f32 depthDelta;
    f32 t;
    f32 dx;
    f32 dy;
    f32 scale;
    LibClipPos *cut;
    LibPvrVertexTexF *vertex;
    u8 *next;

    cut = (LibClipPos *)(uintptr_t)sh4_r(14);
    invNearZ = g_invNearZ;
    depthDelta = posA->depth - attrB->offset_rgb[0];
    nearZ = g_nearZ;
    if (abs_f32(depthDelta) > 1e-06f)
        t = (posA->depth - nearZ) / depthDelta;
    else
        t = 1.0f;

    cut->depth = nearZ;
    cut->inv_w = invNearZ;
    scale = attrB->offset_rgb[0];
    dx = attrB->offset_rgb[1] * scale - posA->x;
    dy = attrB->offset_rgb[2] * scale - posA->y;
    cut->x = sh4_fmac(t, dx, posA->x) * invNearZ;
    cut->y = sh4_fmac(t, dy, posA->y) * invNearZ;

    sh4_set_r(13, sh4_r(13));
    Lib_VtxLerpTexAttr((LibPvrVertexTexF *)cut, (const LibClipTexAttr *)posB, attrA, t);

    vertex = (LibPvrVertexTexF *)(uintptr_t)sh4_r(14);
    vertex->pcw = PVR_PCW_VERTEX;
    /* Store queue: the pref sends the bytes nobody wrote (unused_18, offset_a) as the queue last held them, from
     * the previous vertex. */
    if ((u32)(uintptr_t)vertex - 0xe0000000u < 0x04000000u) {
        vertex->unused_18[0] = vertex[-1].unused_18[0];
        vertex->unused_18[1] = vertex[-1].unused_18[1];
    }
    vertex->base_a = g_vtxAlpha;
    if ((u32)(uintptr_t)vertex - 0xe0000000u < 0x04000000u)
        *(u32 *)&vertex->offset_a = *(const u32 *)&vertex[-1].offset_a;
    next = (u8 *)vertex + 2 * PVR_VERTEX_SIZE;
    sh4_set_r(14, (u32)(uintptr_t)next);
}
