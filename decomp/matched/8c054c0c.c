#include "tc_rt.h"

void fn_8c054c0c(s32 param_1, s32 param_2, u32 param_r6)
{
    TcArgs args;
    u32 a;
    u32 b;

    a = rd32((u32)param_1 + 0xc);
    if (a == 0xffffffffu || a == 0xfffffffeu) {
        return;
    }
    b = rd32((u32)param_2 + 0xc);
    if (b == 0xffffffffu || b == 0xfffffffeu) {
        return;
    }
    args.r[0] = (u32)param_1;
    args.r[1] = (u32)param_2;
    args.r[2] = param_r6;
    args.r[3] = b;
    tc_call(0x8c054830u, &args);
    return;
}
