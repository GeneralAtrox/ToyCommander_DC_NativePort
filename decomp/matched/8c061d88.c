#include "tc_rt.h"

/* fabs only touches the sign bit: a denormal stays a denormal, -0.0 becomes +0.0 */
static f32 fabs_bits(f32 x)
{
    union {
        f32 f;
        u32 u;
    } t;

    t.f = x;
    t.u &= 0x7fffffffu;
    return t.f;
}

void fn_8c061d88(void)
{
    sh4_frchg();
    sh4_set_fr(0, fabs_bits(sh4_fr(0)));
    sh4_set_fr(1, fabs_bits(sh4_fr(1)));
    sh4_set_fr(2, fabs_bits(sh4_fr(2)));
    sh4_set_fr(3, fabs_bits(sh4_fr(3)));
    sh4_set_fr(4, fabs_bits(sh4_fr(4)));
    sh4_set_fr(5, fabs_bits(sh4_fr(5)));
    sh4_set_fr(6, fabs_bits(sh4_fr(6)));
    sh4_set_fr(7, fabs_bits(sh4_fr(7)));
    sh4_set_fr(8, fabs_bits(sh4_fr(8)));
    sh4_set_fr(9, fabs_bits(sh4_fr(9)));
    sh4_set_fr(10, fabs_bits(sh4_fr(10)));
    sh4_set_fr(11, fabs_bits(sh4_fr(11)));
    sh4_set_fr(12, fabs_bits(sh4_fr(12)));
    sh4_set_fr(13, fabs_bits(sh4_fr(13)));
    sh4_set_fr(14, fabs_bits(sh4_fr(14)));
    sh4_set_fr(15, fabs_bits(sh4_fr(15)));
    sh4_frchg();
}
