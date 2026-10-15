#include "tc_rt.h"

/* fabs: clear the sign bit, so -0.0 and NaN payloads match the SH-4 fabs exactly. */
static f32 abs_f32(f32 x)
{
    union {
        f32 f;
        u32 u;
    } v;
    v.f = x;
    v.u &= 0x7fffffffu;
    return v.f;
}

u32 fn_8c062b70(u32 param_1, u32 param_2)
{
    u32 r1 = param_1;
    u32 r8 = param_2 + 0x18;
    u32 r9 = param_1 + 0x18;
    u32 r10 = param_1 + 0xc;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;

    fr4 = rdf32(param_2);
    fr5 = rdf32(param_2 + 4);
    fr4 = abs_f32(fr4);
    fr7 = rdf32(param_2 + 8);
    fr6 = fr4;
    fr7 = abs_f32(fr7);
    fr4 = fr7;
    wrf32(param_1 + 8, fr4);
    fr5 = abs_f32(fr5);
    wrf32(param_1 + 4, fr5);
    wrf32(r1, fr6);

    fr4 = rdf32(param_2 + 12);
    fr5 = rdf32(param_2 + 16);
    fr4 = abs_f32(fr4);
    fr6 = rdf32(param_2 + 20);
    fr7 = fr4;
    fr6 = abs_f32(fr6);
    fr4 = fr6;
    wrf32(param_1 + 20, fr4);
    fr5 = abs_f32(fr5);
    wrf32(param_1 + 16, fr5);
    wrf32(r10, fr7);

    fr4 = rdf32(r8);
    fr5 = rdf32(r8 + 4);
    fr4 = abs_f32(fr4);
    fr7 = rdf32(r8 + 8);
    fr6 = fr4;
    fr7 = abs_f32(fr7);
    fr4 = fr7;
    wrf32(param_1 + 32, fr4);
    fr5 = abs_f32(fr5);
    wrf32(param_1 + 28, fr5);
    wrf32(r9, fr6);

    return r1;
}
