#include "game.h"

/* Closes the screen wipe: scrolls the remaining offset down by the step each
   frame, then resets the display position and the offset. */
void Screen_WipeClose(void)
{
    g_wipeOffset = g_wipeOffset - g_wipeStep;

    while (g_wipeOffset > 0) {
        g_wipeStep = g_wipeStep - 2;
        if (g_wipeStep < 1) {
            g_wipeStep = 1;
        }

        if (g_wipeOffset < 0) {
            g_wipeOffset = 0;
        }

        Display_SetPositionVSync(0, g_wipeOffset);
        g_wipeOffset = g_wipeOffset - g_wipeStep;
    }

    Display_SetPositionVSync(0, 1);
    Display_SetPositionVSync(0, 0);
    g_wipeOffset = 0;
}
