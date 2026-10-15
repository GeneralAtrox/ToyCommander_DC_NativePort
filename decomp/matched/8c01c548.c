#include "tc_rt.h"

u32 fn_8c01c548(u32 param_r4)
{
    TcArgs args = {0};
    u32 r13;
    u32 r0_068220;

    args.r[0] = param_r4;
    r13 = tc_call(0x8c01ca2c, &args);
    if (r13 == 0) {
        return 0;
    }

    args.rlo[0] = r13;
    r0_068220 = tc_call(0x8c068220, &args);

    args.rlo[0] = r13;
    args.rlo[1] = r0_068220;
    return tc_call(0x8c067dc0, &args);
}
