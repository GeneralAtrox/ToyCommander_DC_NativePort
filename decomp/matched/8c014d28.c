#include "tc_rt.h"

void fn_8c014d28(u32 param_1, u32 param_2, u32 param_3, u32 param_4)
{
    /* Entry stack pointer (r15), as the harness sets it. */
    u32 sp = 0x8cffe000u;
    TcArgs args;

    /* sts.l PR,@-r15 : PR value is not available to this function. */
    wr32(sp - 4u, 0u);
    /* add #-0x14,r15 ; mov.l r4,@r15 */
    wr32(sp - 0x18u, param_4);
    /* mov r15,r4 ; fldi0 fr3 ; add #0x4,r4 (delay slot runs before jsr) */
    /* fmov.s fr3,@r4 */
    wr32(sp - 0x14u, 0u);
    /* fmov fr4,@(4,r4) */
    wr32(sp - 0x10u, param_1);
    /* fmov fr5,@(8,r4) */
    wr32(sp - 0x0Cu, param_2);
    /* fmov fr6,@(12,r4) */
    wr32(sp - 0x08u, param_3);
    /* mov r15,r4 ; mov.l @r15,r5 ; mov.l 0x8c014e54,r6 ; jsr @r3 */
    args.r[0] = sp - 0x14u;
    args.r[1] = param_4;
    args.r[2] = 0xe0000000u;
    args.r[3] = 0u;
    args.fr[0] = 0.0f;
    args.fr[1] = 0.0f;
    args.fr[2] = 0.0f;
    args.fr[3] = 0.0f;
    args.fr[4] = 0.0f;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;
    args.s[0] = 0u;
    args.s[1] = 0u;
    args.s[2] = 0u;
    args.s[3] = 0u;
    args.s[4] = 0u;
    args.s[5] = 0u;
    args.s[6] = 0u;
    args.s[7] = 0u;
    (void)tc_call(0x8c058360u, &args);
    /* add #0x14,r15 ; lds.l @r15+,PR ; rts */
}
