#include "tc_rt.h"

void fn_8c061344(u32 param_1, u32 param_2)
{
    f32 fv[4];
    f32 fr0;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 fr5;
    int t;

    fr0 = rdf32(param_2);
    fr1 = rdf32(param_2 + 4u);
    fr2 = rdf32(param_2 + 8u);
    fr3 = 0.0f;
    fv[0] = fr0;
    fv[1] = fr1;
    fv[2] = fr2;
    fv[3] = fr3;
    fr3 = sh4_fipr(fv, fv);
    fr5 = rdf32(0x8c061374u);
    t = (fr3 > fr5);
    fr3 = sh4_fsrra(fr3);
    if (t) {
        fr0 = fr0 * fr3;
        fr1 = fr1 * fr3;
        fr2 = fr2 * fr3;
        wrf32(param_1, fr0);
        wrf32(param_1 + 4u, fr1);
        wrf32(param_1 + 8u, fr2);
    } else {
        wrf32(param_1, 0.0f);
        wrf32(param_1 + 4u, 0.0f);
        wrf32(param_1 + 8u, fr5);
    }
}
