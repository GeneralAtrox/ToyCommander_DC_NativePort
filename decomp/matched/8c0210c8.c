#include "tc_rt.h"

void fn_8c0210c8(s32 param_1, u32 param_r5)
{
    u32 r1;
    u32 r3;
    u32 r5;
    TcArgs args = {0};

    if (param_1 < 0 || param_1 >= 4) {
        return;
    }
    r1 = rd32(0x8c0a5ac4u);
    if (r1 == 0) {
        args.r[0] = (u32)param_1;
        args.r[1] = param_r5;
        r5 = tc_call(0x8c03ffa8u, &args);
    } else {
        r5 = 0x8c0d5904u + (u32)param_1 * 620u;
    }
    r3 = rd32(0x8c0a76c4u);
    wr32(r5 + 280u, r3);
}
