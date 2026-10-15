#include "game.h"

/* Resets the clock and FPS counters, sets up the clock stack and records the timer start. */
void Clock_Init(void)
{
    g_fps = 0;
    g_frameCount = 0;
    g_gameTime = 0;

    Lib_DynArrayInit((LibDynArray *)g_clockStack, 8, CLOCK_STACK_DEPTH);

    Sy_TimerStart();
    g_lastTimerCount = (u32)Sy_TimerGetCount();

    g_clockMs = 0;
    g_lastFrameMs = 0;
    g_fpsWindowStart = g_clockMs;
    g_nextBlinkMs = g_clockMs;
}
