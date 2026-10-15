#include "tc_rt.h"

u32 fn_8c04aa3c(u32 param_1, u32 param_2)
{
    TcArgs args = { { param_2, param_1 }, { 0 } };
    u32 r;

    r = tc_call(0x8c06b8d0, &args);
    if (r != 0) {
        return 1;
    }
    args.r[0] = param_2;
    args.r[1] = param_1;
    return tc_call(0x8c06ae88, &args);
}
