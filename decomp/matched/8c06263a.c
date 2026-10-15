#include "tc_rt.h"

u32 fn_8c06263a(u32 param_r4, u32 param_r5, f32 param_fr4)
{
    f32 s = param_fr4;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;

    fr6 = rdf32(param_r5);
    fr7 = rdf32(param_r5 + 0x4);
    fr6 = fr6 * s;
    fr5 = rdf32(param_r5 + 0x8);
    fr7 = fr7 * s;
    fr5 = fr5 * s;
    wrf32(param_r4 + 0x8, fr5);
    wrf32(param_r4 + 0x4, fr7);
    wrf32(param_r4, fr6);

    fr7 = rdf32(param_r5 + 0xc);
    fr6 = rdf32(param_r5 + 0x10);
    fr5 = rdf32(param_r5 + 0x14);
    fr7 = fr7 * s;
    fr6 = fr6 * s;
    fr5 = fr5 * s;
    wrf32(param_r4 + 0x14, fr5);
    wrf32(param_r4 + 0x10, fr6);
    wrf32(param_r4 + 0xc, fr7);

    fr6 = rdf32(param_r5 + 0x18);
    fr5 = rdf32(param_r5 + 0x1c);
    fr4 = rdf32(param_r5 + 0x20);
    fr6 = fr6 * s;
    fr5 = fr5 * s;
    fr4 = fr4 * s;
    wrf32(param_r4 + 0x20, fr4);
    wrf32(param_r4 + 0x1c, fr5);
    wrf32(param_r4 + 0x18, fr6);

    return param_r4;
}
