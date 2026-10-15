#include "tc_rt.h"

void fn_8c061c68(s32 param_r4)
{
    u32 r4 = (u32)param_r4;
    f32 fr0;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;

    fr4 = rdf32(r4);
    r4 += 4;
    fr5 = rdf32(r4);
    r4 += 4;
    fr6 = rdf32(r4);

    sh4_fschg();
    /* fmov fr13,fr0 and fmov fr15,fr2: pairs xf12,xf13 -> fr0,fr1 and xf14,xf15 -> fr2,fr3 */
    fr0 = sh4_xf(12);
    fr1 = sh4_xf(13);
    fr2 = sh4_xf(14);
    fr3 = sh4_xf(15);
    sh4_fschg();
    fr0 = fr0 - fr6;
    fr1 = fr1 - fr5;
    fr2 = fr2 - fr4;
    sh4_fschg();
    /* fmov fr0,fr13 and fmov fr2,fr15: pairs fr0,fr1 -> xf12,xf13 and fr2,fr3 -> xf14,xf15 */
    sh4_set_xf(12, fr0);
    sh4_set_xf(13, fr1);
    sh4_set_xf(14, fr2);
    sh4_set_xf(15, fr3);
    sh4_fschg();

    sh4_set_fr(0, fr0);
    sh4_set_fr(1, fr1);
    sh4_set_fr(2, fr2);
    sh4_set_fr(3, fr3);
    sh4_set_fr(4, fr4);
    sh4_set_fr(5, fr5);
    sh4_set_fr(6, fr6);
}
