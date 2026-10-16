#include "game.h"

/* Records the display settings, keeps the selected device and mode inside the enumerated ones, then sets the
 * selected mode. flags bit 0x10 sets g_displayFlag10. */
s32 Display_SelectMode(u32 unused_r4, u32 flags)
{
    s32 deviceCount;
    s32 modeCount;
    DisplayModeInfo *mode;
    s32 width;
    s32 height;

    (void)unused_r4;

    g_displayBppUnset = (g_displayDesiredBpp == 0) ? 1u : 0u;
    g_displayFlag10 = ((flags & 0x10u) != 0) ? 1u : 0u;

    Display_LoadSettings();

    Lib_DisplayDriverEnum();
    deviceCount = g_displayDeviceCount;
    if (g_displayDevice > deviceCount) {
        g_displayDevice = deviceCount - 1;
    }
    if (g_displayDevice < 0) {
        g_displayDevice = 0;
    }

    Lib_DisplayModeEnum();
    modeCount = g_displayModeCount;
    if (g_displayModeIndex > modeCount) {
        g_displayModeIndex = modeCount - 1;
    }
    if (g_displayModeIndex < 0) {
        g_displayModeIndex = 0;
    }

    Lib_DisplaySetFlagIfState2();

    mode = &g_displayModes[g_displayModeIndex];
    height = sh4_ftrc(mode->height);
    width = sh4_ftrc(mode->width);
    return Display_SetMode(width, height, mode->bpp);
}
