#include "game.h"

/* Undoes one pause level; the clock is only refreshed while it is still paused. */
void Clock_Resume(void)
{
    if (g_clockPauseCount != 0) {
        Clock_Update();
        g_clockPauseCount = g_clockPauseCount - 1;
    }
}
