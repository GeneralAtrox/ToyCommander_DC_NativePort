#include "tc_rt.h"

u32 fn_8c01c2d0(u32 param_1)
{
    TcArgs args = {0};
    u32 first;
    u32 second;

    args.r[0] = param_1;
    first = tc_call(0x8c01ca2c, &args);
    args.r[0] = param_1;
    second = tc_call(0x8c01ca2c, &args);
    if (first == 0) {
        return 0;
    }
    if (second == 0) {
        return 0;
    }
    return 1;
}
