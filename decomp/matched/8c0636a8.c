#include "tc_rt.h"

static f32 fabs_bits(f32 x)
{
    union {
        f32 f;
        u32 u;
    } v;
    v.f = x;
    v.u &= 0x7fffffffu;
    return v.f;
}

void fn_8c0636a8(void)
{
    sh4_set_fr(13, fabs_bits(sh4_fr(13)));
    sh4_set_fr(14, fabs_bits(sh4_fr(14)));
    sh4_set_fr(12, fabs_bits(sh4_fr(12)));
}
