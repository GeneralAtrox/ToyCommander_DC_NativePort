#include "game.h"

/* Advances the game clock from the hardware timer, then refreshes the FPS
   counter once per CLOCK_FPS_WINDOW_MS and toggles the blink state. */
void Clock_Tick(void)
{
    u32 timerCount;
    u32 timerDelta;
    u32 windowMs;
    u32 scaledFrames;
    u32 windowRatio;

    timerCount = (u32)Sy_TimerGetCount();
    timerDelta = timerCount - g_lastTimerCount;
    g_lastTimerCount = timerCount;

    g_timerRemainder += timerDelta * 1000u;
    while (g_timerRemainder >= CLOCK_TIMER_HZ) {
        g_timerRemainder -= CLOCK_TIMER_HZ;
        g_clockMs += 1u;
    }

    windowMs = g_clockMs - g_fpsWindowStart;
    if (windowMs >= CLOCK_FPS_WINDOW_MS) {
        scaledFrames = g_frameCount * 1000u + (windowMs >> 1);
        g_fps = Shc_DivU32(windowMs, scaledFrames);
        g_frameCount = 0u;

        windowRatio = Shc_DivU32(1000u, windowMs);
        g_fpsWindowStart += windowRatio * 1000u;
    }

    if (g_clockMs > g_nextBlinkMs) {
        g_blinkOn ^= 1u;
        g_nextBlinkMs = g_blinkPeriod + g_clockMs;
    }
}
