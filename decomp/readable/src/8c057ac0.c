#include "game.h"

/* Waits, unless the game is exiting, until the last submitted render has finished. */
void Pvr_WaitRenderDone(void)
{
    s32 status;

    if (g_exitRequest != 0) {
        return;
    }
    do {
        status = Km_GetTextureStatus(g_lastRenderId);
    } while (status != PVR_RENDER_DONE_MAX);
}
