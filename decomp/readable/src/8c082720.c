#include "game.h"

/* acos(x) = pi/2 - asin(x): Lib_ComputeAsin computes the asin part, the constant comes from the literal pool. */
f32 acosf(f32 x)
{
    const f32 *pool = (const f32 *)((const u8 *)g_strImageDecodeNoName + 0x80);
    f32 asin_value = Lib_ComputeAsin(x);
    f32 half_pi = *pool;

    return half_pi - asin_value;
}
