#include "tc_rt.h"

void fn_8c061a48(u32 param_1)
{
    TcArgs args = {{param_1, 0, 0, 0}, {0}, {0}, {0}};
    f32 sin_out;
    f32 cos_out;
    f32 fr1;

    sh4_frchg();
    sh4_fsca(param_1, &sin_out, &cos_out); /* fsca FPUL,dr4: fr4 = sin, fr5 = cos */
    sh4_set_fr(4, sin_out);
    sh4_set_fr(5, cos_out);
    sh4_set_fr(10, 1.0f);                  /* fldi1 fr10 */
    sh4_set_fr(6, 0.0f);                   /* fldi0 fr6 */
    sh4_set_fr(2, 0.0f);                   /* fldi0 fr2 */
    sh4_set_fr(9, 0.0f);                   /* fldi0 fr9 */
    sh4_set_fr(8, 0.0f);                   /* fldi0 fr8 */
    fr1 = sin_out;                         /* fmov fr4,fr1 */
    sh4_set_fr(0, cos_out);                /* fmov fr5,fr0 */
    fr1 = -fr1;                            /* fneg fr1 (delay slot of bra, runs before the call) */
    sh4_set_fr(1, fr1);

    (void)tc_call(0x8c0613b8u, &args);
    return;
}
