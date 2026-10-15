#include "tc_rt.h"

/* fabs: clear the sign bit (bit exact, also for -0.0 and NaN). */
static f32 abs_f32(f32 x)
{
    union {
        f32 f;
        u32 u;
    } v;

    v.f = x;
    v.u &= 0x7fffffffu;
    return v.f;
}

f32 fn_8c0636b0(void)
{
    f32 fr3;
    f32 fr0;
    f32 fr2;

    fr3 = sh4_fr(13);
    fr0 = sh4_fr(14);
    fr3 = abs_f32(fr3);
    fr0 = abs_f32(fr0);
    fr0 = fr0 + fr3;
    fr2 = sh4_fr(12);
    fr2 = abs_f32(fr2);
    fr0 = fr0 + fr2;
    return fr0;
}
