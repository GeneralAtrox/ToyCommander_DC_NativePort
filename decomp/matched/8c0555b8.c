#include "tc_rt.h"

void fn_8c0555b8(u32 param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_5, u32 param_6, u32 param_7)
{
    TcArgs args;
    u32 sp;
    u32 p;
    u32 i;

    /* sts.l PR,@-r15 ; add #-0x20,r15 : frame base. The PR save slot at sp-4 is not reproduced
       (PR is not a parameter here). */
    sp = 0x8cffdfdcu;

    wr32(sp + 0x0, param_6);       /* mov.l r4,@r15 */
    wr32(sp + 0x4, param_7);       /* mov.l r5,@(4,r15) */

    p = sp + 0x10;                 /* add #0x10,r4 */
    wr32(p + 0x0, 0x00000000u);    /* fldi0 fr3 ; fmov.s fr3,@r4 */
    wr32(p + 0x4, param_1);        /* fmov fr4,@(4,r4) */
    wr32(p + 0x8, param_2);        /* fmov fr5,@(8,r4) */
    wr32(p + 0xc, param_3);        /* fmov fr6,@(0xc,r4) */
    wr32(sp + 0x8, param_4);       /* fmov fr7,@(8,r15) */
    wr32(sp + 0xc, param_5);       /* fmov fr8,@(0xc,r15) */

    wr32(sp - 4, 0xf0000000u);     /* mov.l r3,@-r15 */

    args.r[0] = p;                 /* r4 = r15 + 0x14 (delay slot) */
    args.r[1] = sp + 0x8;          /* r5 = r15 + 0xc */
    args.r[2] = rd32(sp);          /* mov.l @(4,r15),r6 with r15 = sp - 4 */
    args.r[3] = rd32(sp + 0x4);    /* mov.l @(8,r15),r7 */
    args.fr[0] = rdf32(p + 0x4);
    args.fr[1] = rdf32(p + 0x8);
    args.fr[2] = rdf32(p + 0xc);
    args.fr[3] = rdf32(sp + 0x8);
    args.fr[4] = rdf32(sp + 0xc);
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;
    for (i = 0; i < 8; i++) {
        args.s[i] = rd32(sp - 4 + 4 * i);
    }

    tc_call(0x8c0583a6u, &args);   /* jsr @r2 */
}
