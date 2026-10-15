#include "tc_rt.h"

void fn_8c050fc0(s32 param_1)
{
    TcArgs args1 = { { 0u, 0u, 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
    TcArgs args2 = { { 0u, 0u, 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
    u32 base = (u32)param_1;

    args1.r[0] = base + 0xcu;
    args1.r[1] = 0x8u;
    (void)tc_call(0x8c04eed8u, &args1);

    args2.r[0] = base;
    args2.r[1] = 0xcu;
    (void)tc_call(0x8c04eed8u, &args2);

    wrf32(base + 0x14u, 1.0f);
}
