#include "game.h"

/* Whether an address lies in the store-queue window 0xe0000000..0xe3ffffff. */
static int Lib_IsStoreQueueAddr(u32 addr)
{
    return (addr & 0xfc000000u) == 0xe0000000u;
}

/* Writes the TA vertex where the strip edge a-b crosses the near plane, lerping its colour from colorA to
 * colorB, then steps r14 past the vertex and the next slot. */
void Lib_ClipStripColorEmitNear(const LibClipPos *a, const LibClipColor *colorA, const LibClipPos *b, const LibClipColor *colorB)
{
    LibPvrVertexColorF *vertex;
    LibPvrVertexColorF *block;
    f32 depthDelta;
    f32 absDelta;
    f32 t;
    f32 xDelta;
    f32 yDelta;
    u32 savedR13;
    u32 vertexAddr;
    u32 alphaAddr;
    u32 sentAddr;
    u32 prevAddr;
    u8 *dst;
    const u8 *src;
    u32 j;

    vertexAddr = sh4_r(14);
    vertex = (LibPvrVertexColorF *)(uintptr_t)vertexAddr;
    savedR13 = sh4_r(13);

    depthDelta = a->depth - b->depth;
    absDelta = depthDelta;
    if (depthDelta < 0.0f) {
        absDelta = -depthDelta;
    }
    if (absDelta > 1e-6f) {
        t = (a->depth - g_nearZ) / depthDelta;
    } else {
        t = 1.0f;
    }

    *(f32 *)&vertex->pcw = g_nearZ;
    vertex->z = g_invNearZ;
    xDelta = b->x * b->depth - a->x;
    vertex->x = sh4_fmac(t, xDelta, a->x) * g_invNearZ;
    yDelta = b->y * b->depth - a->y;
    vertex->y = sh4_fmac(t, yDelta, a->y) * g_invNearZ;

    sh4_set_r(13, vertexAddr);
    Lib_VtxLerpColorF(vertex, colorA, colorB, t);

    block = (LibPvrVertexColorF *)(uintptr_t)sh4_r(14);
    block->pcw = PVR_PCW_VERTEX;
    alphaAddr = (u32)(uintptr_t)block + 16u;
    block->a = g_vtxAlpha;

    /* The pref at the alpha word sends its 32-byte block. Bytes of that block outside the vertex's own 32 bytes
     * (pcw..b) were not stored here, so they take the block sent 0x40 bytes earlier. */
    sentAddr = alphaAddr & 0xffffffe0u;
    prevAddr = sentAddr - 0x40u;
    if (Lib_IsStoreQueueAddr(alphaAddr) && Lib_IsStoreQueueAddr(prevAddr)) {
        dst = (u8 *)(uintptr_t)sentAddr;
        src = (const u8 *)(uintptr_t)prevAddr;
        for (j = 0; j < 32u; j++) {
            if (sentAddr + j - vertexAddr >= 32u) {
                dst[j] = src[j];
            }
        }
    }

    sh4_set_r(14, alphaAddr + 16u);
    sh4_set_r(13, savedR13);
}
