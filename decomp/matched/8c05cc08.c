#include "tc_rt.h"

void fn_8c05cc08(u32 param_1)
{
    TcArgs args = {0};
    u32 value;

    if (param_1 == 0) {
        return;
    }
    value = rd32(param_1);
    if (value == 0) {
        return;
    }
    args.r[0] = 0x8c0a7c10;
    args.r[1] = value;
    tc_call(0x8c06ea36, &args);
    wr32(param_1, 0);
}
