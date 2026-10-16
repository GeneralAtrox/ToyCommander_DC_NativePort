/* BROKEN CONTROL: the high word of the product is converted instead of the low word (r0). */
#include "game.h"

f32 fn_8c01bfe6(u32 param_r4)
{
    u32 count = fn_8c01ca2c(param_r4);
    u32 seed;
    u64 product;

    if (count == 0u) {
        return 0.0f;
    }
    seed = fn_8c068220();
    product = fn_8c067dc0(count, seed);
    return (f32)(s32)(u32)(product >> 32);
}
