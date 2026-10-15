#include "tc_rt.h"

u32 fn_8c01d9a6(u32 param_1)
{
    TcArgs args = {{0}};
    u32 r0_1;
    u32 r0_2;

    /* 8c01d9a6: sts.l PR,@-r15 is not reproduced: PR (the caller's return address) is not visible here. */
    /* 8c01d9a8: add #-0x8,r15 -> r15 = 0x8cffdff4 */
    /* 8c01d9aa: bsr 8c01ca2c, delay slot mov.l r4,@r15 (r4 still param_1 at the call) */
    wr32(0x8cffdff4, param_1);
    args.r[0] = param_1;
    r0_1 = tc_call(0x8c01ca2c, &args);
    /* 8c01d9ae: mov.l r0,@(0x4,r15) */
    wr32(0x8cffdff8, r0_1);
    /* 8c01d9b2: bsr 8c01ca2c, delay slot mov.l @r15,r4 */
    args.r[0] = rd32(0x8cffdff4);
    r0_2 = tc_call(0x8c01ca2c, &args);
    /* 8c01d9b6: mov r0,r5; 8c01d9b8: jsr 8c01fb06, delay slot mov.l @(0x4,r15),r4 */
    args.r[0] = rd32(0x8cffdff8);
    args.r[1] = r0_2;
    (void)tc_call(0x8c01fb06, &args);
    /* 8c01d9bc: add #0x8,r15; lds.l @r15+,PR; rts with mov #0x0,r0 in the delay slot */
    return 0;
}
