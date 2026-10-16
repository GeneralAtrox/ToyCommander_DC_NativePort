#include "tc_rt.h"

s32 fn_8c01c640(u32 param_r4)
{
    TcArgs args;
    u32 uVar1;
    u32 global;

    /* sts.l PR,@-r15 is not reproduced: the saved PR (caller's return address) is not
       accessible through tc_rt.h, and the store is only restored by lds.l below. */

    /* bsr 0x8c01ca2c, r4 unchanged */
    args.r[0] = param_r4;
    args.r[1] = 0;
    args.r[2] = 0;
    args.r[3] = 0;
    uVar1 = tc_call(0x8c01ca2c, &args);

    /* mov.l @(0x8c0a72bc), r4; r5 = r0 from the first call */
    global = rd32(0x8c0a72bc);

    /* jmp @r3 with lds.l @r15+,PR in its delay slot: tail call */
    args.r[0] = global;
    args.r[1] = uVar1;
    args.r[2] = 0;
    args.r[3] = 0;
    return (s32)tc_call(0x8c033c2e, &args);
}
