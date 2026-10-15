#include "tc_rt.h"

u32 fn_8c04ace2(u32 param_r4)
{
    TcArgs args = { { param_r4, 0, 0, 0 }, { 0 } };
    u32 r0;

    r0 = tc_call(0x8c04acc0, &args);
    if (r0 == 0xffffffffu) {
        return 0;
    }
    args.r[0] = r0;
    return tc_call(0x8c04a628, &args);
}
