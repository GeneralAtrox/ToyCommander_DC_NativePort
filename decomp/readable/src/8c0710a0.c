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

/* The store queue (0xe0000000..0xe3ffffff) sends a 32-byte block once its words are written. Words
 * first_word..7 of the block at addr were not written by this function, so the queue still holds the
 * block sent 0x40 bytes earlier: copy them from there. Other addresses bypass the queue. */
static void sq_restore_unwritten(u32 addr, u32 first_word)
{
    u32 *dst;
    u32 *old;
    u32 i;

    if ((addr & 0xfc000000u) != 0xe0000000u) {
        return;
    }
    dst = (u32 *)(uintptr_t)addr;
    old = (u32 *)(uintptr_t)(addr - 0x40u);
    for (i = first_word; i < 8u; i++) {
        dst[i] = old[i];
    }
}

/* Clips the edge from the point at param_1 to the point at param_2 against the near plane, writes the
 * clipped vertex at the TA write pointer r14 with the attributes lerped between the two attribute sets,
 * and advances r14 to the next vertex. */
void fn_8c0710a0(u32 param_1, u32 param_2, u32 param_3, u32 param_r5)
{
    const Vec3 *from = (const Vec3 *)(uintptr_t)param_1;
    const Vec3 *to = (const Vec3 *)(uintptr_t)param_2;
    const LibClipTexAttr *attr_a = (const LibClipTexAttr *)(uintptr_t)param_r5;
    const LibClipTexAttr *attr_b = (const LibClipTexAttr *)(uintptr_t)param_3;
    u32 vtx_addr = sh4_r(14);
    LibPvrVertexTexF *vtx = (LibPvrVertexTexF *)(uintptr_t)vtx_addr;
    f32 eps = f32_from_bits(0x358637bdu);
    f32 near_z = g_nearZ;
    f32 inv_near_z = g_invNearZ;
    f32 vtx_alpha;
    f32 dx;
    f32 abs_dx;
    f32 s;
    f32 y_to;
    f32 y_lerp;
    f32 z_to;
    f32 z_lerp;

    dx = from->x - to->x;
    abs_dx = (dx < 0.0f) ? -dx : dx;
    if (abs_dx > eps) {
        s = (from->x - near_z) / dx;
    } else {
        s = 1.0f;
    }

    y_to = to->y * to->x;
    y_lerp = s * (y_to - from->y) + from->y;
    z_to = to->z * to->x;
    z_lerp = s * (z_to - from->z) + from->z;

    /* word 0 is written with nearZ here; the PCW below replaces it */
    *(f32 *)&vtx->pcw = near_z;
    vtx->x = y_lerp * inv_near_z;
    vtx->y = z_lerp * inv_near_z;
    vtx->z = inv_near_z;

    Lib_VtxLerpTexAttr(vtx, attr_a, attr_b, s);

    vtx->pcw = PVR_PCW_VERTEX;
    sq_restore_unwritten(vtx_addr, 4u);

    vtx_alpha = g_vtxAlpha;
    vtx->base_a = vtx_alpha;
    sq_restore_unwritten(vtx_addr + 0x20u, 1u);

    sh4_set_r(14, vtx_addr + 0x40u);
}
