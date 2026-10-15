#include "game.h"

/* Ends the current frame. When presenting, counts the frame and draws the
   debug FPS overlay and the mouse cursor before the pass ends. Then renders
   (flip when not presenting) and ends the scene. */
void Frame_Finish(s32 present)
{
    if (present != 0) {
        g_frameCount = g_frameCount + 1;
        Lib_DebugFpsDraw();
        Mouse_DrawCursor();
    }
    Pvr_EndPass();
    g_lastRenderId = kmRender((u32)(present == 0));
    kmEndScene(&g_kmConfig);
}
