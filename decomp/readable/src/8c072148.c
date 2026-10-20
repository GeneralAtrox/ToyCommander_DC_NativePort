#include "game.h"

/* Store-queue slot model: when blk is in the 0xe0000000 window, the words from from_off to the end of the
 * 32-byte slot take the values of the block sent 0x40 bytes earlier (the queue's old contents). The earlier
 * block keeps the window bits and wraps only inside the window's low 24 bits. */
static void sq_tail_from_prev(u32 blk, u32 from_off)
{
    u32 *slot;
    const u32 *prev;
    u32 off;

    if ((blk & 0xfc000000u) != 0xe0000000u) {
        return;
    }
    slot = (u32 *)(uintptr_t)blk;
    for (off = from_off; off < PVR_VERTEX_SIZE; off += 4u) {
        prev = (const u32 *)(uintptr_t)((blk & 0xff000000u) | ((blk - 0x40u + off) & 0x00ffffffu));
        slot[off / 4u] = *prev;
    }
}

/* Writes one near-plane TA vertex at r14 from the segment a..b, then lerps the attributes of
 * param_r5 and param_3 into it. */
void fn_8c072148(u32 param_1, u32 param_2, u32 param_3, u32 param_r5)
{
    const Vec3 *a = (const Vec3 *)(uintptr_t)param_1;
    const Vec3 *b = (const Vec3 *)(uintptr_t)param_2;
    u32 r14v;
    LibPvrVertexTexF *vtx;
    f32 dx;
    f32 abs_dx;
    f32 t;
    f32 a_y;
    f32 a_z;
    f32 b_y;
    f32 b_x;
    f32 b_z;
    f32 b_yx;
    f32 b_zx;
    f32 y_lerp;
    f32 z_lerp;

    r14v = sh4_r(14);
    vtx = (LibPvrVertexTexF *)(uintptr_t)r14v;

    dx = a->x - b->x;
    abs_dx = (dx < 0.0f) ? -dx : dx;
    if (abs_dx > 1e-6f) {
        t = (a->x - g_nearZ) / dx;
    } else {
        t = 1.0f;
    }

    /* The original parks nearZ's bits in the pcw word before the call; the final PCW is set after it. */
    *(f32 *)&vtx->pcw = g_nearZ;
    vtx->z = g_invNearZ;

    /* The segment is read again after the first stores, in the original's order (the vertex may overlap it). */
    b_y = b->y;
    b_x = b->x;
    a_y = a->y;
    a_z = a->z;
    b_z = b->z;
    b_yx = b_y * b_x;
    y_lerp = a_y + t * (b_yx - a_y);
    vtx->x = y_lerp * g_invNearZ;

    b_zx = b_z * b_x;
    z_lerp = a->z + t * (b_zx - a_z);
    vtx->y = z_lerp * g_invNearZ;

    Lib_VtxLerpTexAttr(vtx,
                       (const LibClipTexAttr *)(uintptr_t)param_r5,
                       (const LibClipTexAttr *)(uintptr_t)param_3,
                       t);

    vtx->pcw = PVR_PCW_VERTEX;
    sq_tail_from_prev(r14v, 0x10u);
    vtx->base_a = g_vtxAlpha;
    sq_tail_from_prev(r14v + PVR_VERTEX_SIZE, 0x4u);

    sh4_set_r(14, r14v + 0x40u);
}
