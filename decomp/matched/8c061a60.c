#include "tc_rt.h"

void fn_8c061a60(u32 param_1)
{
    TcArgs args = {0};
    f32 sin_v;
    f32 cos_v;

    sh4_frchg();
    sh4_set_fr(6, 0.0f);
    /* fsca FPUL,dr8: FPUL = r4, sin to fr8, cos to fr9 */
    sh4_fsca(param_1, &sin_v, &cos_v);
    sh4_set_fr(8, sin_v);
    sh4_set_fr(9, cos_v);
    sh4_set_fr(5, 1.0f);
    sh4_set_fr(1, 0.0f);
    sh4_set_fr(4, 0.0f);
    sh4_set_fr(10, sh4_fr(9));
    sh4_set_fr(0, sh4_fr(9));
    sh4_set_fr(2, sh4_fr(8));
    sh4_set_fr(9, 0.0f);
    /* delay slot of bra: fneg fr8 runs before the tail call */
    sh4_set_fr(8, -sh4_fr(8));

    args.r[0] = param_1;
    args.fr[0] = sh4_fr(4);
    args.fr[1] = sh4_fr(5);
    args.fr[2] = sh4_fr(6);
    args.fr[3] = sh4_fr(7);
    args.fr[4] = sh4_fr(8);
    args.fr[5] = sh4_fr(9);
    args.fr[6] = sh4_fr(10);
    args.fr[7] = sh4_fr(11);
    tc_call(0x8c0613b8u, &args);
}
