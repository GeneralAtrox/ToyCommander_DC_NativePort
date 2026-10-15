#include "tc_rt.h"

u32 fn_8c014cf0(u32 param_1, u32 param_2, u32 param_3)
{
    f32 fr8;
    f32 fr6;
    f32 fr5;
    f32 fr4;
    f32 fr3;
    f32 fr2;
    f32 fr0;
    f32 fr7;

    fr8 = rdf32(param_2);
    fr6 = rdf32(param_3);
    fr5 = rdf32(param_2 + 4);
    fr3 = fr8;
    fr3 = fr3 * fr6;
    fr2 = fr5;
    fr5 = fr5 * fr6;
    fr4 = rdf32(param_3 + 4);
    fr2 = fr2 * fr4;
    fr0 = fr4;
    fr5 = fr5 + fr0 * fr8;
    fr7 = fr3;
    fr7 = fr7 - fr2;
    fr4 = fr5;
    wrf32(param_1, fr7);
    wrf32(param_1 + 4, fr4);
    return param_1;
}
