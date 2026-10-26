#include "game.h"

/* Store-queue fill: the pref of the 32-byte block at addr sends the words the C code did not store since the
 * queue last sent this slot. Those words keep the block the queue held before, the one 0x40 bytes earlier.
 * Only the store-queue window sends blocks, and only when that earlier block is in the window too. */
static void sq_fill_rest(u32 addr, u32 first_word)
{
    u32 *dst;
    const u32 *old;
    u32 j;

    if ((addr & 0xfc000000u) != 0xe0000000u || ((addr - 0x40u) & 0xfc000000u) != 0xe0000000u) {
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
    u32 callerR13 = sh4_r(13);
    u32 vertexAddr = sh4_r(14);
    LibClipPos *vertex = (LibClipPos *)(uintptr_t)vertexAddr;
    LibClipPos *nextVertex;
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
    x = sh4_fmac(t, bx - a->x, a->x);
    by = b->y * b->depth;
    y = sh4_fmac(t, by - a->y, a->y);
    vertex->x = x * invNearZ;
    vertex->y = y * invNearZ;

    sh4_set_r(13, vertexAddr);
    Lib_VtxLerpTexAttrAlpha((LibPvrVertexTexF *)vertex, attrA, attrB, t);

    vertexAddr = sh4_r(14);
    vertex = (LibClipPos *)(uintptr_t)vertexAddr;
    ((LibPvrVertexTexF *)vertex)->pcw = PVR_PCW_VERTEX;
    sq_fill_rest(vertexAddr, 4u);

    nextVertex = (LibClipPos *)(uintptr_t)(vertexAddr + PVR_VERTEX_SIZE);
    nextVertex->depth = g_vtxAlpha;
    sq_fill_rest(vertexAddr + PVR_VERTEX_SIZE, 1u);

    sh4_set_r(13, callerR13);
    sh4_set_r(14, vertexAddr + 2u * PVR_VERTEX_SIZE);
}
