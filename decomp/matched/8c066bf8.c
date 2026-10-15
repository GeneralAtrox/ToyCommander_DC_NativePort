#include "tc_rt.h"

void fn_8c066bf8(s32 param_1)
{
    TcArgs args = {0};
    u32 r3;
    u32 r4;

    r3 = (u32)param_1;
    r4 = (u32)param_1;
    r4 = r4 << 1;
    r4 = r4 + r3;
    r4 = r4 << 2;
    r4 = r4 << 1;
    args.r[0] = rd32(0x8c0a88bcu + r4);
    tc_call(0x8c0bae40u, &args);
}
