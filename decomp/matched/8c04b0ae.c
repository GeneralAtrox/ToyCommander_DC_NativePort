#include "tc_rt.h"

u32 fn_8c04b0ae(u32 param_1)
{
    TcArgs args = {0};
    u32 r13;

    r13 = param_1;
    if (r13 == 0) {
        return 0;
    }
    if (rd8(r13) == 0) {
        return 0;
    }
    args.r[0] = 0x8c0a755c;
    args.r[1] = r13;
    args.r[2] = 0;
    return tc_call(0x8c06e9b0, &args);
}
