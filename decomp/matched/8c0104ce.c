#include "tc_rt.h"

s32 fn_8c0104ce(s32 param_1)
{
    TcArgs args = {{0, 0, 0, 0}, {0}};
    u32 old;

    old = rd32(rd32(0x8c0c78a0u) + 232u);
    args.r[0] = old;
    args.r[1] = (u32)param_1;
    (void)tc_call(0x8c04eed8u, &args);
    wr32(rd32(0x8c0c78a0u) + 232u, (u32)param_1 + old);
    return (s32)old;
}
