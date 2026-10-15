#include "tc_rt.h"

void fn_8c067966(s32 param_1, u32 param_2)
{
    TcArgs args = {0};
    u32 off;

    wr8(param_2, 0);
    off = (u32)param_1 * 0x5cu;
    args.r[0] = rd32(0x8c0ff0e4u + off);
    args.r[1] = param_2;
    (void)tc_call(0x8c0b0c1au, &args);
}
