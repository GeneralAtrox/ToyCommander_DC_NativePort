#include "game.h"

/* Interpolates from 'from' towards 'to' by elapsed / total. Returns 'from' when
   total or elapsed is not positive, and 'to' once elapsed reaches total. */
f32 Math_LerpProgress(f32 from, f32 to, f32 total, f32 elapsed)
{
    f32 range;

    if (!(total > 0.0f)) {
        return from;
    }
    if (!(elapsed > 0.0f)) {
        return from;
    }
    if (!(total > elapsed)) {
        return to;
    }

    range = to - from;
    range = range * elapsed;
    range = range / total;
    return range + from;
}
