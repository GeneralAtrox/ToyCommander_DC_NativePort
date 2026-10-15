#include "tc_rt.h"

u32 fn_8c042304(u32 param_1, u32 param_2, u32 param_3)
{
    u32 r5;
    u32 r6;
    u32 r7;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fr8;
    f32 fr9;

    r5 = param_2;
    r6 = param_3;

    fr8 = rdf32(r5);
    r5 += 4;
    fr7 = rdf32(r6);
    r6 += 4;
    r7 = param_1 + 8;
    fr9 = rdf32(r5);
    r5 += 4;
    fr6 = rdf32(r6);
    r6 += 4;
    fr8 = fr8 + fr7;
    fr5 = rdf32(r5);
    fr4 = rdf32(r6);
    fr9 = fr9 + fr6;
    fr5 = fr5 + fr4;
    wrf32(r7, fr5);
    r7 -= 4;
    wrf32(r7, fr9);
    wrf32(param_1, fr8);
    return param_1;
}
