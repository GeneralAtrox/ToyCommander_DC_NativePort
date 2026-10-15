#include "tc_rt.h"

void fn_8c058402(u32 param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_5)
{
    u32 r1;
    u32 r2;
    u32 r3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;

    (void)param_5;

    r1 = sh4_r(14);
    fr7 = rdf32(0x8c0585a4);
    fr4 = rdf32(0x8c0585a8);
    fr5 = rdf32(0x8c0585ac);
    r1 = r1 + 0x10u;
    fr6 = 1.0f;
    r1 = r1 - 4u;
    wr32(r1, 0);
    r1 = r1 - 4u;
    wr32(r1, 0);
    r1 = r1 - 4u;
    wr32(r1, 0);
    r1 = r1 - 4u;
    wr32(r1, param_1);
    fr6 = -fr6;
    r1 = r1 + 0x50u;

    r3 = rd32(0x8c0585b0);
    r1 = r1 - 4u;
    wrf32(r1, fr4);
    r1 = r1 - 4u;
    wrf32(r1, fr7);
    r1 = r1 - 4u;
    wrf32(r1, fr5);
    r1 = r1 - 4u;
    wrf32(r1, fr4);
    r1 = r1 - 4u;
    wrf32(r1, fr4);
    r1 = r1 - 4u;
    wrf32(r1, fr5);
    r1 = r1 - 4u;
    wrf32(r1, fr6);
    r1 = r1 - 4u;
    wrf32(r1, fr4);
    r1 = r1 - 4u;
    wrf32(r1, fr5);
    r1 = r1 - 4u;
    wrf32(r1, fr6);
    r1 = r1 - 4u;
    wrf32(r1, fr7);
    r1 = r1 - 4u;
    wr32(r1, r3);

    r1 = r1 + 0x20u;
    r1 = r1 + 0x20u;
    r1 = r1 + 0x20u;
    r2 = rd32(0x8c0585b4);
    r1 = r1 + 0x20u;
    wr32(r1, r2);
    r1 = r1 + 0x20u;

    r3 = rd32(0x8cffe000);
    sh4_set_r(14, r1);
    r1 = r1 - 4u;
    wr32(r1, r3);
    r1 = r1 - 4u;
    wr32(r1, param_4);
    r1 = r1 - 4u;
    wr32(r1, param_3);
    r1 = r1 - 4u;
    wr32(r1, param_2);
}
