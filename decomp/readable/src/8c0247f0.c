#include "game.h"

/* Steps the screen wipe open: advances the wipe step and scrolls the
   offset until it passes the screen height. */
void Screen_WipeOpen(void)
{
    u32 sum;
    s32 limit;

    g_wipeStep = 1;
    g_wipeOffset = 0;
    limit = sh4_ftrc(g_screenHeight);
    if (limit < 0) {
        return;
    }
    do {
        g_wipeStep = (s32)((u32)g_wipeStep + 2);
        Display_SetPositionVSync(0, g_wipeOffset);
        sum = (u32)g_wipeOffset + (u32)g_wipeStep;
        g_wipeOffset = (s32)sum;
        limit = sh4_ftrc(g_screenHeight);
    } while ((s32)sum <= limit);
}
