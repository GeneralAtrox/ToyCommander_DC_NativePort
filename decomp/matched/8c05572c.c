#include "tc_rt.h"

u32 fn_8c05572c(u32 param_1)
{
    TcArgs args = {0};
    u32 r2;

    if (param_1 == 0) {
        return 0;
    }
    r2 = rd32(param_1);
    if (r2 == 0) {
        return 0;
    }
    args.r[0] = 0x8c0fc5dc;
    args.r[1] = param_1;
    args.r[2] = 0x824;
    tc_call(0x8c04efa8, &args);
    return 1;
}
