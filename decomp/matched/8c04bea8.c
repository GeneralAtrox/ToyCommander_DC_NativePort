#include "tc_rt.h"

void fn_8c04bea8(u32 param_r4)
{
    TcArgs args = {0};
    u32 r0;

    args.r[0] = param_r4;
    r0 = tc_call(0x8c04b1e0, &args);
    if (r0 != 0) {
        args.r[0] = r0;
        (void)tc_call(0x8c04be42, &args);
    }
}
