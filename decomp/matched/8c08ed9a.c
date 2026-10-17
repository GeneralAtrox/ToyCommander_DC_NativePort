#include "tc_rt.h"

void fn_8c08ed9a(u32 param_r4, u32 param_r5, u32 param_r6)
{
    TcArgs args = {{0, 0, 0, 0}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    args.r[0] = param_r4;
    args.r[1] = param_r5;
    args.r[2] = param_r6;
    (void)tc_call(0x8c068208u, &args);
}
