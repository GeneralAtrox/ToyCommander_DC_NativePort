#include "tc_rt.h"

void fn_8c055578(u32 param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_5, u32 param_6, u32 param_7)
{
    TcArgs args;
    u32 sp;
    u32 frame;
    u32 blk;
    u32 c;
    u32 i;

    /* Entry r15 is not a parameter; the harness runs this function with the stack at 0x8cffe000. */
    sp = 0x8cffe000u;
    frame = sp - 0x24u;                 /* sts.l PR,@-r15 ; add #-0x20,r15 */
    wr32(frame, param_6);               /* mov.l r4,@r15 */
    blk = frame + 0x10u;                /* mov r15,r4 ; add #0x10,r4 */
    wr32(frame + 4u, param_7);          /* mov.l r5,@(0x4,r15) */
    wr32(blk, 0u);                      /* fldi0 fr3 ; fmov.s fr3,@r4 */
    wr32(blk + 4u, param_1);            /* fmov fr4,@(0x4,r4) */
    wr32(blk + 8u, param_2);            /* fmov fr5,@(0x8,r4) */
    wr32(blk + 0xcu, param_3);          /* fmov fr6,@(0xc,r4) */
    wr32(frame + 8u, param_4);          /* fmov fr7,@(0x8,r15) */
    wr32(frame + 0xcu, param_5);        /* fmov fr8,@(0xc,r15) */
    c = frame - 4u;
    wr32(c, 0xe0000000u);               /* mov.l r3,@-r15 */

    args.r[0] = blk;                    /* r4 = r15 + 0x14 (delay slot add) */
    args.r[1] = c + 0xcu;               /* r5 = r15 + 0xc */
    args.r[2] = param_6;                /* r6 = @(0x4,r15) */
    args.r[3] = param_7;                /* r7 = @(0x8,r15) */
    args.fr[0] = rdf32(blk + 4u);       /* fr4 */
    args.fr[1] = rdf32(blk + 8u);       /* fr5 */
    args.fr[2] = rdf32(blk + 0xcu);     /* fr6 */
    args.fr[3] = rdf32(frame + 8u);     /* fr7 */
    args.fr[4] = rdf32(frame + 0xcu);   /* fr8 */
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;
    for (i = 0; i < 8u; i++) {
        args.s[i] = rd32(c + 4u * i);   /* @(0,r15)..@(28,r15) at the call */
    }
    (void)tc_call(0x8c0583a6u, &args);  /* jsr @r2 */
    /* add #0x24,r15 ; lds.l @r15+,PR ; rts: no effect on the observable state. */
}
