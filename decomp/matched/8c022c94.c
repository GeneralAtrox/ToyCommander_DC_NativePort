#include "tc_rt.h"

void fn_8c022c94(s32 param_1)
{
    TcArgs args = {0};
    u32 result;

    if (param_1 > 0) {
        args.r[0] = (u32)param_1;
        result = tc_call(0x8c040fd0u, &args);
        wr32(0x8c0a5a68u, result);
        wr32(0x8c0a5a64u, result);
    }
}
