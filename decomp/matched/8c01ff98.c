#include "tc_rt.h"

void fn_8c01ff98(u32 param_1)
{
    TcArgs args = {0};

    wr32(param_1, rd32(param_1) & 0xfffffff7u);
    wr32(param_1 + 0x4, 0);
    args.r[0] = param_1 + 0x1c;
    args.r[1] = 0;
    args.r[2] = rd32(param_1 + 0x28);
    (void)tc_call(0x8c014a74u, &args);
    args.r[0] = param_1 + 0x44;
    args.r[1] = 0;
    args.r[2] = rd32(param_1 + 0x50);
    (void)tc_call(0x8c014a74u, &args);
}
