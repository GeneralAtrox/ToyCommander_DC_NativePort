#include "tc_rt.h"

void fn_8c028566(u32 param_1, u32 param_2, u32 param_3, u32 param_4)
{
    TcArgs args = {0};
    u32 sp;
    u32 frame;

    /* r15 at entry is not an input; the harness uses a fixed stack top. */
    sp = 0x8cffe000u;
    /* sts.l PR,@-r15: PR is not an input; written as 0. */
    wr32(sp - 4, 0);
    /* add #-0x14,r15 */
    frame = sp - 4 - 0x14;
    /* mov.l r4,@r15 */
    wr32(frame, param_4);
    /* fldi0 fr3 + fmov.s fr3,@(r4+0): frame+4 = +0.0f */
    wr32(frame + 4, 0);
    /* fmov fr4,@(4,r4) */
    wr32(frame + 8, param_1);
    /* fmov fr5,@(8,r4) */
    wr32(frame + 12, param_2);
    /* fmov fr6,@(12,r4) */
    wr32(frame + 16, param_3);
    /* jsr @r3 with r4 = frame+4 (delay slot), r5 = param_4, r6 = 0xe0000000 */
    args.r[0] = frame + 4;
    args.r[1] = param_4;
    args.r[2] = 0xe0000000u;
    (void)tc_call(0x8c058360u, &args);
}
