#include "tc_rt.h"

u32 fn_8c01d7f8(u32 param_1)
{
    TcArgs args = {0};
    u32 r0;
    u32 r5;

    /* Stack frame: sp = 0x8cffe000, the frame is at sp-12 (param_1) and sp-8 (first result).
     * The saved PR at sp-4 is not modelled: PR is not visible through tc_rt.h. */
    wr32(0x8cffdff4u, param_1);

    args.r[0] = param_1;
    r0 = tc_call(0x8c01ca2c, &args);
    wr32(0x8cffdff8u, r0);

    args.r[0] = rd32(0x8cffdff4u);
    r5 = tc_call(0x8c01ca2c, &args);

    args.r[0] = rd32(0x8cffdff8u);
    args.r[1] = r5;
    (void)tc_call(0x8c01f5d8, &args);

    return 0;
}
