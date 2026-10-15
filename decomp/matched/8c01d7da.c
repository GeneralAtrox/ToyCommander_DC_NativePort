#include "tc_rt.h"

u32 fn_8c01d7da(u32 param_1)
{
    TcArgs args = {0};
    u32 frame = 0x8cffdff4u;
    u32 ret1;
    u32 ret2;

    wr32(frame, param_1);
    args.r[0] = param_1;
    ret1 = tc_call(0x8c01ca2c, &args);
    wr32(frame + 4u, ret1);

    args.r[0] = rd32(frame);
    ret2 = tc_call(0x8c01ca2c, &args);

    args.r[0] = rd32(frame + 4u);
    args.r[1] = ret2;
    (void)tc_call(0x8c01f55a, &args);
    return 0;
}
