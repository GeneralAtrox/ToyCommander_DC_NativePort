#include "tc_rt.h"

void fn_8c0468d6(s32 param_1)
{
    TcArgs args = {0};
    u32 flags;

    args.r[0] = (u32)param_1;
    args.r[1] = 1;
    (void)tc_call(0x8c03579c, &args);

    flags = rd32((u32)param_1 + 0x64);
    if ((flags & 0x10) == 0) {
        args.r[0] = (u32)param_1 + 0xa4;
        (void)tc_call(0x8c044156, &args);
    } else {
        wr32((u32)param_1 + 0xa4 + 0x8, 0xffffffffu);
    }

    args.r[0] = (u32)param_1;
    args.r[1] = 2;
    (void)tc_call(0x8c03579c, &args);
}
