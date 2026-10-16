#include "tc_rt.h"

void fn_8c074e08(s32 param_r4, u32 param_r5, u32 param_r6, f32 param_fr4)
{
    u32 a = param_r5;
    u32 b = param_r6;
    u32 dst = (u32)param_r4 + 0x14u;
    f32 fr0 = param_fr4;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fr8;
    f32 fr9;

    fr8 = rdf32(a);
    fr6 = rdf32(b);
    fr9 = rdf32(a + 4u);
    fr7 = rdf32(b + 4u);
    fr5 = rdf32(a + 8u);
    fr4 = rdf32(b + 8u);

    fr6 = fr6 - fr8;
    fr7 = fr7 - fr9;
    fr4 = fr4 - fr5;

    fr8 = fr8 + fr0 * fr6;
    fr9 = fr9 + fr0 * fr7;
    fr5 = fr5 + fr0 * fr4;

    wrf32(dst + 8u, fr5);
    wrf32(dst + 4u, fr9);
    wrf32(dst, fr8);
}
