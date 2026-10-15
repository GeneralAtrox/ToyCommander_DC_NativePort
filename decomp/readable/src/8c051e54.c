#include "game.h"

/* Sets up a fade of the colour argb over duration ms (0 = FADE_DEFAULT_DURATION). The fade's rate is the alpha
 * change per ms. A duration with the top bit set is read as a negative number and corrected by 2^32 for the rate. */
void Fade_Init(Fade *fade, u32 argb, u32 duration, f32 depth)
{
    f32 span;

    fade->argb = argb;
    fade->depth = depth;
    fade->start_alpha = argb >> 24;

    if (duration == 0) {
        duration = FADE_DEFAULT_DURATION;
    }
    fade->duration = duration;

    span = (f32)(s32)duration;
    if ((s32)duration < 0) {
        span = span + 4294967296.0f;
    }
    fade->rate = (f32)FADE_MAX_ALPHA / span;
}
