#include "tc_rt.h"

void fn_8c063082(u32 param_2, u32 param_3)
{
    TcArgs args;
    f32 fr0;
    f32 fr3;
    f32 fr4;

    /* mov.l r5,@r15 : r15 is 0x8cffe000 - 16 after the frame setup */
    wr32(0x8cffdff0u, param_3);

    /* bsr 0x8c062dc4 with r4 = param_3 (delay slot mov r5,r4) */
    args.r[0] = param_3;
    fr0 = tc_callf(0x8c062dc4u, &args);

    /* fldi1 fr3 ; fdiv fr0,fr3 */
    fr3 = 1.0f;
    fr3 = fr3 / fr0;

    /* fmov fr3,@(r0,r15) with r0 = 4 */
    wrf32(0x8cffdff4u, fr3);

    /* bsr 0x8c062f7c with r4 = param_2, r5 = param_3 (reloaded from @r15) */
    args.r[0] = param_2;
    args.r[1] = param_3;
    (void)tc_call(0x8c062f7cu, &args);

    /* fmov.s @(r0,r15),fr4 with r0 = 4 */
    fr4 = rdf32(0x8cffdff4u);

    /* bra 0x8c06263a with r4 = r5 = param_2, fr4 = value (tail call, void result) */
    args.r[0] = param_2;
    args.r[1] = param_2;
    args.fr[0] = fr4;
    (void)tc_call(0x8c06263au, &args);
}
