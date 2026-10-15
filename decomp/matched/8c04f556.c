#include "tc_rt.h"

void fn_8c04f556(u32 param_1)
{
    u32 base = param_1;
    TcArgs args = {0};
    u32 result;

    if (base == 0) {
        base = 0x8c0fc0ec;
    }
    wr32(base + 4, 0);
    args.r[0] = param_1;
    result = tc_call(0x8c0b497e, &args);
    wr32(base, result);
}
