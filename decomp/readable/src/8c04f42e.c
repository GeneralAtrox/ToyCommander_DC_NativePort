#include "game.h"

/* Once per frame: updates the frame length and advances the game clock, unless the clock is paused.
 * The millisecond difference is unsigned; a negative float means it wrapped, so 2^32 is added back. */
void Clock_Update(void)
{
    u32 frameTicks;
    f32 frameTime;

    Clock_Tick();
    if (g_clockPauseCount == 0) {
        frameTicks = g_clockMs - g_lastFrameMs;
        g_frameTicks = frameTicks;

        frameTime = (f32)(s32)frameTicks;
        if (frameTime < 0.0f) {
            frameTime = frameTime + 4294967296.0f;
        }
        g_timeStep = frameTime;

        g_gameTime += frameTicks;
    }
    g_lastFrameMs = g_clockMs;
}
