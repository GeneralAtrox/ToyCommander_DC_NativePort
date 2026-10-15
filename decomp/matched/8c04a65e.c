#include "tc_rt.h"

void fn_8c04a65e(s32 param_1)
{
    TcArgs args = { { 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0, 0, 0 } };
    u32 addr = 0x8c0d99a8u + (u32)param_1 * 0x24u;

    args.r[0] = addr;
    args.r[1] = 0x24u;
    tc_call(0x8c04eed8u, &args);
}
