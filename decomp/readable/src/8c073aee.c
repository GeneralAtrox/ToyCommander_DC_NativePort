#include "game.h"

/* Rebuilds the colour depth and display mode lists for the selected display device, then picks the mode
 * closest to the screen size if no mode is chosen yet. Returns the number of modes listed. */
s32 Lib_DisplayModeEnum(void)
{
    LibDisplayDevice *device;
    s32 screen_height;
    s32 screen_width;

    if (g_displayDevice >= g_displayDeviceCount) {
        g_displayDevice = 0;
    }

    Lib_ColorDepthListReset();

    g_displayModeCount = 0;
    device = &g_displayDevices[g_displayDevice];
    if (device->type == LIB_DISPLAY_DEVICE_KAMUI) {
        Lib_DisplayModeListAddKamui();
    }

    if (g_displayModeIndex < 0) {
        screen_height = sh4_ftrc(g_screenHeight);
        screen_width = sh4_ftrc(g_screenWidth);
        g_displayModeIndex = Lib_DisplayModeFindBest(screen_width, screen_height);
    }

    return g_displayModeCount;
}
