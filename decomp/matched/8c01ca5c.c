#include "tc_rt.h"

u32 fn_8c01ca5c(s32 param_1, u32 param_r4)
{
    TcArgs args = {0};
    u32 callee_r0;

    /* sts.l PR,@-r15 / add #-4,r15: the PR save slot is not modeled (PR is not an input). */
    /* bsr 0x8c01ca2c, delay slot mov.l r5,@r15: r5 is spilled to the frame at r15. */
    wr32(0x8cffdff8, (u32)param_1);
    args.r[0] = param_r4;
    args.r[1] = (u32)param_1;
    callee_r0 = tc_call(0x8c01ca2c, &args);

    /* mov.l @r15,r2 / mov r0,r4 / cmp/eq r4,r2 / movt r0 */
    return ((u32)param_1 == callee_r0) ? 1u : 0u;
}
