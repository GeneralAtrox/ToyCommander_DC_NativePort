#include "tc_rt.h"

void fn_8c014dc4(u32 param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_5, u32 param_6, u32 param_7)
{
    /* Entry stack pointer of the original (r15 before sts.l PR,@-r15). Not a runtime input. */
    u32 sp = 0x8cffe000u;
    f32 fr3 = 0.0f;
    TcArgs args;

    /* sts.l PR,@-r15 is not reproduced: PR is not available here. */

    /* add #-0x20,r15; mov.l r4,@r15; mov.l r5,@(4,r15) */
    wr32(sp - 0x24u, param_6);
    wr32(sp - 0x20u, param_7);

    /* fldi0 fr3; fmov.s fr3,@r4; fmov fr4..fr6 to r4+4..r4+0xc (r4 = sp-0x14) */
    wrf32(sp - 0x14u, fr3);
    wr32(sp - 0x10u, param_1);
    wr32(sp - 0xcu, param_2);
    wr32(sp - 0x8u, param_3);

    /* fmov fr7,@(8,r15); fmov fr8,@(0xc,r15) */
    wr32(sp - 0x1cu, param_4);
    wr32(sp - 0x18u, param_5);

    /* mov.l r3,@-r15 with r3 = 0xf0000000 */
    wr32(sp - 0x28u, 0xf0000000u);

    /* Arguments: r4 = sp-0x14, r5 = sp-0x1c, r6 = param_6, r7 = param_7; s0 = 0xf0000000 */
    args.r[0] = sp - 0x14u;
    args.r[1] = sp - 0x1cu;
    args.r[2] = param_6;
    args.r[3] = param_7;
    /* fr4..fr8 still hold the stored values; fr9..fr11 are not set by the original. */
    args.fr[0] = rdf32(sp - 0x10u);
    args.fr[1] = rdf32(sp - 0xcu);
    args.fr[2] = rdf32(sp - 0x8u);
    args.fr[3] = rdf32(sp - 0x1cu);
    args.fr[4] = rdf32(sp - 0x18u);
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;
    args.s[0] = 0xf0000000u;
    args.s[1] = param_6;
    args.s[2] = param_7;
    args.s[3] = param_4;
    args.s[4] = param_5;
    args.s[5] = 0u;
    args.s[6] = param_1;
    args.s[7] = param_2;

    /* jsr @r2 (0x8c0583a6); the return value is not used. */
    (void)tc_call(0x8c0583a6u, &args);
}
