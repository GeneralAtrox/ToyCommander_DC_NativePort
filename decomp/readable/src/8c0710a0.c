#include "game.h"

/* fabs: clears the sign bit only. */
static f32 abs_f32(f32 value)
{
    union { u32 u; f32 f; } bits;
    bits.f = value;
    bits.u &= 0x7fffffffu;
    return bits.f;
}

/* Whether a vertex pointer lies in the store-queue window (0xe0000000..0xe3ffffff). */
static int in_store_queue(const LibPvrVertexTexF *vertex)
{
    return (u32)(uintptr_t)vertex - 0xe0000000u < 0x04000000u;
}

/* Emits the vertex where a textured strip edge crosses the near plane: the clipped position is interpolated
 * between fromPos and the depth-scaled attrB point, the attributes between toPos and attrA, then the vertex
 * is closed off in the TA store queue at r14. */
void Lib_ClipStripTexNearHit(u32 fromPos, u32 toPos, u32 attrB, u32 attrA)
{
    const f32 *from = (const f32 *)(uintptr_t)fromPos;
    const f32 *other = (const f32 *)(uintptr_t)attrB;
    u32 savedR13 = sh4_r(13);
    LibPvrVertexTexF *out = (LibPvrVertexTexF *)(uintptr_t)sh4_r(14);
    LibPvrVertexTexF *prev;
    f32 invNearZ = g_invNearZ;
    f32 nearZ;
    f32 dz = from[0] - other[0];
    f32 t;
    f32 dx;
    f32 dy;
    f32 x;

    nearZ = g_nearZ;
    if (abs_f32(dz) > 1e-06f) {
        t = (from[0] - nearZ) / dz;
    } else {
        t = 1.0f;
    }
    *(f32 *)&out->pcw = nearZ;
    out->z = invNearZ;

    dx = other[1] * other[0];
    x = from[1];
    dx = dx - x;
    dy = other[2] * other[0] - from[2];
    x = sh4_fmac(t, dx, x);
    out->x = x * invNearZ;
    out->y = sh4_fmac(t, dy, from[2]) * invNearZ;

    sh4_set_r(13, (u32)(uintptr_t)out);
    Lib_VtxLerpTexAttr(out, (const LibClipTexAttr *)(uintptr_t)toPos, (const LibClipTexAttr *)(uintptr_t)attrA, t);

    /* Close the vertex; the store queue sends its unwritten words as left by the vertex two slots back. */
    out = (LibPvrVertexTexF *)(uintptr_t)sh4_r(14);
    prev = out - 1;
    out->pcw = PVR_PCW_VERTEX;
    if (in_store_queue(out)) {
        out->unused_18[0] = prev->unused_18[0];
        out->unused_18[1] = prev->unused_18[1];
    }
    out->base_a = g_vtxAlpha;
    if (in_store_queue(out)) {
        out->offset_a = prev->offset_a;
    }

    sh4_set_r(13, savedR13);
    sh4_set_r(14, (u32)(uintptr_t)(out + 1));
}
