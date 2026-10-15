#include "game.h"

/* Steps a fade-in: the alpha of the colour drops by rate per tick since the last step, then the fade is drawn.
 * Returns 1 once the alpha has reached 0 (the fade is done), 0 while it is still running. */
s32 Fade_StepIn(Fade *fade)
{
    u32 elapsed;
    f32 elapsed_f;
    s32 ticks;
    s32 alpha;

    if ((fade->flags & FADE_IN_DONE) != 0) {
        return 1;
    }
    if ((fade->flags & FADE_IN_RUNNING) == 0) {
        fade->flags = FADE_IN_RUNNING;
        fade->start_time = g_gameTime;
        fade->start_alpha = fade->argb >> 24;
    }

    /* The elapsed time is unsigned; it is converted to float the same way the FPU path does it. */
    elapsed = g_gameTime - fade->start_time;
    elapsed_f = (f32)(s32)elapsed;
    if ((s32)elapsed < 0) {
        elapsed_f = elapsed_f + 4294967296.0f;
    }
    ticks = sh4_ftrc(fade->rate * elapsed_f);

    if (ticks > 0) {
        alpha = (s32)(fade->argb >> 24) - ticks;
        if (alpha < 0) {
            alpha = 0;
        }
        fade->argb = ((u32)alpha << 24) | (fade->argb & 0x00ffffffu);
        fade->start_time = g_gameTime;
    }

    Fade_Draw(fade);

    if ((fade->argb >> 24) == 0) {
        fade->flags = FADE_IN_DONE;
        return 1;
    }
    return 0;
}
