#include "game.h"

/* Absolute value by clearing the sign bit, so -0.0 and NaN are kept bit-exact. */
static f32 abs_f32(f32 value)
{
    union {
        f32 f;
        u32 u;
    } bits;

    bits.f = value;
    bits.u &= 0x7fffffffu;
    return bits.f;
}

/* Sum of the absolute values of the three working vector components fr12..fr14. */
f32 VecAcc_SumAbs(void)
{
    f32 z;
    f32 sum;
    f32 x;

    z = sh4_fr(13);
    sum = sh4_fr(14);
    z = abs_f32(z);
    sum = abs_f32(sum);
    sum = sum + z;
    x = sh4_fr(12);
    x = abs_f32(x);
    sum = sum + x;
    return sum;
}
