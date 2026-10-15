#include "tc_rt.h"

void fn_8c014a9a(u32 param_1, u32 param_2, u32 param_3, u32 param_4)
{
    TcArgs args = {0};
    u32 uVar2;

    args.r[0] = param_2;
    args.r[1] = param_3;
    args.r[2] = param_4;
    args.r[3] = param_4;
    uVar2 = tc_call(0x8c014984, &args);
    wr32(param_1 + 0x4, 500u);
    wr32(param_1 + 0x8, rd32(0x8c0a76c4));
    wr32(param_1, uVar2);
    wr32(param_1 + 0xc, (u16)param_3);
    wr32(param_1 + 0x10, (u16)param_4);
}
