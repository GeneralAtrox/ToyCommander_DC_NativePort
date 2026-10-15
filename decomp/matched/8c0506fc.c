#include "tc_rt.h"

u32 fn_8c0506fc(s32 param_1, s32 param_2, s32 param_3, u32 param_4)
{
    TcArgs args = {0};
    TcArgs args2 = {0};

    if ((u32)param_1 == 0 || (u32)param_2 == 0) {
        return 0;
    }

    wr32((u32)param_1 + 0x38, (u32)param_2);
    wr32((u32)param_2 + 0x4c, param_4);

    args.r[0] = (u32)param_2;
    args.r[1] = (u32)param_3;
    args.r[2] = param_4;
    args.r[3] = param_4;
    tc_call(0x8c06f172, &args);

    if (param_3 != 0) {
        args2.r[0] = (u32)param_1;
        args2.r[1] = param_4;
        tc_call(0x8c05078c, &args2);
    }

    return 1;
}
