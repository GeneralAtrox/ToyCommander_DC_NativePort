#include "tc_rt.h"

s32 fn_8c01c6ee(u32 param_r4)
{
    TcArgs args = { { param_r4, 0u, 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }, { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u }, { 0u, 0u, 0u, 0u } };
    u32 r0;

    r0 = tc_call(0x8c01ca2c, &args);
    args.r[0] = r0;
    return (s32)tc_call(0x8c0204fc, &args);
}
