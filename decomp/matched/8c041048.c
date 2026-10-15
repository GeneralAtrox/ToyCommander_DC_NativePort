#include "tc_rt.h"

void fn_8c041048(u32 param_r4)
{
    TcArgs args = { { 0u, 0u, 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };

    args.r[0] = param_r4;
    args.r[1] = 0x8c040e98u;
    args.r[2] = 0u;
    args.r[3] = 0x8c040f16u;
    args.s[0] = 0u;
    args.s[1] = 0x8c05c62au;
    (void)tc_call(0x8c05c710u, &args);
}
