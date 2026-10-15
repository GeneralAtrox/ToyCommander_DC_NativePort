#include "tc_rt.h"

void fn_8c04a6c6(s32 param_1)
{
    u32 r3;
    u32 r4;
    TcArgs args = { { 0u, 0x24u, 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };

    r3 = (u32)param_1;
    r4 = (u32)param_1;
    r4 = r4 << 2;
    r4 = r4 << 1;
    r4 = r4 + r3;
    r4 = r4 << 2;
    r4 = r4 + 0x8c0d99a8u;

    args.r[0] = r4;
    args.r[1] = 0x24u;
    tc_call(0x8c04eed8u, &args);
}
