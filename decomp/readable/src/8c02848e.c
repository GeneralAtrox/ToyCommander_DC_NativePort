#include "game.h"

/* Snapshot the current screen margins into the edit buffer. */
void ScreenMargins_BeginEdit(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        g_screenMarginsEdit[i] = g_screenMargins[i];
    }
}
