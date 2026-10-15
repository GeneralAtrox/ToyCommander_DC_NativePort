#include "tc_rt.h"

void fn_8c04f102(s32 param_1)
{
    TcArgs args = {{0}};
    u8 b;

    if (param_1 == 0) {
        return;
    }
    b = rd8((u32)param_1 - 1u);
    args.r[0] = (u32)param_1 - (u32)(s32)(s8)b;
    tc_call(0x8c0b3fac, &args);
}
