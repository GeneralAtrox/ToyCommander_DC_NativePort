#include "game.h"

/* Emits the textured TA vertex where the edge from posA to the second point crosses the near plane:
 * the position is interpolated at the crossing, the attributes by Lib_VtxLerpTexAttr, then the vertex is
 * finished (PCW, base alpha) and the TA pointer r14 moves past it.
 * attrB holds the second point's position and posB the attributes of the first (as the callers pass them). */
void Lib_VtxEmitTexNearCross(const LibClipPos *posA, const LibClipPos *posB, const LibClipTexAttr *attrB, const LibClipTexAttr *attrA)
{
    const LibClipPos *far = (const LibClipPos *)(const void *)attrB;
    u32 savedR13 = sh4_r(13);
    u32 outAddr = sh4_r(14);
    LibClipPos *outPos = (LibClipPos *)(uintptr_t)outAddr;
    LibPvrVertexTexF *vertex;
    f32 invNearZ = g_invNearZ;
    f32 nearZ = g_nearZ;
    f32 depthDelta = posA->depth - far->depth;
    f32 t;
    f32 dx;
    f32 dy;

    if (depthDelta > 1e-06f || -depthDelta > 1e-06f) {
        t = (posA->depth - nearZ) / depthDelta;
    } else {
        t = 1.0f;
    }
    outPos->depth = nearZ;
    outPos->inv_w = invNearZ;
    dx = far->x * far->depth - posA->x;
    dy = far->y * far->depth - posA->y;
    outPos->x = sh4_fmac(t, dx, posA->x) * invNearZ;
    outPos->y = sh4_fmac(t, dy, posA->y) * invNearZ;

    sh4_set_r(13, outAddr);
    Lib_VtxLerpTexAttr((LibPvrVertexTexF *)(uintptr_t)outAddr, (const LibClipTexAttr *)(const void *)posB, attrA, t);

    vertex = (LibPvrVertexTexF *)(uintptr_t)sh4_r(14);
    vertex->pcw = PVR_PCW_VERTEX;
    vertex->base_a = g_vtxAlpha;
    if (outAddr - 0xe0000000u < 0x04000000u) {
        /* In the store-queue window, the bytes nobody wrote are sent from what the queues held last:
         * the vertex before this one. */
        const LibPvrVertexTexF *previous = vertex - 1;
        vertex->unused_18[0] = previous->unused_18[0];
        vertex->unused_18[1] = previous->unused_18[1];
        *(u32 *)&vertex->offset_a = *(const u32 *)&previous->offset_a;
    }
    sh4_set_r(13, savedR13);
    sh4_set_r(14, (u32)(uintptr_t)(vertex + 1));
}
