#include "game.h"

/* The sign bit of a float, read from its bits so that -0.0 and signed NaNs count as negative. */
static u32 f32_sign_bit(f32 v)
{
    union { u32 u; f32 f; } bits;
    bits.f = v;
    return bits.u & 0x80000000u;
}

/* atan(y / x) placed in the quadrant given by the signs of x and y. */
f32 atan2f(f32 y, f32 x)
{
    const u8 *table = (const u8 *)g_strImageDecodeNoName;
    f32 angle = Lib_MathAtan(y / x);
    f32 offset;

    if (f32_sign_bit(x) == 0)
    {
        return angle;
    }
    if (f32_sign_bit(y) != 0)
    {
        offset = *(const f32 *)(table + 0xa8);
    }
    else
    {
        offset = *(const f32 *)(table + 0x78);
    }
    return offset + angle;
}
