#include "game.h"

/* Takes the whole rate units out of a counter: returns 0 and leaves accum alone while |accum| is under
 * one unit, otherwise divides accum by RATE_TICKS and keeps the remainder as the new accum. */
s32 RateCounter_TakeWhole(RateCounter *rc)
{
    ShcDivResult division = {0, 0};

    if (Math_AbsInt(rc->accum) < RATE_TICKS) {
        return 0;
    }
    Shc_Div(rc->accum, RATE_TICKS, 0, 0, &division);
    rc->accum = division.rem;
    return division.quot;
}
