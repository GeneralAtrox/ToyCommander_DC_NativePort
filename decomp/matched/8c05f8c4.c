#include "tc_rt.h"

u32 fn_8c05f8c4(u32 param_1, u32 param_2)
{
    u32 r15 = 0x8cffe000u;
    u32 sp = r15 - 0x8u;
    TcArgs args = {0};

    wr32(sp + 0x4u, param_1);
    wr32(sp, param_2);

    args.r[0] = param_2;
    args.r[1] = param_1;
    return tc_call(0x8c05f2ecu, &args);
}
