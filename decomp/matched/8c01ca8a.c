#include "tc_rt.h"

u32 fn_8c01ca8a(s32 param_1, u32 param_r4)
{
    TcArgs args = {0};
    u32 callee_r0;
    s32 saved_r5;

    /* sts.l PR,@-r15 ; add #-0x4,r15 ; mov.l r5,@r15 */
    wr32(0x8cffdff8, (u32)param_1);

    /* bsr 0x8c01ca2c with r4 = param_r4 and r5 = param_1 still live */
    args.r[0] = param_r4;
    args.r[1] = (u32)param_1;
    callee_r0 = tc_call(0x8c01ca2c, &args);

    /* mov.l @r15,r2 ; cmp/gt r4,r2 ; movt r0 */
    saved_r5 = (s32)rd32(0x8cffdff8);
    return (saved_r5 > (s32)callee_r0) ? 1u : 0u;
}
