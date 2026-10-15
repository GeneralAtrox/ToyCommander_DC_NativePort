#include "tc_rt.h"

f32 fn_8c061238(s32 param_r4)
{
    u32 base = (u32)param_r4;
    f32 fr4 = rdf32(base);
    f32 fr5 = rdf32(base + 4);
    f32 fr6 = rdf32(base + 8);
    f32 fr12 = sh4_fr(12);
    f32 fr13 = sh4_fr(13);
    f32 fr14 = sh4_fr(14);
    f32 fr0;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 n12;
    f32 n5;

    fr0 = fr14 * fr6;
    fr1 = fr12 * fr5;
    fr2 = fr12 * fr4;
    n12 = fr13 * fr4;
    fr3 = fr13 * fr6;
    n5 = fr5 * fr14;

    fr13 = fr0 - fr2;
    fr14 = fr1 - fr3;
    fr12 = n12 - n5;

    sh4_set_fr(12, fr12);
    sh4_set_fr(13, fr13);
    sh4_set_fr(14, fr14);

    return fr0;
}
