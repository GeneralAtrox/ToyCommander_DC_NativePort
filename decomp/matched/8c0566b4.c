#include "tc_rt.h"

void fn_8c0566b4(s32 param_1)
{
    TcArgs args = {{0, 0, 0, 0}, {0}};

    if (param_1 != 0) {
        if (rd32(0x8c0a7788) == 2) {
            args.r[0] = (u32)param_1;
            tc_call(0x8c058d26, &args);
        }
        args.r[0] = (u32)param_1;
        args.r[1] = 0x28;
        tc_call(0x8c04eed8, &args);
    }
}
