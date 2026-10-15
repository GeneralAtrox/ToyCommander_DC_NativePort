#include "tc_rt.h"

u32 fn_8c01d71c(u32 param_1)
{
    TcArgs args = { { 0, 0, 0, 0 }, { 0 }, { 0 }, { 0 } };
    u32 sp = 0x8cffdff4; /* r15 after sts.l PR,@-r15 and add #-0x8,r15 */
    u32 ret_a;
    u32 ret_b;

    /* mov.l r4,@r15 (delay slot of bsr 0x8c01ca2c) */
    wr32(sp, param_1);
    args.r[0] = param_1;
    ret_a = tc_call(0x8c01ca2c, &args);

    /* mov.l r0,@(0x4,r15) */
    wr32(sp + 0x4, ret_a);

    /* mov.l @r15,r4 (delay slot of bsr 0x8c01ca2c) */
    args.r[0] = rd32(sp);
    ret_b = tc_call(0x8c01ca2c, &args);

    /* mov r0,r5; mov.l @(0x4,r15),r4 (delay slot of jsr @r3) */
    args.r[1] = ret_b;
    args.r[0] = rd32(sp + 0x4);
    (void)tc_call(0x8c01ee98, &args);

    return 0;
}
