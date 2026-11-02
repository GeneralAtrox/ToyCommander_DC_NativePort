#include "game.h"

/* Ends the textured strip being clipped: flushes a clipped strip's pending vertices, marks the last TA vertex
 * written as the strip end and resets the vertex handler for the next strip. */
void Lib_ClipStripEndTex(f32 unusedFr4)
{
    ClipVertexTexFn handler = g_clipVertexTexFn;

    if (handler == Lib_ClipStripTexInside || handler == Lib_ClipStripTexClipped) {
        if (handler == Lib_ClipStripTexClipped) {
            /* fr4 is passed through as the alpha */
            sh4_set_r(14, sh4_r(14));
            Lib_ClipStripTexFlush(g_clipTexStrip.behind_mask, 1, unusedFr4);
        }
        /* the vertex before the one at r14 - 0x20 ends the strip */
        *(u32 *)(uintptr_t)(sh4_r(14) - 2 * PVR_VERTEX_SIZE) = PVR_PCW_VERTEX_END;
    }
    g_clipVertexTexFn = Lib_ClipStripVertexTex;
}
