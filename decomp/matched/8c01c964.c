#include "tc_rt.h"

void fn_8c01c964(u32 param_r4)
{
    TcArgs args = {{0}, {0}, {0}, {0}};
    TcArgs tail = {{0}, {0}, {0}, {0}};
    u32 result;

    args.r[0] = param_r4;
    result = tc_call(0x8c01ca2c, &args);

    tail.r[0] = result;
    tc_call(0x8c02122a, &tail);
}
