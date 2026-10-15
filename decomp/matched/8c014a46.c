#include "tc_rt.h"

void fn_8c014a46(u32 param_1, u32 param_2, u32 param_3, u32 param_4)
{
    TcArgs args = {0};
    u32 result;
    u32 global;

    args.r[0] = param_2;
    args.r[1] = param_3;
    args.r[2] = param_4;
    args.r[3] = param_4;
    result = tc_call(0x8c014984, &args);
    wr32(param_1 + 4, 500);
    global = rd32(0x8c0a76c4);
    wr32(param_1 + 8, global);
    wr32(param_1, result);
}
