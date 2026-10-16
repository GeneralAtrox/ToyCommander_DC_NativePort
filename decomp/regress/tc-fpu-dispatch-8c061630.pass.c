#include "tc_rt.h"

/* Matrix dispatcher: param_r0 is a matrix routine called in the swapped bank (jsr @r0; _frchg), which loads a
 * matrix; back in the front bank XMTRX transforms fv0..fv12. fr13..fr15 are pushed and popped; the last pop
 * (fr12) takes the word the caller pushed at r15. */
void fn_8c061630(u32 param_r4, u32 param_r0)
{
    TcArgs args = { { 0 } };
    f32 s13 = sh4_fr(13);
    f32 s14 = sh4_fr(14);
    f32 s15 = sh4_fr(15);

    sh4_frchg();
    args.r[0] = param_r4;
    tc_call(param_r0, &args);
    sh4_frchg();
    sh4_ftrv_fv(0);
    sh4_ftrv_fv(4);
    sh4_ftrv_fv(8);
    sh4_ftrv_fv(12);
    sh4_frchg();
    sh4_set_fr(15, s15);
    sh4_set_fr(14, s14);
    sh4_set_fr(13, s13);
    sh4_set_fr(12, rdf32(0x8cffe000u));
}
