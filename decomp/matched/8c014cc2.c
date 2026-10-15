#include "tc_rt.h"

u32 fn_8c014cc2(u32 param_1, u32 param_2)
{
    f32 fr7;
    f32 fr6;
    f32 fr4;
    f32 fr5;

    fr7 = rdf32(param_2);
    fr6 = rdf32(param_1);
    fr4 = rdf32(param_2 + 4);
    fr5 = rdf32(param_1 + 4);
    fr6 = fr6 + fr7;
    fr5 = fr5 + fr4;
    wrf32(param_1, fr6);
    wrf32(param_1 + 4, fr5);
    return param_1;
}
