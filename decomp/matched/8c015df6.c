#include "tc_rt.h"

void fn_8c015df6(u32 param_r5, f32 param_fr4, f32 param_fr5, u32 param_r4)
{
    TcArgs args;
    u32 callee_r0;
    f32 fr6;

    /* sts.l PR,@-r15; add #-0xc,r15; fr4, fr5 and r5 are spilled to the frame and reloaded
     * unchanged below, so they are kept as plain values here. */

    /* jsr @r3 (8c040e98): r4 = param_r4, r5 = param_r5, fr4 = param_fr4, fr5 = param_fr5. */
    args.r[0] = param_r4;
    args.r[1] = param_r5;
    args.r[2] = 0;
    args.r[3] = 0;
    args.fr[0] = param_fr4;
    args.fr[1] = param_fr5;
    args.fr[2] = 0.0f;
    args.fr[3] = 0.0f;
    args.fr[4] = 0.0f;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;
    callee_r0 = tc_call(0x8c040e98u, &args);

    /* mova + fmov.s @r0,fr6: float constant from the literal pool after the function. */
    fr6 = rdf32(0x8c015e4cu);

    /* bra 8c01569c (tail call): r4 = global 8c0c6c5c, r5 = callee r0, r6 = param_r5,
     * fr4 = param_fr4, fr5 = param_fr5, fr6 = pool constant. */
    args.r[0] = 0x8c0c6c5cu;
    args.r[1] = callee_r0;
    args.r[2] = param_r5;
    args.r[3] = 0;
    args.fr[0] = param_fr4;
    args.fr[1] = param_fr5;
    args.fr[2] = fr6;
    args.fr[3] = 0.0f;
    args.fr[4] = 0.0f;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;
    tc_call(0x8c01569cu, &args);
}
