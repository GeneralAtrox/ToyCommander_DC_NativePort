#include "game.h"

/* Ends the frame: counts it, draws the FPS overlay, finishes the PVR pass
   and submits the scene to KM, recording the render id returned by kmRender. */
void Frame_End(void)
{
    g_frameCount = g_frameCount + 1;
    Lib_DebugFpsDraw();
    Mouse_DrawCursor();
    sh4_set_r(14, sh4_r(14));
    Pvr_EndPass();
    g_lastRenderId = kmRender(0);
    kmEndScene(&g_kmConfig);
}
