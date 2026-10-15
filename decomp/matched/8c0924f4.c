#include "tc_rt.h"

u32 fn_8c0924f4(u32 param_1, u32 param_2, u32 param_3)
{
    f32 fr8;
    f32 fr7;
    f32 fr9;
    f32 fr6;
    f32 fr5;
    f32 fr4;
    u32 r7;

    r7 = param_1 + 8;

    /* all loads come before any store, as in the original */
    fr8 = rdf32(param_2);
    fr7 = rdf32(param_3);
    fr9 = rdf32(param_2 + 4);
    fr6 = rdf32(param_3 + 4);
    fr5 = rdf32(param_2 + 8);
    fr4 = rdf32(param_3 + 8);

    fr8 = fr8 - fr7;
    fr9 = fr9 - fr6;
    fr5 = fr5 - fr4;

    wrf32(r7, fr5);
    wrf32(r7 - 4, fr9);
    wrf32(param_1, fr8);

    return param_1;
}
