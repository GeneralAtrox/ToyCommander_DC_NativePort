#include "tc_rt.h"

u32 fn_8c01cd8c(u32 param_1, u32 param_r4)
{
    TcArgs args = {0};
    u32 uVar1;

    /* sts.l PR,@-r15 ; add #-0x4,r15 : PR is not visible to C, only the frame moves */
    /* mov.l r5,@r15 (delay slot of bsr): store param_1 to the frame slot */
    wr32(0x8cffdff8u, param_1);
    args.r[0] = param_r4;
    args.r[1] = param_1;
    uVar1 = tc_call(0x8c01ca2cu, &args);

    /* mov.l @r3,r4 (delay slot of jsr) ; mov r0,r5 ; mov.l @r15,r6 ; mov #0x3,r7 */
    args.r[0] = rd32(0x8c0a72bcu);
    args.r[1] = uVar1;
    args.r[2] = rd32(0x8cffdff8u);
    args.r[3] = 3u;
    (void)tc_call(0x8c042f10u, &args);

    /* add #0x4,r15 ; lds.l @r15+,PR ; rts ; mov #0x0,r0 */
    return 0;
}
