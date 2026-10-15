#include "game.h"

/* Restarts a tick timer: clears its last lap and records the current tick count.
   A null timer means the shared default timer. */
void Timer_Reset(TickTimer *timer)
{
    TickTimer *target = timer;

    if (target == 0) {
        target = &g_defaultTimer;
    }
    target->elapsed = 0;
    target->start = (u32)Sy_TimerGetCount();
}
