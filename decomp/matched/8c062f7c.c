#include "tc_rt.h"

u32 fn_8c062f7c(u32 param_1, u32 param_2)
{
    f32 a0 = rdf32(param_2 + 0x0);
    f32 a1 = rdf32(param_2 + 0x4);
    f32 a2 = rdf32(param_2 + 0x8);
    f32 a3 = rdf32(param_2 + 0xc);
    f32 a4 = rdf32(param_2 + 0x10);
    f32 a5 = rdf32(param_2 + 0x14);
    f32 a6 = rdf32(param_2 + 0x18);
    f32 a7 = rdf32(param_2 + 0x1c);
    f32 a8 = rdf32(param_2 + 0x20);

    f32 m0 = a4 * a8;
    f32 m1 = a5 * a7;
    f32 o0 = m0 - m1;

    f32 m2 = a2 * a7;
    f32 m3 = a1 * a8;
    f32 o1 = m2 - m3;

    f32 m4 = a1 * a5;
    f32 m5 = a2 * a4;
    f32 o2 = m4 - m5;

    f32 m6 = a5 * a6;
    f32 m7 = a3 * a8;
    f32 o3 = m6 - m7;

    f32 m8 = a0 * a8;
    f32 m9 = a6 * a2;
    f32 o4 = m8 - m9;

    f32 m10 = a2 * a3;
    f32 m11 = a0 * a5;
    f32 o5 = m10 - m11;

    f32 m12 = a3 * a7;
    f32 m13 = a4 * a6;
    f32 o6 = m12 - m13;

    f32 m14 = a1 * a6;
    f32 m15 = a0 * a7;
    f32 o7 = m14 - m15;

    f32 m16 = a0 * a4;
    f32 m17 = a1 * a3;
    f32 o8 = m16 - m17;

    wrf32(param_1 + 0x0, o0);
    wrf32(param_1 + 0x4, o1);
    wrf32(param_1 + 0x8, o2);
    wrf32(param_1 + 0xc, o3);
    wrf32(param_1 + 0x10, o4);
    wrf32(param_1 + 0x14, o5);
    wrf32(param_1 + 0x18, o6);
    wrf32(param_1 + 0x1c, o7);
    wrf32(param_1 + 0x20, o8);

    return param_1;
}
