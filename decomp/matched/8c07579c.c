#include "tc_rt.h"

void fn_8c07579c(s32 param_1, u32 param_2)
{
    u32 r14_new;
    u32 r4;
    u32 r5;
    u32 r6;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;

    r14_new = sh4_r(14) + 0x20u;
    r6 = r14_new;

    r4 = (u32)param_1 + 4u;
    r5 = param_2;

    /* SZ=0 loads */
    fr5 = rdf32(r5);
    sh4_set_fr(5, fr5);
    r5 += 4u;
    fr6 = rdf32(r5);
    sh4_set_fr(6, fr6);
    r5 += 4u;
    fr7 = rdf32(r5);
    sh4_set_fr(7, fr7);
    r5 += 4u;
    fr4 = rdf32(r5);
    sh4_set_fr(4, fr4);

    fr1 = rdf32(r4);
    sh4_set_fr(1, fr1);
    r4 += 4u;
    fr2 = rdf32(r4);
    sh4_set_fr(2, fr2);
    r4 += 4u;
    fr3 = rdf32(r4);
    sh4_set_fr(3, fr3);

    sh4_fschg();

    /* SZ=1: pair stores, pre-decrement by 8 */
    r6 -= 8u;
    wrf32(r6, fr6);
    wrf32(r6 + 4u, fr7);

    r6 -= 8u;
    wrf32(r6, fr4);
    wrf32(r6 + 4u, fr5);

    r6 -= 8u;
    wrf32(r6, fr2);
    wrf32(r6 + 4u, fr3);

    sh4_fschg();

    /* SZ=0 */
    r6 -= 4u;
    wrf32(r6, fr1);

    r6 -= 4u;
    wr32(r6, 0xe0000000u);

    sh4_set_r(14, r14_new);
}
