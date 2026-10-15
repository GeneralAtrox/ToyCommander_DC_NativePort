#include "tc_rt.h"

/* Reinterpret the raw bits of fr4 as a float, so fmov.s stores exactly those bytes. */
static f32 fr4_from_bits(u32 bits)
{
    union {
        u32 u;
        f32 f;
    } c;
    c.u = bits;
    return c.f;
}

u32 fn_8c0447d0(u32 param_1, u32 param_2)
{
    f32 fr4 = fr4_from_bits(param_1);
    u32 r5 = param_2 + 8;

    wrf32(param_2, fr4);
    wrf32(r5, fr4);
    r5 -= 4;
    wrf32(r5, fr4);

    return param_2;
}
