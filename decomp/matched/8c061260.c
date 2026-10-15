#include "tc_rt.h"

f32 fn_8c061260(f32 param_fr4, f32 param_fr5, f32 param_fr6)
{
    f32 fv12[4];
    f32 fv0[4];

    /* fldi0 fr15: fr15 is zeroed before the fipr reads it */
    sh4_set_fr(15, 0.0f);

    fv12[0] = sh4_fr(12);
    fv12[1] = sh4_fr(13);
    fv12[2] = sh4_fr(14);
    fv12[3] = 0.0f;

    /* fmov fr6,fr0; fmov fr5,fr1; fmov fr4,fr2; fldi0 fr3 */
    fv0[0] = param_fr6;
    fv0[1] = param_fr5;
    fv0[2] = param_fr4;
    fv0[3] = 0.0f;

    /* fipr fv12,fv0 leaves the result in fr3; fmov fr3,fr0 returns it */
    return sh4_fipr(fv12, fv0);
}
