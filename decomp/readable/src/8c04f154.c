#include "game.h"

/* Linear interpolation from `from` towards `to`, by elapsed / total.
   Returns `from` when total is not positive. The test is written as !(total > 0)
   so that NaN also takes that early return. */
f32 Math_LerpRatio(f32 from, f32 to, f32 total, f32 elapsed)
{
    f32 span;

    if (!(total > 0.0f)) {
        return from;
    }

    span = to - from;
    span = span * elapsed;
    span = span / total;
    return span + from;
}
