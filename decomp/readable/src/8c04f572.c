#include "game.h"

/* Returns the ticks since the last lap (or reset) and restarts the lap.
   A NULL timer uses the global default timer. */
s32 Timer_Lap(TickTimer *timer)
{
    TickTimer *lapTimer = timer;
    u32 now;
    s32 elapsed;

    if (lapTimer == 0) {
        lapTimer = &g_defaultTimer;
    }
    now = (u32)Sy_TimerGetCount();
    elapsed = (s32)(now - lapTimer->start);
    lapTimer->start = now;
    lapTimer->elapsed = elapsed;
    return elapsed;
}
