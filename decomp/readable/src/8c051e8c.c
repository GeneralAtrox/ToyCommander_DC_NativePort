#include "game.h"

/* Advances a fade to black by the time since it started, and draws it. Returns 1 once the fade is done. */
s32 Fade_StepOut(Fade *fade)
{
    u32 elapsed;
    f32 elapsed_f;
    s32 alpha;

    if ((fade->flags & FADE_OUT_DONE) != 0) {
        return 1;
    }

    if ((fade->flags & FADE_OUT_RUNNING) == 0) {
        fade->flags = FADE_OUT_RUNNING;
        fade->start_time = g_gameTime;
        fade->start_alpha = (fade->argb >> 24) & 0xff;
    }

    /* The elapsed time is unsigned; a negative signed value is corrected by 2^32 after the float conversion. */
    elapsed = g_gameTime - fade->start_time;
    elapsed_f = (f32)(s32)elapsed;
    if ((s32)elapsed < 0) {
        elapsed_f = elapsed_f + 4294967296.0f;
    }

    alpha = sh4_ftrc(fade->rate * elapsed_f);
    if (alpha > FADE_MAX_ALPHA) {
        alpha = FADE_MAX_ALPHA;
    }
    fade->argb = ((u32)(alpha & 0xff) << 24) | (fade->argb & 0x00ffffffu);

    Fade_Draw(fade);

    if (((fade->argb >> 24) & 0xff) != FADE_MAX_ALPHA) {
        return 0;
    }
    fade->flags = FADE_OUT_DONE;
    return 1;
}
