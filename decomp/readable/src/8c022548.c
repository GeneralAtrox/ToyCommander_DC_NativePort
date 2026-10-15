#include "game.h"

/* Switches the display alt mode, but only when the requested mode differs from
   the current one and the render mode is PVR (hardware fog). */
void Display_SetAltModeIfChanged(s32 alt)
{
    if ((u32)alt == g_displayAltMode) {
        return;
    }
    if (g_renderMode != RENDER_MODE_PVR) {
        return;
    }
    Display_SetAltMode(alt);
}
