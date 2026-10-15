#include "game.h"

/* Sets the full-screen flag when the render mode is the PVR mode. */
void Lib_DisplaySetFlagIfState2(void)
{
    if (g_renderMode == RENDER_MODE_PVR) {
        g_displayFullScreen = 1u;
    }
}
