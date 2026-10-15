#include "tc_rt.h"

u32 fn_8c033ecc(u32 param_r4, u32 param_r5, f32 param_fr4)
{
    u32 r5 = param_r5;
    u32 r6;
    f32 fr5;
    f32 fr6;
    f32 fr7;

    fr6 = rdf32(r5);
    r5 = r5 + 4;
    r6 = param_r4;
    r6 = r6 + 8;
    fr7 = rdf32(r5);
    r5 = r5 + 4;
    fr6 = fr6 * param_fr4;
    fr5 = rdf32(r5);
    fr7 = fr7 * param_fr4;
    fr5 = fr5 * param_fr4;
    wrf32(r6, fr5);
    r6 = r6 - 4;
    wrf32(r6, fr7);
    wrf32(param_r4, fr6);
    return param_r4;
}
