#include "game.h"

/* Ends the current colour strip: if the last vertex was held back for clipping, flush the clipper and
 * close the strip with an end-of-strip vertex. The next vertex then goes to the plain colour writer. */
void Lib_ClipStripEndColor(void)
{
    u32 ta_write;
    u32 *last_vertex;
    ClipVertexColorFn handler;

    ta_write = sh4_r(14);
    last_vertex = (u32 *)(uintptr_t)(ta_write - PVR_VERTEX_SIZE);
    handler = g_clipVertexColorFn;

    if (handler == Lib_ClipStripColorInside) {
        last_vertex[0] = PVR_PCW_VERTEX_END;
    } else if (handler == Lib_ClipStripColorClipped) {
        Lib_ClipStripColorFlush(g_clipColorStrip.behind_mask, 1);
        last_vertex[0] = PVR_PCW_VERTEX_END;
    }

    g_clipVertexColorFn = Lib_ClipStripVertexColor;
}
