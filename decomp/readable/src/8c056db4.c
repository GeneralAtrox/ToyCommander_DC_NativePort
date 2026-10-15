#include "game.h"

/* On a VGA-type cable, looks up the display mode for the configured size (alt selects the alternate mode), then
 * sets it through Kamui with the configured pixel format and the two flag-selected options. */
void Display_SetAltMode(s32 alt)
{
    DisplayConfig *config;
    u32 pixelFormat;
    u32 flags;

    if (g_videoCable != VIDEO_CABLE_ALT) {
        return;
    }

    config = g_displayConfig;
    g_displayModeCode = Display_FindModeCode(config->width, config->height, alt == 1);

    /* The lookup may have changed the configuration, so read it again. */
    config = g_displayConfig;
    if (config->bpp == 15) {
        pixelFormat = 1;
    } else if (config->bpp == 24) {
        pixelFormat = 4;
    } else if (config->bpp == 32) {
        pixelFormat = 5;
    } else {
        pixelFormat = 0;
    }

    flags = config->flags;
    kmSetDisplayMode(g_displayModeCode, pixelFormat, flags & DISPLAY_CFG_KM_ARG3, flags & DISPLAY_CFG_KM_ARG4);
}
