#include "game.h"

/* Kamui display mode code for a configured bits-per-pixel value; 16 bpp and anything else use 0. */
static u32 Display_BppCode(s32 bpp)
{
    if (bpp == 15) {
        return 1;
    }
    if (bpp == 24) {
        return 4;
    }
    if (bpp == 32) {
        return 5;
    }
    return 0;
}

/* Sets the frame buffer size from the display configuration, finds its mode code, and switches the display to it. */
void Display_ApplyMode(void)
{
    DisplayConfig *config = g_displayConfig;
    u32 bppCode;

    g_frameBufferHeight = (f32)config->height;
    g_frameBufferYScale = 1.0f;

    g_displayModeCode = Display_FindModeCode(config->width, config->height,
                                             config->flags & DISPLAY_CFG_ALT_MODE);

    bppCode = Display_BppCode(config->bpp);
    kmSetDisplayMode(g_displayModeCode, bppCode,
                     config->flags & DISPLAY_CFG_KM_ARG3,
                     config->flags & DISPLAY_CFG_KM_ARG4);
}
