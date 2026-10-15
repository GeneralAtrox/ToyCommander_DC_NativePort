#include "tc_rt.h"

u32 fn_8c063aec(u32 param_r4, u32 param_r5, f32 param_fr4)
{
    u32 r6;
    f32 fr8;
    f32 fr6;
    f32 fr7;
    f32 fr5;
    f32 fr3;

    r6 = param_r5;
    fr8 = param_fr4;
    fr6 = rdf32(r6);
    r6 += 4;
    fr6 = fr6 * fr8;
    fr7 = rdf32(r6);
    r6 += 4;
    fr5 = rdf32(r6);
    fr7 = fr7 * fr8;
    fr5 = fr5 * fr8;
    wrf32(param_r4 + 8, fr5);
    wrf32(param_r4 + 4, fr7);
    wrf32(param_r4, fr6);
    fr3 = rdf32(param_r5 + 12);
    fr3 = fr3 * param_fr4;
    wrf32(param_r4 + 12, fr3);
    return param_r4;
}
