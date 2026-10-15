#include "tc_rt.h"

s32 fn_8c05a7dc(u32 param_r4)
{
    TcArgs args = {0};
    u32 result;

    args.r[0] = param_r4;
    args.r[1] = 0x70000008u;
    result = tc_call(0x8c077ab2u, &args);
    if (result != 0) {
        return (s32)result;
    }
    return 0;
}
