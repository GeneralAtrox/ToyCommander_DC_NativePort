#include "tc_rt.h"

void fn_8c04bfb2(s32 param_1)
{
    TcArgs args;

    wr32(0x8c0a7558, (u32)param_1);
    if (param_1 != 0) {
        return;
    }
    args.r[0] = (u32)param_1;
    args.r[1] = 0x8c0a7558;
    args.r[2] = 0;
    args.r[3] = 0;
    args.fr[0] = 0.0f;
    args.fr[1] = 0.0f;
    args.fr[2] = 0.0f;
    args.fr[3] = 0.0f;
    args.fr[4] = 0.0f;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;
    (void)tc_call(0x8c04b23c, &args);
    return;
}
