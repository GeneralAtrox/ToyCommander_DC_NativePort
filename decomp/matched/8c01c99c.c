#include "tc_rt.h"

void fn_8c01c99c(u32 param_r4)
{
    TcArgs args = { { 0, 0, 0, 0 }, { 0 }, { 0 }, { 0 } };
    u32 r0;

    args.r[0] = param_r4;
    r0 = tc_call(0x8c01ca2c, &args);

    args.r[0] = r0;
    (void)tc_call(0x8c02173e, &args);
}
