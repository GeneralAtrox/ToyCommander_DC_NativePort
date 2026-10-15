#include "tc_rt.h"

void fn_8c0474c8(s32 param_1)
{
    u32 r4 = (u32)param_1;
    u32 r5 = rd32(r4 + 0x108);
    u32 r3 = rd32(r5 + 0x34);
    TcArgs args = {0};

    if (r3 == 0) {
        return;
    }
    args.r[0] = r4;
    args.r[1] = 2;
    tc_call(0x8c03579c, &args);
}
