#include "game.h"

/* Exact f32 constant from its bit pattern (no double involved). */
static f32 f32_from_bits(u32 bits)
{
    union {
        u32 u;
        f32 f;
    } v;
    v.u = bits;
    return v.f;
}

/* Clips the segment pa..pb at the near plane, then writes a TA vertex at the
 * write pointer and lerps the vertex attributes from param_r5 to param_3. */
void fn_8c0710a0(u32 param_1, u32 param_2, u32 param_3, u32 param_r5)
{
    const f32 *pa = (const f32 *)(uintptr_t)param_1;
    const f32 *pb = (const f32 *)(uintptr_t)param_2;
    u32 vtx_addr = sh4_r(14);
    LibPvrVertexTexF *out = (LibPvrVertexTexF *)(uintptr_t)vtx_addr;
    f32 eps = f32_from_bits(0x358637bdu);
    f32 near_z = g_nearZ;
    f32 inv_near_z = g_invNearZ;
    f32 denom;
    f32 denom_abs;
    f32 s;
    f32 proj_y;
    f32 proj_z;
    f32 y;
    f32 z;
    f32 out_x;
    f32 out_y;

    denom = pa[0] - pb[0];
    denom_abs = (denom < 0.0f) ? -denom : denom;

    if (denom_abs > eps) {
        s = (pa[0] - near_z) / denom;
    } else {
        s = 1.0f;
    }

    proj_y = pb[1] * pb[0];
    proj_z = pb[2] * pb[0];
    y = s * (proj_y - pa[1]) + pa[1];
    z = s * (proj_z - pa[2]) + pa[2];
    out_x = y * inv_near_z;
    out_y = z * inv_near_z;

    /* The first word briefly holds nearZ's bits; the strip word replaces it after the call. */
    *(f32 *)&out->pcw = near_z;
    out->x = out_x;
    out->y = out_y;
    out->z = inv_near_z;

    Lib_VtxLerpTexAttr(out,
                       (const LibClipTexAttr *)(uintptr_t)param_r5,
                       (const LibClipTexAttr *)(uintptr_t)param_3,
                       s);

    out->pcw = PVR_PCW_VERTEX;
    out->base_a = g_vtxAlpha;
    sh4_set_r(14, (u32)(uintptr_t)(out + 1));
}
