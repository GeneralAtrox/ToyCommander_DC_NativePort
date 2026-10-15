#include "game.h"

/* Commits the edited screen margins to the active margins. */
void ScreenMargins_ApplyEdit(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        g_screenMargins[i] = g_screenMarginsEdit[i];
    }
}
