#include "tc_rt.h"

void fn_8c062268(u32 param_1, u32 param_2, s32 param_3)
{
    u32 r0;
    u32 r1;
    s32 r6;
    f32 fr0;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 v[4];

    r6 = param_3;
    fr3 = 0.0f;
    fr7 = 0.0f;
    if (r6 == 0) {
        return;
    }
    r0 = rd32(param_1);
    r1 = rd32(param_2);
    fr2 = rdf32(r1);
    r1 += 4;
    fr1 = rdf32(r1);
    r1 += 4;
    r0 += 12;
    fr0 = rdf32(r1);
    r1 += 4;
    r6 -= 1;
    v[0] = fr0;
    v[1] = fr1;
    v[2] = fr2;
    v[3] = fr3;
    sh4_ftrv(v);
    fr0 = v[0];
    fr1 = v[1];
    fr2 = v[2];
    fr3 = v[3];
    if (r6 != 0) {
        goto LAB_a0;
    }
    r0 -= 4;
    wrf32(r0, fr0);
    r0 -= 4;
    wrf32(r0, fr1);
    r0 -= 4;
    wrf32(r0, fr2);
    goto LAB_c6;

LAB_a0:
    fr6 = rdf32(r1);
    r1 += 4;
    fr5 = rdf32(r1);
    r1 += 4;
    fr4 = rdf32(r1);
    r1 += 4;
    v[0] = fr4;
    v[1] = fr5;
    v[2] = fr6;
    v[3] = fr7;
    sh4_ftrv(v);
    fr4 = v[0];
    fr5 = v[1];
    fr6 = v[2];
    fr7 = v[3];
    r0 -= 4;
    wrf32(r0, fr0);
    r0 -= 4;
    wrf32(r0, fr1);
    r0 -= 4;
    wrf32(r0, fr2);
    r6 -= 1;
    r0 += 24;
    if (r6 != 0) {
        goto LAB_288;
    }
    r0 -= 4;
    wrf32(r0, fr4);
    r0 -= 4;
    wrf32(r0, fr5);
    r0 -= 4;
    wrf32(r0, fr6);
    goto LAB_c6;

LAB_288:
    fr2 = rdf32(r1);
    r1 += 4;
    fr1 = rdf32(r1);
    r1 += 4;
    fr0 = rdf32(r1);
    r1 += 4;
    v[0] = fr0;
    v[1] = fr1;
    v[2] = fr2;
    v[3] = fr3;
    sh4_ftrv(v);
    fr0 = v[0];
    fr1 = v[1];
    fr2 = v[2];
    fr3 = v[3];
    r0 -= 4;
    wrf32(r0, fr4);
    r0 -= 4;
    wrf32(r0, fr5);
    r0 -= 4;
    wrf32(r0, fr6);
    r6 -= 1;
    r0 += 24;
    if (r6 != 0) {
        goto LAB_a0;
    }
    r0 -= 4;
    wrf32(r0, fr0);
    r0 -= 4;
    wrf32(r0, fr1);
    r0 -= 4;
    wrf32(r0, fr2);

LAB_c6:
    r0 += 12;
    wr32(param_2, r1);
    wr32(param_1, r0);
}
