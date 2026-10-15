#include "game.h"

/* Arccosine of x as a 16-bit angle: radians * 65536 / (2 * pi). The literal is the exact float the original stored. */
s32 Math_AcosAngle(f32 x)
{
    f32 radians;
    f32 units;

    radians = Math_Acos(x);
    units = radians * 10430.3779296875f;
    return sh4_ftrc(units);
}
