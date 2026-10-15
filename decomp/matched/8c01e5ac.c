#include "tc_rt.h"

u32 fn_8c01e5ac(u32 param_1)
{
    TcArgs args = { { param_1, 0u, 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
    u32 first;
    u32 second;

    first = tc_call(0x8c01ca2cu, &args);
    args.r[0] = param_1;
    second = tc_call(0x8c01ca2cu, &args);
    args.r[0] = first;
    args.r[1] = second;
    (void)tc_call(0x8c023710u, &args);
    return 0;
}
