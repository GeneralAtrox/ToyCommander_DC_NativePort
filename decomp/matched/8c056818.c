#include "tc_rt.h"

u32 fn_8c056818(s32 param_1, u32 param_r4)
{
    TcArgs args = {0};

    if (param_1 == 0) {
        return 0;
    }
    args.r[0] = param_r4;
    args.r[1] = (u32)param_1;
    args.r[2] = 0x000e1000;
    return tc_call(0x8c04ed54, &args);
}
