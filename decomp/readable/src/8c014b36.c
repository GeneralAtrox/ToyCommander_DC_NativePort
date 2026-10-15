#include "game.h"

/* Takes whole units out of the meter's fractional accumulator: once the accumulator reaches
 * 1000 (in either direction), the whole part is returned and the remainder stays in accum. */
s32 MeterAnim_TakeWhole(MeterAnim *m)
{
    ShcDivResult division = {0, 0};

    if (Math_AbsInt(m->accum) < 1000) {
        return 0;
    }
    Shc_Div(m->accum, 1000, 0, 0, &division);
    m->accum = division.rem;
    return division.quot;
}
