#include "tc_rt.h"

void fn_8c014d56(u32 param_1, u32 param_2, u32 param_3, u32 param_4)
{
    TcArgs args;
    u32 sp;
    u32 frame;

    /* sts.l PR,@-r15 is not reproduced: PR is not an input of this function. */
    sp = 0x8cffe000u;
    /* add #-0x14,r15; mov.l r4,@r15 */
    sp = sp - 0x18u;
    wr32(sp, param_4);
    /* mov r15,r4; mov #4,r0; fldi0 fr3; add #4,r4 */
    frame = sp + 4u;
    /* fmov.s fr3,@r4; fmov fr4,@(r0,r4); fmov fr5,@(r0,r4); fmov fr6,@(r0,r4) */
    wr32(frame, 0u);
    wr32(frame + 4u, param_1);
    wr32(frame + 8u, param_2);
    wr32(frame + 12u, param_3);
    /* mov r15,r4; mov.l @r15,r5; jsr @r3; _add #4,r4 (delay slot runs first) */
    args.r[0] = frame;
    args.r[1] = param_4;
    args.r[2] = 0xf0000000u;
    args.r[3] = 0u;
    tc_call(0x8c058360u, &args);
    /* add #0x14,r15; lds.l @r15+,PR; rts (PR restore not reproduced) */
}
