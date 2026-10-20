#include "game.h"

/* Writes the TA vertex where the strip edge a-b crosses the near plane, lerping its colour from colorA to
 * colorB, then steps r14 past the vertex and the next slot. */
void Lib_ClipStripColorEmitNear(const LibClipPos *a, const LibClipColor *colorA, const LibClipPos *b, const LibClipColor *colorB)
{
    LibPvrVertexColorF *vertex;
    LibPvrVertexColorF *block;
    LibPvrVertexColorF *sent;
    LibPvrVertexColorF *prev;
    f32 depthDelta;
    f32 absDelta;
    f32 t;
    u32 alphaAddr;
    u32 blk;

    vertex = (LibPvrVertexColorF *)(uintptr_t)sh4_r(14);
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
    vertex->x = (a->x + t * (b->x * b->depth - a->x)) * g_invNearZ;
    vertex->y = (a->y + t * (b->y * b->depth - a->y)) * g_invNearZ;

    Lib_VtxLerpColorF(vertex, colorA, colorB, t);

    block = (LibPvrVertexColorF *)(uintptr_t)sh4_r(14);
    block->pcw = PVR_PCW_VERTEX;
    alphaAddr = (u32)(uintptr_t)block + 16u;
    block->a = g_vtxAlpha;

    /* The 32-byte block at blk is sent by pref; its r, g, b words that were not written here
     * keep the block sent 0x40 bytes earlier. */
    blk = alphaAddr & 0xffffffe0u;
    if ((blk & 0xfc000000u) == 0xe0000000u) {
        sent = (LibPvrVertexColorF *)(uintptr_t)blk;
        prev = (LibPvrVertexColorF *)(uintptr_t)(blk - 0x40u);
        sent->r = prev->r;
        sent->g = prev->g;
        sent->b = prev->b;
    }

    sh4_set_r(14, alphaAddr + 16u);
}
