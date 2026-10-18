#include "game.h"

/* Ends the current colour strip: if the last vertex was held back for clipping, flush the clipper and
 * close the strip with an end-of-strip vertex. The next vertex then goes to the plain colour writer. */
void Lib_ClipStripEndColor(void)
{
    ClipVertexColorFn handler;
    u32 *last_vertex;

    handler = g_clipVertexColorFn;

    if (handler == Lib_ClipStripColorInside) {
        last_vertex = (u32 *)(uintptr_t)(sh4_r(14) - PVR_VERTEX_SIZE);
        last_vertex[0] = PVR_PCW_VERTEX_END;
    } else if (handler == Lib_ClipStripColorClipped) {
        sh4_set_r(14, sh4_r(14));
        Lib_ClipStripColorFlush(g_clipColorStrip.behind_mask, 1);
        /* The flush advances r14, so the end vertex is found from the new write pointer. */
        last_vertex = (u32 *)(uintptr_t)(sh4_r(14) - PVR_VERTEX_SIZE);
        last_vertex[0] = PVR_PCW_VERTEX_END;
    }

    g_clipVertexColorFn = Lib_ClipStripVertexColor;
}
