#include "game.h"

/* Shuts the display down if it is ready: unblocks the strip head, frees the Kamui vertex
 * buffer (if any) and clears the ready flag. */
void Display_Shutdown(void)
{
    void *vertexBuffer;

    if (g_displayReady == 0) {
        return;
    }

    StripHead_BlockGlobalParams(1);

    vertexBuffer = g_kmConfig.vertex_buffer;
    if (vertexBuffer != 0) {
        Mem_FreeAligned(vertexBuffer);
        g_kmConfig.vertex_buffer = 0;
    }

    g_displayReady = 0;
}
