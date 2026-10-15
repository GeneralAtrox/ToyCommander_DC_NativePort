#include "tc_rt.h"

void fn_8c01a9c2(s32 param_r5)
{
    TcArgs args = {{0}};
    u32 r0 = 0x88;

    args.r[0] = rd32((u32)param_r5 + r0);
    (void)tc_call(0x8c01a5ccu, &args);
}
