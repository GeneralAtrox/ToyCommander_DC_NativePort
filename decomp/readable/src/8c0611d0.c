#include "game.h"

/* Tangent of an angle: sine divided by cosine, both from the SH-4 fsca unit. */
f32 Math_Tan(u32 angle)
{
    f32 sin_value = 0.0f;
    f32 cos_value = 0.0f;

    sh4_fsca(angle, &sin_value, &cos_value);
    return sin_value / cos_value;
}
