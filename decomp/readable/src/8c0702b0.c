#include "game.h"

/* Store-queue model: after the 32-byte block at addr is sent, the words from first_word on were not
 * stored since the queue last sent this slot, so they still hold the block sent 0x40 bytes earlier.
 * Only the store-queue window (0xe0000000..0xe3ffffff) sends blocks; elsewhere the pref does nothing. */
static void sq_fill_rest(u32 addr, u32 first_word)
{
    u32 *dst;
    const u32 *old;
    u32 j;

    if ((addr & 0xfc000000u) != 0xe0000000u) {
        return;
    }
    dst = (u32 *)(uintptr_t)addr;
    old = (const u32 *)(uintptr_t)(addr - 0x40u);
    for (j = first_word; j < 8u; j++) {
        dst[j] = old[j];
    }
}

/* Emits the first of a strip's two new vertices where the edge a-b crosses the near plane:
 * the crossing point is lerped between a and b, then written as a TA vertex at r14. */
void Lib_ClipStripTexEmitNear(const LibClipPos *a, const LibClipTexAttr *attrA, const LibClipPos *b, const LibClipTexAttr *attrB)
{
    u32 r14v = sh4_r(14);
    LibClipPos *vertex = (LibClipPos *)(uintptr_t)r14v;
    LibClipPos *nextVertex = (LibClipPos *)(uintptr_t)(r14v + 0x20u);
    f32 nearZ = g_nearZ;
    f32 invNearZ = g_invNearZ;
    f32 depthDelta = a->depth - b->depth;
    f32 t = 1.0f;
    f32 bx;
    f32 by;
    f32 x;
    f32 y;

    if (depthDelta > 1e-6f || depthDelta < -1e-6f) {
        t = (a->depth - nearZ) / depthDelta;
    }

    vertex->depth = nearZ;
    vertex->inv_w = invNearZ;

    bx = b->x * b->depth;
    x = a->x + t * (bx - a->x);
    by = b->y * b->depth;
    y = a->y + t * (by - a->y);
    vertex->x = x * invNearZ;
    vertex->y = y * invNearZ;

    Lib_VtxLerpTexAttrAlpha((LibPvrVertexTexF *)vertex, attrA, attrB, t);

    ((LibPvrVertexTexF *)vertex)->pcw = PVR_PCW_VERTEX;
    sq_fill_rest(r14v, 4u);

    nextVertex->depth = g_vtxAlpha;
    sq_fill_rest(r14v + 0x20u, 1u);

    sh4_set_r(14, r14v + 0x40u);
}
