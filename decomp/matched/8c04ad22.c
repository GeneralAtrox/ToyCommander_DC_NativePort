#include "tc_rt.h"

void fn_8c04ad22(u32 param_r4)
{
    TcArgs args = {0};
    u32 idx;

    args.r[0] = param_r4;
    idx = tc_call(0x8c04acc0u, &args);
    if (idx != 0xffffffffu) {
        args.r[0] = idx;
        tc_call(0x8c04a65eu, &args);
        args.r[0] = idx;
        tc_call(0x8c04a6c6u, &args);
        wr32(0x8c0da2b4u + (idx << 2), 0xffffffffu);
    }
}
