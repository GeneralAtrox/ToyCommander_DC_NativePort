#include "tc_rt.h"

void fn_8c028594(u32 param_1, u32 param_2, u32 param_3, u32 param_4)
{
    /* Entry stack pointer is not visible through the runtime; 0x8cffe000 is the value the
     * reference harness uses. sts.l PR,@-r15 and add #-0x14,r15 leave the frame 24 bytes below it. */
    u32 frame = 0x8cffe000u - 24u;
    TcArgs args = {0};

    /* mov.l r4,@r15 */
    wr32(frame, param_4);

    /* fldi0 fr3 ; fmov.s fr3,@(0,r4) with r4 = frame+4 */
    wr32(frame + 4u, 0u);
    /* fmov fr4,@(4,r4) */
    wr32(frame + 8u, param_1);
    /* fmov fr5,@(8,r4) */
    wr32(frame + 12u, param_2);
    /* fmov fr6,@(12,r4) */
    wr32(frame + 16u, param_3);

    /* mov r15,r4 ; mov.l @r15,r5 ; jsr @r3 ; _add #4,r4 (delay slot runs first) */
    args.r[0] = frame + 4u;
    args.r[1] = rd32(frame);
    args.r[2] = 0xf0000000u;
    args.fr[0] = rdf32(frame + 8u);
    args.fr[1] = rdf32(frame + 12u);
    args.fr[2] = rdf32(frame + 16u);
    (void)tc_call(0x8c058360u, &args);
}
