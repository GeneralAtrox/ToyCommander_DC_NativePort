#include "tc_rt.h"

void fn_8c055766(s32 param_1)
{
    TcArgs args = {{0, 0, 0, 0}, {0}};

    if (param_1 != 0) {
        args.r[0] = (u32)param_1;
        args.r[1] = 0x8c0fc5dc;
        args.r[2] = 0x00000824;
        (void)tc_call(0x8c04efa8, &args);
    }
}
