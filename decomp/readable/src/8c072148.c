#include "game.h"

/* Store-queue slot model: a word of a TA slot that nothing stores takes the value of the same word in the slot
 * sent 0x40 bytes earlier (the queue's old contents). Only a slot in the 0xe0000000 window has such a slot. */
static void sq_word_from_prev(u32 blk, u32 off)
{
    u32 *slot;
    const u32 *prev;

    if ((blk & 0xfc000000u) != 0xe0000000u || ((blk - 0x40u) & 0xfc000000u) != 0xe0000000u) {
        return;
    }
    slot = (u32 *)(uintptr_t)(blk + off);
    prev = (const u32 *)(uintptr_t)(((blk - 0x40u) & 0xff000000u) | ((blk - 0x40u + off) & 0x00ffffffu));
    *slot = *prev;
}

/* Writes one near-plane TA vertex at r14 from the segment a..b, then lerps the attributes of
 * param_r5 and param_3 into it. */
void Lib_VtxEmitNearTex(const LibClipPos *posA, const LibClipPos *posB, const LibClipTexAttr *attrB, const LibClipTexAttr *attrA)
{
    u32 param_1 = (u32)(uintptr_t)posA;
    u32 param_r5 = (u32)(uintptr_t)posB;
    u32 param_2 = (u32)(uintptr_t)attrB;
    u32 param_3 = (u32)(uintptr_t)attrA;
    const Vec3 *a = (const Vec3 *)(uintptr_t)param_1;
    const Vec3 *b = (const Vec3 *)(uintptr_t)param_2;
    u32 saved_r13;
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

    saved_r13 = sh4_r(13);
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
    y_lerp = sh4_fmac(t, b_yx - a_y, a_y);
    vtx->x = y_lerp * g_invNearZ;

    /* a.z is read again after the x store (the segment may overlap the vertex's x word). */
    b_zx = b_z * b_x;
    z_lerp = sh4_fmac(t, b_zx - a_z, a->z);
    vtx->y = z_lerp * g_invNearZ;

    /* The callee reads r13 as the vertex pointer (the original's r13 = r14 copy). */
    sh4_set_r(13, r14v);
    Lib_VtxLerpTexAttr(vtx,
                       (const LibClipTexAttr *)(uintptr_t)param_r5,
                       (const LibClipTexAttr *)(uintptr_t)param_3,
                       t);

    r14v = sh4_r(14);
    vtx = (LibPvrVertexTexF *)(uintptr_t)r14v;
    vtx->pcw = PVR_PCW_VERTEX;
    /* The first slot's unused words, then the second slot's offset_a word, are never stored: old queue contents. */
    sq_word_from_prev(r14v, 0x18u);
    sq_word_from_prev(r14v, 0x1cu);
    vtx->base_a = g_vtxAlpha;
    sq_word_from_prev(r14v + PVR_VERTEX_SIZE, 0x10u);

    sh4_set_r(13, saved_r13);
    sh4_set_r(14, r14v + 0x40u);
}
