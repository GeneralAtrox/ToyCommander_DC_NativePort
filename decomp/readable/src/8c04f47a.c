#include "game.h"

/* Increments the clock pause counter. */
void Clock_Pause(void)
{
    g_clockPauseCount = g_clockPauseCount + 1;
}
