#include "game.h"

/* Restores the default margins, then copies the saved margins into the edit copy. */
void ScreenMargins_Reset(void)
{
    s32 i;

    ScreenMargins_SetDefaults();
    for (i = 0; i < 4; i++) {
        g_screenMarginsEdit[i] = g_screenMargins[i];
    }
}
