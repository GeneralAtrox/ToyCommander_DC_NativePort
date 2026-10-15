#include "tc_rt.h"

u32 fn_8c050744(s32 param_1, s32 param_2, s32 param_3, s32 param_4, u32 param_5)
{
    TcArgs args = {0};

    if (param_1 == 0 || param_2 == 0) {
        return 0;
    }

    wr32((u32)param_1 + 0x38u, (u32)param_2);

    args.r[0] = (u32)param_2;
    args.r[1] = (u32)param_3;
    args.r[2] = (u32)param_4;
    args.r[3] = param_5;
    (void)tc_call(0x8c06f1ecu, &args);

    if (param_3 != 0 && param_4 != 0) {
        TcArgs args2 = {0};
        args2.r[0] = (u32)param_1;
        args2.r[1] = param_5;
        (void)tc_call(0x8c05078cu, &args2);
    }

    return 1;
}
