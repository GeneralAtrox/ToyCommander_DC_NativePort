#include "tc_rt.h"

u32 fn_8c04d04c(u32 param_r4, u32 param_r5, u32 param_r6)
{
    TcArgs args = {0};
    u32 r7;

    if (rd32(0x8c0a7588) != 0) {
        return 0;
    }
    if (rd32(0x8c0a758c) != 0) {
        r7 = 0;
    } else {
        args.r[0] = param_r4;
        args.r[1] = param_r5;
        args.r[2] = param_r6;
        r7 = tc_call(0x8c06f120, &args);
    }
    return r7;
}
