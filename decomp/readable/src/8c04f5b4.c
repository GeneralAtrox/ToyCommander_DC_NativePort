#include "game.h"

/* Converts the last lap's tick count to seconds. A null timer means the default timer.
 * The count is signed, but a negative value is converted as unsigned (2^32 is added). */
f32 Timer_GetElapsedSeconds(const TickTimer *timer)
{
    const TickTimer *source = timer;
    f32 seconds;

    if (source == NULL) {
        source = &g_defaultTimer;
    }

    seconds = (f32)source->elapsed;
    if (source->elapsed < 0) {
        seconds = seconds + 4294967296.0f;
    }

    return seconds * 1.28e-06f;
}
