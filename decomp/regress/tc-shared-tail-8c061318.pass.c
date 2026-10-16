#include "tc_rt.h"

void fn_8c061318(u32 param_1, u32 param_2)
{
    f32 fr0;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fv0[4];
    int t;
    u32 r1;

    fr0 = rdf32(param_2);
    fr1 = rdf32(param_2 + 4);
    fr2 = rdf32(param_2 + 8);
    fr3 = 0.0f;
    fv0[0] = fr0;
    fv0[1] = fr1;
    fv0[2] = fr2;
    fv0[3] = fr3;
    fr3 = sh4_fipr(fv0, fv0);
    fr5 = rdf32(0x8c061374);
    fr4 = fr3;
    t = (fr4 > fr5) ? 1 : 0;
    fr3 = sh4_fsrra(fr3);
    r1 = param_1 + 8;
    fr4 = 0.0f;
    if (t) {
        fr0 = fr0 * fr3;
        fr1 = fr1 * fr3;
        fr2 = fr2 * fr3;
        wrf32(param_1, fr0);
        wrf32(param_1 + 4, fr1);
        wrf32(r1, fr2);
    } else {
        wrf32(param_1, fr4);
        wrf32(param_1 + 4, fr4);
        wrf32(r1, fr4);
    }
}
