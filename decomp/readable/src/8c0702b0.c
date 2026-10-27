#include "game.h"

/* Store-queue fill for the pref of the 32-byte block at addr: the words in wordMask (bit j = word j) that no store
 * and no callee write filled take the block the queue held before, the one 0x40 bytes earlier. Nothing happens
 * unless both blocks are in the store-queue window. */
static void sq_fill_old_words(u32 addr, u32 wordMask)
{
    u32 *dst;
    const u32 *old;
    u32 j;

    if ((addr & 0xfc000000u) != 0xe0000000u || ((addr - 0x40u) & 0xfc000000u) != 0xe0000000u) {
        return;
    }
    dst = (u32 *)(uintptr_t)addr;
    old = (const u32 *)(uintptr_t)(addr - 0x40u);
    for (j = 0; j < 8u; j++) {
        if (wordMask & (1u << j)) {
            dst[j] = old[j];
        }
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
    vertex->x = x * invNearZ;
    y = sh4_fmac(t, by - a->y, a->y);
    vertex->y = y * invNearZ;

    sh4_set_r(13, vertexAddr);
    Lib_VtxLerpTexAttrAlpha((LibPvrVertexTexF *)vertex, attrA, attrB, t);

    vertexAddr = sh4_r(14);
    vertex = (LibClipPos *)(uintptr_t)vertexAddr;
    ((LibPvrVertexTexF *)vertex)->pcw = PVR_PCW_VERTEX;
    /* the callee wrote words 4 and 5; words 6 and 7 are the queue's old contents */
    sq_fill_old_words(vertexAddr, 0xc0u);

    nextVertex = (LibClipPos *)(uintptr_t)(vertexAddr + PVR_VERTEX_SIZE);
    nextVertex->depth = g_vtxAlpha;
    /* the callee wrote words 1..3 and 5..7 of this vertex; word 4 is the queue's old contents */
    sq_fill_old_words(vertexAddr + PVR_VERTEX_SIZE, 0x10u);

    sh4_set_r(13, callerR13);
    sh4_set_r(14, vertexAddr + 2u * PVR_VERTEX_SIZE);
}
