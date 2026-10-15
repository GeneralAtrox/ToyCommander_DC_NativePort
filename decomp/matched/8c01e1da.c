#include "tc_rt.h"

u32 fn_8c01e1da(u32 param_r4)
{
    TcArgs args = {{param_r4, 0, 0, 0}, {0}};
    u32 r0;

    r0 = tc_call(0x8c01ca2c, &args);
    args.r[0] = r0;
    tc_call(0x8c02320a, &args);
    return 0;
}
