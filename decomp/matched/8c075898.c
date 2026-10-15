#include "tc_rt.h"

void fn_8c075898(u32 param_r4, u32 param_r5, u32 param_r6)
{
    u32 r4 = param_r4;
    u32 r5 = param_r5;
    u32 r6 = param_r6;
    u32 r14 = sh4_r(14);
    u32 r3;
    u32 r0;
    f32 fpul_fr4;
    f32 fr0;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fr8;
    f32 fr9;
    f32 fr10;
    f32 fr11;

    fpul_fr4 = sh4_fr(4);
    r14 = r14 + 0x100;
    fr6 = 0.0f;
    fr0 = rdf32(0x8c0fc3b0);
    fr7 = 0.0f;
    r3 = r14;
    fr1 = rdf32(r5);
    r5 = r5 + 4;
    r0 = 0xf0000000;
    fr2 = rdf32(r5);
    r5 = r5 + 4;
    fr3 = rdf32(r5);
    r5 = r5 + 4;

    sh4_fschg();

    fr8 = rdf32(r6);
    fr9 = rdf32(r6 + 4);
    r6 = r6 + 8;
    fr10 = rdf32(r6);
    fr11 = rdf32(r6 + 4);

    r3 = r3 - 8;
    wrf32(r3, fr6);
    wrf32(r3 + 4, fr7);
    r3 = r3 - 8;
    wrf32(r3, fr6);
    wrf32(r3 + 4, fr7);
    r3 = r3 - 8;
    wrf32(r3, fr2);
    wrf32(r3 + 4, fr3);
    r3 = r3 - 8;
    wrf32(r3, fr0);
    wrf32(r3 + 4, fr1);

    fr0 = rdf32(r4);
    fr1 = rdf32(r4 + 4);
    r4 = r4 + 8;
    fr2 = rdf32(r4);
    fr3 = rdf32(r4 + 4);
    r4 = r4 + 8;
    r3 = r3 - 8;
    fr4 = rdf32(r4);
    fr5 = rdf32(r4 + 4);
    r4 = r4 + 8;
    fr6 = rdf32(r4);
    fr7 = rdf32(r4 + 4);

    r3 = r3 - 8;
    wrf32(r3, fr10);
    wrf32(r3 + 4, fr11);

    sh4_fschg();

    r3 = r3 - 4;
    wrf32(r3, fpul_fr4);
    r3 = r3 - 4;
    wrf32(r3, fr7);
    r3 = r3 - 4;
    wrf32(r3, fr6);
    r3 = r3 - 4;
    wr32(r3, r0);

    r0 = 0xe0000000;
    r3 = r3 - 0x20;
    r3 = r3 - 8;
    r3 = r3 - 4;
    wrf32(r3, fr9);
    r3 = r3 - 8;
    r3 = r3 - 4;
    wrf32(r3, fr5);
    r3 = r3 - 4;
    wrf32(r3, fr4);
    r3 = r3 - 4;
    wr32(r3, r0);

    r3 = r3 - 0x20;
    r3 = r3 - 8;
    r3 = r3 - 4;
    wrf32(r3, fr11);
    r3 = r3 - 4;
    wrf32(r3, fr8);
    r3 = r3 - 4;
    r3 = r3 - 4;
    wrf32(r3, fr3);
    r3 = r3 - 4;
    wrf32(r3, fr2);
    r3 = r3 - 4;
    wr32(r3, r0);

    r3 = r3 - 0x20;
    r3 = r3 - 8;
    r3 = r3 - 4;
    wrf32(r3, fr9);
    r3 = r3 - 8;
    r3 = r3 - 4;
    wrf32(r3, fr1);
    r3 = r3 - 4;
    wrf32(r3, fr0);
    r3 = r3 - 4;
    wr32(r3, r0);

    sh4_set_r(14, r14);
    sh4_set_fr(0, fr0);
    sh4_set_fr(1, fr1);
    sh4_set_fr(2, fr2);
    sh4_set_fr(3, fr3);
    sh4_set_fr(4, fr4);
    sh4_set_fr(5, fr5);
    sh4_set_fr(6, fr6);
    sh4_set_fr(7, fr7);
    sh4_set_fr(8, fr8);
    sh4_set_fr(9, fr9);
    sh4_set_fr(10, fr10);
    sh4_set_fr(11, fr11);
}
