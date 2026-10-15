#include "tc_rt.h"

void fn_8c08f1c4(u32 param_1, u32 param_2, u32 param_3, u32 param_4)
{
    TcArgs args;
    u32 r;

    /* sts.l PR,@-r15 ; add #-0x14,r15 : r15 = 0x8cffdfe8 */
    /* mov.l r4,@r15 */
    wr32(0x8cffdfe8u, param_4);
    /* r4 = r15 + 4 = 0x8cffdfec; fldi0 fr3; fmov.s fr3,@r4 */
    wrf32(0x8cffdfecu, 0.0f);
    /* fmov fr4,@(4,r4); fmov fr5,@(8,r4); fmov fr6,@(12,r4) */
    wr32(0x8cffdff0u, param_1);
    wr32(0x8cffdff4u, param_2);
    wr32(0x8cffdff8u, param_3);

    /* jsr @r3 (r3 = 0x8c058360), r4 = 0x8cffdfec (delay slot add #4), r5 = param_4, r6 = 0xf0000000 */
    args.r[0] = 0x8cffdfecu;
    args.r[1] = param_4;
    args.r[2] = 0xf0000000u;
    args.r[3] = 0u;
    for (r = 0; r < 8; r++) {
        args.fr[r] = 0.0f;
        args.s[r] = 0u;
    }
    for (r = 0; r < 4; r++) {
        args.rlo[r] = 0u;
    }
    (void)tc_call(0x8c058360u, &args);

    /* add #0x14,r15 ; lds.l @r15+,PR ; rts */
}
