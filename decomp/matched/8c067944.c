#include "tc_rt.h"

void fn_8c067944(s32 param_1, u32 param_2)
{
    TcArgs args = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}};
    u32 offset;

    wr8(param_2, 0);
    offset = (u32)param_1 * 0x5cu;
    args.r[0] = rd32(0x8c0ff0e4u + offset);
    args.r[1] = param_2;
    tc_call(0x8c0b0becu, &args);
}
