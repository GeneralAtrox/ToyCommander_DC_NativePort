#include "game.h"

/* Returns the index of the display mode that fits width x height with the least slack
 * (the sum of the two size overshoots over the requested size), or LIB_DISPLAY_MODE_NONE. */
s32 Lib_DisplayModeFindBest(s32 width, s32 height)
{
    s32 count = g_displayModeCount;
    s32 best = LIB_DISPLAY_MODE_NONE;
    s32 bestSlack = 0;
    s32 i;

    for (i = 0; i < count; i++) {
        DisplayModeInfo *mode = &g_displayModes[i];
        s32 slack;

        if ((f32)width > mode->width) {
            continue;
        }
        if ((f32)height > mode->height) {
            continue;
        }

        slack = (s32)((u32)sh4_ftrc(mode->width) - (u32)width
                      + (u32)sh4_ftrc(mode->height) - (u32)height);
        if (best == LIB_DISPLAY_MODE_NONE || slack < bestSlack) {
            best = i;
            bestSlack = slack;
        }
    }

    return best;
}
