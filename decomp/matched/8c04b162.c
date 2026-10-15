#include "tc_rt.h"

void fn_8c04b162(s32 param_1)
{
    TcArgs args = {0};
    u32 sp = 0x8cffe000u - 4u;
    u32 i;

    wr32(sp, (u32)param_1);
    if (param_1 == 0) {
        return;
    }

    args.r[0] = 0x8c0a755cu;
    args.r[1] = rd32(sp);
    for (i = 0; i < 8; i++) {
        args.s[i] = rd32(0x8cffe000u + 4u * i);
    }
    (void)tc_call(0x8c06ea36u, &args);
}
