#include "game.h"

/* Ends a textured clip strip. For the two clip functions that write strip vertices, the vertex word two slots back
 * is marked as the strip end; a flush first when the clipped variant is active. Then the plain vertex writer is
 * installed. */
void Lib_ClipStripEndTex(f32 unusedFr4)
{
    ClipVertexTexFn clipFn = g_clipVertexTexFn;
    u32 writePos;
    u32 *endWord;

    if (clipFn == Lib_ClipStripTexClipped) {
        sh4_set_r(14, sh4_r(14));
        Lib_ClipStripTexFlush(g_clipTexStrip.behind_mask, 1, unusedFr4);
    } else if (clipFn != Lib_ClipStripTexInside) {
        g_clipVertexTexFn = Lib_ClipStripVertexTex;
        return;
    }

    writePos = sh4_r(14);
    endWord = (u32 *)(uintptr_t)(writePos - 2 * PVR_VERTEX_SIZE);

    /* In the store-queue window the end word's line shares its queue with the current line: the queue's earlier
     * stores (the bytes below the write position) go out with it. */
    if (writePos >= 0xe0000000u) {
        u32 queued = writePos & 0x1fu;
        const u8 *src = (const u8 *)(uintptr_t)(writePos & ~0x1fu);
        u8 *dst = (u8 *)(uintptr_t)((writePos - 2 * PVR_VERTEX_SIZE) & ~0x1fu);
        u32 i;

        for (i = 0; i < queued; i++) {
            dst[i] = src[i];
        }
    }

    *endWord = PVR_PCW_VERTEX_END;
    g_clipVertexTexFn = Lib_ClipStripVertexTex;
}
