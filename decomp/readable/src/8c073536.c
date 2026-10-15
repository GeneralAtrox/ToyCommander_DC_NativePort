#include "game.h"

/* Draws "FPS nn" at (g_libFpsX, g_libFpsY) while g_libFpsShow is nonzero. */
void Lib_DebugFpsDraw(void)
{
    if (g_libFpsShow == 0) {
        return;
    }

    sh4_set_r(14, sh4_r(14));
    Text_Printf(g_libFpsX, g_libFpsY, g_strFpsFmt, g_fps);
}
