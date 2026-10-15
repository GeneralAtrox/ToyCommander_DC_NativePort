#include "tc_rt.h"

u32 fn_8c014cd8(u32 param_1, u32 param_2, u32 param_3)
{
    f32 fr7;
    f32 fr6;
    f32 fr5;
    f32 fr4;
    u32 r7;

    fr7 = rdf32(param_2);
    fr6 = rdf32(param_3);
    r7 = param_1;
    r7 = r7 + 4;
    fr5 = rdf32(param_2 + 4);
    fr4 = rdf32(param_3 + 4);
    fr7 = fr7 - fr6;
    fr5 = fr5 - fr4;
    wrf32(param_1, fr7);
    wrf32(r7, fr5);
    return param_1;
}
