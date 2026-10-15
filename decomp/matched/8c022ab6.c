#include "tc_rt.h"

void fn_8c022ab6(u32 param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_5, u32 param_6)
{
    u32 sp = 0x8cffdfe4u;
    TcArgs args = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}};
    u32 ret;

    wr32(sp + 0x0, param_6);
    wr32(sp + 0x4, param_5);
    wr32(sp + 0x8, param_4);
    wr32(sp + 0xc, param_1);
    wr32(sp + 0x10, param_2);
    wr32(sp + 0x14, param_3);

    args.r[0] = sp + 0xc;
    ret = tc_call(0x8c055038u, &args);
    wr32(0x8c0a5a9cu, ret | 0xff000000u);

    wr32(sp + 0xc, param_4);
    wr32(sp + 0x10, param_5);
    wr32(sp + 0x14, param_6);

    ret = tc_call(0x8c055038u, &args);
    wr32(0x8c0a5aa0u, ret | 0xff000000u);
}
