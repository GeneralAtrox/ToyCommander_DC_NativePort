#include "tc_rt.h"

u32 fn_8c063ac4(u32 param_1, u32 param_2)
{
    u32 r6 = param_2;
    f32 fr6;
    f32 fr5;
    f32 fr4;
    f32 fr3;

    fr6 = rdf32(r6);
    r6 += 4;
    fr5 = rdf32(r6);
    r6 += 4;
    fr6 = -fr6;
    fr5 = -fr5;
    fr4 = rdf32(r6);
    fr4 = -fr4;
    wrf32(param_1 + 8, fr4);
    wrf32(param_1 + 4, fr5);
    wrf32(param_1, fr6);
    fr3 = rdf32(param_2 + 12);
    fr3 = -fr3;
    wrf32(param_1 + 12, fr3);
    return param_1;
}
