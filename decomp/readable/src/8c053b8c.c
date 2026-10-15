#include "game.h"

/* Selects the mode for flags and returns the result Display_SelectMode leaves in r0. */
static s32 Display_SelectModeResult(u32 flags)
{
    return ((s32 (*)(u32, u32))Display_SelectMode)(0, flags);
}

/* Takes the display settings from the current configuration: the bit depth, the screen size (filled in with the
 * default size when unset) and the mode selection for its flags. */
s32 Display_Init(void)
{
    DisplayConfig *config = g_displayConfig;

    if (config == NULL) {
        return 0;
    }
    g_displayDesiredBpp = config->bpp;
    if (config->width == 0) {
        config->width = DISPLAY_DEFAULT_WIDTH;
    }
    g_screenWidth = (f32)config->width;
    if (config->height == 0) {
        config->height = DISPLAY_DEFAULT_HEIGHT;
    }
    g_screenHeight = (f32)config->height;
    return Display_SelectModeResult(config->flags);
}
