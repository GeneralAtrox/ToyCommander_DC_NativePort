#include "game.h"

/* Sine of a fixed-point angle via the SH4 FSCA instruction; cosine is discarded. */
f32 Math_Sin(s32 angle)
{
    f32 sin_value;
    f32 cos_value;

    sh4_fsca((u32)angle, &sin_value, &cos_value);
    (void)cos_value;
    return sin_value;
}
