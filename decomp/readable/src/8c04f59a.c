#include "game.h"

/* Converts a tick count to seconds. Negative counts are read as unsigned 32-bit values. */
f32 Timer_TicksToSeconds(s32 ticks)
{
    f32 seconds = (f32)ticks;

    if (ticks < 0) {
        seconds = seconds + 4294967296.0f;
    }
    return seconds * 1.28e-06f;
}
