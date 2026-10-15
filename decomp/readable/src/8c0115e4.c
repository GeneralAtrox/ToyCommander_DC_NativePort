#include "game.h"

/* Angle of a 2D vector in 16-bit units (65536 per turn). Math_Atan2 takes (y, x), so v->x is passed first. */
s32 Math_Vec2ToAngle(const Vec2 *v)
{
    f32 radians;
    f32 units;

    /* 10430.378 = 65536 / (2 * pi): radians to angle units */
    radians = Math_Atan2(v->x, v->y);
    units = radians * 10430.378f;

    /* sh4_ftrc, not a C cast: it saturates and maps NaN the way the SH-4 FPU does */
    return sh4_ftrc(units);
}
