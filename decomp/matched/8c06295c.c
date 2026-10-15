#include "tc_rt.h"

u32 fn_8c06295c(u32 param_3, u32 param_4)
{
    TcArgs args = {0};
    u32 i;
    u32 sp;
    u32 r4;
    u32 r5;
    f32 fr0;
    f32 fr5;

    /* sts.l PR,@-r15 ; add #-0xc,r15 : r15 = 0x8cffdff0 (the PR store is not modelled) */
    sp = 0x8cffdff0u;
    wr32(sp + 0x8u, param_3);  /* mov.l r4,@(0x8,r15) */
    wr32(sp + 0x4u, param_4);  /* mov.l r5,@(0x4,r15) */
    wr32(sp, param_4);         /* mov.l r3,@r15 */

    /* jsr @r3 (0x8c0612e4): r4 = r5 = param_4 */
    for (i = 0; i < 8; i++) {
        args.s[i] = rd32(sp + 4u * i);
    }
    args.r[0] = param_4;
    args.r[1] = param_4;
    fr0 = tc_callf(0x8c0612e4u, &args);

    fr5 = sh4_fsrra(fr0);      /* fmov fr0,fr5 ; fsrra fr5 */
    r5 = rd32(sp + 0x4u);      /* mov.l @(0x4,r15),r5 */
    r4 = rd32(sp + 0x8u);      /* mov.l @(0x8,r15),r4 */

    /* add #0xc,r15 ; bra 0x8c06263a ; lds.l @r15+,PR in the delay slot: r15 = 0x8cffe000 at the call */
    sp = 0x8cffe000u;
    for (i = 0; i < 8; i++) {
        args.s[i] = rd32(sp + 4u * i);
    }
    args.r[0] = r4;
    args.r[1] = r5;
    args.fr[0] = fr5;          /* fmov fr5,fr4 */
    args.fr[1] = fr5;
    return tc_call(0x8c06263au, &args);
}
