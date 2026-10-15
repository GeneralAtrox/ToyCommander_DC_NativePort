#include "game.h"

/* Ends a textured clip strip. For the two clip functions that write strip vertices, the vertex word two slots back
 * is marked as the strip end; a flush first when the clipped variant is active. Then the plain vertex writer is
 * installed. */
void Lib_ClipStripEndTex(f32 unusedFr4)
{
    ClipVertexTexFn clipFn = g_clipVertexTexFn;
    u32 *endWord;

    if (clipFn == Lib_ClipStripTexClipped) {
        sh4_set_r(14, sh4_r(14));
        Lib_ClipStripTexFlush(g_clipTexStrip.behind_mask, 1, unusedFr4);
    } else if (clipFn != Lib_ClipStripTexInside) {
        g_clipVertexTexFn = Lib_ClipStripVertexTex;
        return;
    }

    endWord = (u32 *)(uintptr_t)(sh4_r(14) - 2 * PVR_VERTEX_SIZE);
    *endWord = PVR_PCW_VERTEX_END;
    g_clipVertexTexFn = Lib_ClipStripVertexTex;
}
