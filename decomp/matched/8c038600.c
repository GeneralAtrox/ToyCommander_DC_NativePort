#include "tc_rt.h"

u32 fn_8c038600(u32 param_1, u32 param_2, u32 param_3)
{
    f32 fr8;
    f32 fr7;
    f32 fr9;
    f32 fr6;
    f32 fr5;
    f32 fr4;
    u32 r7;

    fr8 = rdf32(param_2);
    r7 = param_1;
    fr7 = rdf32(param_3);
    r7 = r7 + 0x8;
    fr9 = rdf32(param_2 + 0x4);
    fr6 = rdf32(param_3 + 0x4);
    fr8 = fr8 - fr7;
    fr5 = rdf32(param_2 + 0x8);
    fr4 = rdf32(param_3 + 0x8);
    fr9 = fr9 - fr6;
    fr5 = fr5 - fr4;
    wrf32(r7, fr5);
    r7 = r7 - 0x4;
    wrf32(r7, fr9);
    wrf32(param_1, fr8);
    return param_1;
}
