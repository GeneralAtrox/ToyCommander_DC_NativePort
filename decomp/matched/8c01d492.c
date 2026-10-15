#include "tc_rt.h"

u32 fn_8c01d492(u32 param_1)
{
    TcArgs args = {0};
    u32 r0;

    /* add #-0x4,r15 leaves r15 = 0x8cffdff4; mov.l r4,@r15 saves param_1 there */
    wr32(0x8cffdff4, param_1);

    /* mov.l @r4,r4 runs in the jsr delay slot, so the callee gets *param_1 in r4; r5 = 5 */
    args.r[0] = rd32(param_1);
    args.r[1] = 5;
    r0 = tc_call(0x8c016344, &args);

    /* mov.l r0,@r8 with r8 = param_1 */
    wr32(param_1, r0);

    /* mov #0x0,r0 */
    return 0;
}
