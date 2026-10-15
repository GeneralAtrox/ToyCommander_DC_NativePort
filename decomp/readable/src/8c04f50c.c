#include "game.h"

/* Restores the game clock from the top of g_clockStack: the saved game time and frame length.
 * A negative frame length (an unsigned value read as signed) is shifted back into range. */
void Clock_Restore(void)
{
    u32 popped[2] = {0u, 0u};
    f32 timeStep;

    Clock_Tick();
    g_lastFrameMs = g_clockMs;
    Lib_DynArrayPop((LibDynArray *)g_clockStack, popped);
    g_gameTime = popped[0];
    g_frameTicks = popped[1];

    timeStep = (f32)(s32)popped[1];
    if (0.0f > timeStep) {
        timeStep = timeStep + 4294967296.0f;
    }
    g_timeStep = timeStep;
}
