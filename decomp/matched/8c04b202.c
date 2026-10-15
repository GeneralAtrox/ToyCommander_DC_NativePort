#include "tc_rt.h"

void fn_8c04b202(u32 param_r4)
{
    TcArgs args = {{0, 0, 0, 0}, {0}};
    u32 result;

    args.r[0] = param_r4;
    result = tc_call(0x8c04b1e0, &args);
    if (result != 0) {
        args.r[0] = result;
        tc_call(0x8c04b17a, &args);
        return;
    }
    return;
}
