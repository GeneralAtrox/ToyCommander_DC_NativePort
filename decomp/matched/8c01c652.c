#include "tc_rt.h"

u32 fn_8c01c652(u32 param_r4)
{
    TcArgs args = {0};
    u32 r5;

    args.r[0] = param_r4;
    r5 = tc_call(0x8c01ca2c, &args);
    if (r5 == 0) {
        return 0xffffffff;
    }
    args.r[0] = rd32(0x8c0a72bc);
    args.r[1] = r5;
    return tc_call(0x8c033d1c, &args);
}
