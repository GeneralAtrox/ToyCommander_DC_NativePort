#include "game.h"

/* Adds the 16 bpp colour depth and the first display mode of g_displayModeTable to g_displayModes.
 * The mode's name is written with sprintf: resolution, cable name and an 'I' (interlaced) or ' ' suffix. */
void Lib_DisplayModeListAddKamui(void)
{
    const DisplayModeEntry *entry = g_displayModeTable;
    DisplayModeInfo *mode;
    char interlaced;

    Lib_ColorDepthListAdd(LIB_DISPLAY_MODE_BPP);

    if (g_displayModeCount >= DISPLAY_MODE_INFO_MAX) {
        return;
    }

    mode = &g_displayModes[g_displayModeCount];
    mode->width = (f32)entry->width;
    mode->height = (f32)entry->height;
    mode->bpp = LIB_DISPLAY_MODE_BPP;

    if (entry->flag == LIB_DISPLAY_MODE_INTERLACED) {
        interlaced = LIB_DISPLAY_MODE_CHAR_INTERLACED;
    } else {
        interlaced = LIB_DISPLAY_MODE_CHAR_PROGRESSIVE;
    }

    sprintf((char *)mode, g_strDisplayModeFmt, g_displayCableNames[entry->cable],
            entry->width, entry->height, interlaced);
    g_displayModeCount++;
}
