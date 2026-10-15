#include "tc_rt.h"

void fn_8c08f196(u32 param_1, u32 param_2, u32 param_3, u32 param_4)
{
    TcArgs args;
    u32 sp;
    u32 r4;

    /* sts.l PR,@-r15 ; add #-0x14,r15 */
    sp = 0x8cffe000u - 4u;
    sp = sp - 0x14u;

    /* mov.l r4,@r15 : store param_4 at the frame base */
    wr32(sp, param_4);

    /* mov r15,r4 ; add #4,r4 (r4 = sp + 4) */
    r4 = sp + 4u;

    /* fldi0 fr3 ; fmov.s fr3,@r4 : store +0.0 (bits 0) */
    wr32(r4, 0u);
    /* fmov fr4,@(4,r4) ; fmov fr5,@(8,r4) ; fmov fr6,@(12,r4) : bit-exact moves */
    wr32(r4 + 4u, param_1);
    wr32(r4 + 8u, param_2);
    wr32(r4 + 12u, param_3);

    /* mov r15,r4 ; mov.l @r15,r5 ; jsr @r3 (delay slot: add #4,r4) */
    /* the delay slot add makes r4 = sp + 4 at the call; r5 = stored param_4 */
    /* r6 = 0xe0000000 (literal pool) */
    args.r[0] = r4;
    args.r[1] = rd32(sp);
    args.r[2] = 0xe0000000u;
    args.r[3] = 0u;
    args.s[0] = 0u;
    args.s[1] = 0u;
    args.s[2] = 0u;
    args.s[3] = 0u;
    args.s[4] = 0u;
    args.s[5] = 0u;
    args.s[6] = 0u;
    args.s[7] = 0u;
    args.rlo[0] = 0u;
    args.rlo[1] = 0u;
    args.rlo[2] = 0u;
    args.rlo[3] = 0u;
    {
        u32 i;
        for (i = 0u; i < 8u; i++) {
            args.fr[i] = 0.0f;
        }
    }
    sh4_set_r(14, sh4_r(14));
    (void)tc_call(0x8c058360u, &args);

    /* add #0x14,r15 ; lds.l @r15+,PR ; rts */
    /* PR restore: no observable effect on memory here */
}
