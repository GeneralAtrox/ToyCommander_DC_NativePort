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

/* True when addr lies in the store-queue window (0xe0000000..0xe3ffffff). */
static int sq_in_window(u32 addr)
{
    return addr - 0xe0000000u < 0x04000000u;
}

/* The store queue sends a 32-byte block once it is prefetched. Words first_word..7 of the block at dst were not
 * written by this function, so the queue sends what it held before: the block at src (0x40 or 0x20 bytes earlier).
 * Copy those words from src. */
static void sq_copy_words(u32 dst, u32 src, u32 first_word)
{
    u32 *d = (u32 *)(uintptr_t)dst;
    const u32 *s = (const u32 *)(uintptr_t)src;
    u32 i;

    for (i = first_word; i < 8u; i++) {
        d[i] = s[i];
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
    u32 saved_r13 = sh4_r(13);
    u32 vtx_addr = sh4_r(14);
    LibPvrVertexTexF *vtx = (LibPvrVertexTexF *)(uintptr_t)vtx_addr;
    f32 eps = f32_from_bits(0x358637bdu);
    f32 near_z = g_nearZ;
    f32 inv_near_z = g_invNearZ;
    f32 vtx_alpha;
    f32 dx;
    f32 abs_dx;
    f32 s;
    f32 to_x;
    f32 to_y;
    f32 to_z;
    f32 from_y;
    f32 from_z;
    f32 y_to;
    f32 z_to;
    f32 y_lerp;
    f32 z_lerp;

    dx = from->x - to->x;
    abs_dx = (dx < 0.0f) ? -dx : dx;
    if (abs_dx > eps) {
        s = (from->x - near_z) / dx;
    } else {
        s = 1.0f;
    }

    /* Words 0 and 3 are stored first; the reads below happen after them, as in the original. */
    *(f32 *)&vtx->pcw = near_z;
    vtx->z = inv_near_z;

    to_y = to->y;
    to_x = to->x;
    y_to = to_y * to_x;
    from_y = from->y;
    from_z = from->z;
    to_z = to->z;
    z_to = to_z * to_x;
    y_lerp = sh4_fmac(s, y_to - from_y, from_y);
    vtx->x = y_lerp * inv_near_z;
    z_lerp = sh4_fmac(s, z_to - from_z, from->z);
    vtx->y = z_lerp * inv_near_z;

    sh4_set_r(13, vtx_addr);
    Lib_VtxLerpTexAttr(vtx, attr_a, attr_b, s);

    vtx->pcw = PVR_PCW_VERTEX;
    /* The queue holds the vertex's first 32 bytes; words 4..7 were not stored here. */
    if (sq_in_window(vtx_addr) && sq_in_window(vtx_addr - 0x40u)) {
        sq_copy_words(vtx_addr, vtx_addr - 0x40u, 4u);
    }

    vtx_alpha = g_vtxAlpha;
    vtx->base_a = vtx_alpha;
    /* The second block of the vertex: only its first word was stored here. */
    if (sq_in_window(vtx_addr) && sq_in_window(vtx_addr - 0x20u) && sq_in_window(vtx_addr + 0x20u)) {
        sq_copy_words(vtx_addr + 0x20u, vtx_addr - 0x20u, 1u);
    }

    sh4_set_r(13, saved_r13);
    sh4_set_r(14, vtx_addr + 0x40u);
}
