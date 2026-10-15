#include "tc_rt.h"

u32 fn_8c01282a(u32 param_r4, u32 param_r5, u32 param_r6, f32 param_fr4)
{
    f32 fr0;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fr8;
    f32 fr9;
    f32 fr10;

    fr9 = rdf32(param_r5);
    fr7 = rdf32(param_r6);
    fr10 = rdf32(param_r5 + 4);
    fr8 = rdf32(param_r6 + 4);
    fr7 = fr7 - fr9;
    fr6 = rdf32(param_r5 + 8);
    fr5 = rdf32(param_r6 + 8);
    fr8 = fr8 - fr10;
    fr0 = param_fr4;
    fr5 = fr5 - fr6;
    fr9 = fr0 * fr7 + fr9;
    fr10 = fr0 * fr8 + fr10;
    fr6 = fr0 * fr5 + fr6;
    wrf32(param_r4 + 8, fr6);
    wrf32(param_r4 + 4, fr10);
    wrf32(param_r4, fr9);
    return param_r4;
}
