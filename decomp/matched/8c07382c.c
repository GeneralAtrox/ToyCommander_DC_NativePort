#include "tc_rt.h"

void fn_8c07382c(s32 param_1, u32 param_r5)
{
    TcArgs args = { 0 };
    u32 r4;

    /* add #-0x4,r15 ; mov.l r4,@r15 */
    wr32(0x8cffdffcu, (u32)param_1);
    /* add #-0x10,r4 ; mov.l @(0x4,r4),r4 */
    r4 = rd32((u32)param_1 - 16u + 4u);
    /* bra 0x8c073798 ; _add #0x4,r15 (r15 restored before the branch) */
    args.r[0] = r4;
    args.r[1] = param_r5;
    (void)tc_call(0x8c073798u, &args);
}
