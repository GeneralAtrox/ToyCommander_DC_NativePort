#include "tc_rt.h"

void fn_8c01ad5e(u32 param_1, u32 param_2, s32 param_3)
{
    TcArgs args = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}};
    u32 r13;

    r13 = 0x8c0a5444u + (((u32)param_3) << 4);
    wr32(0x8c0a5544u, rd32(r13 + 0xcu));

    args.r[2] = rd32(r13 + 0x8u);
    args.r[0] = rd32(param_1);
    args.r[1] = rd32(r13);
    (void)tc_call(0x8c04efa8u, &args);

    args.r[0] = param_1;
    args.r[1] = param_2;
    (void)tc_call(0x8c01ad3au, &args);
}
