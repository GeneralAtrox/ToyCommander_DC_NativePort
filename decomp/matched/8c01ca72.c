#include "tc_rt.h"

u32 fn_8c01ca72(s32 param_1, u32 param_r4)
{
    TcArgs args = { { param_r4, (u32)param_1, 0, 0 }, { 0 }, { 0 }, { 0 } };
    u32 callee_r0;

    /* mov.l r5,@r15 : spill param_1 to the local at r15-8 */
    wr32(0x8cffdff8u, (u32)param_1);

    /* bsr 0x8c01ca2c with r4 = param_r4 */
    callee_r0 = tc_call(0x8c01ca2cu, &args);

    /* cmp/eq r4,r2 ; movt r0 ; xor #1,r0 : r0 = (param_1 != callee_r0) */
    return ((u32)param_1 == callee_r0) ? 0u : 1u;
}
