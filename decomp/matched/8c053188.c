#include "tc_rt.h"

void fn_8c053188(s32 param_1, u32 param_r5)
{
    u32 r4 = (u32)param_1;
    TcArgs args = {0};

    if (r4 == 0) {
        r4 = rd32(0x8c0fc384u);
    }
    if (rd32(r4 + 8u) != 0xffffffffu) {
        args.r[0] = r4;
        args.r[1] = param_r5;
        (void)tc_call(0x8c0748f2u, &args);
    }
}
