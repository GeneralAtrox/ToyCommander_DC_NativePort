#include "tc_rt.h"

u32 fn_8c01c2a4(u32 param_1)
{
    TcArgs args = {0};
    u32 result1;
    u32 result2;

    args.r[0] = param_1;
    result1 = tc_call(0x8c01ca2c, &args);
    args.r[0] = param_1;
    result2 = tc_call(0x8c01ca2c, &args);
    if (result1 != 0 || result2 != 0) {
        return 1;
    }
    return 0;
}
