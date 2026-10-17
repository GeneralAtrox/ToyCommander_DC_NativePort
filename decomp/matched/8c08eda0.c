#include "tc_rt.h"

void fn_8c08eda0(u32 param_r4, u32 param_r5)
{
    TcArgs args = { { 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0 } };
    args.r[0] = param_r4;
    args.r[1] = param_r5;
    (void)tc_call(0x8c067ed8u, &args);
}
