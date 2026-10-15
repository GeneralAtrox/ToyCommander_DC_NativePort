#include "tc_rt.h"

u32 fn_8c022634(s32 param_1, s32 param_2)
{
    TcArgs args = {0};
    u32 result;

    if (param_2 >= 1) {
        args.r[0] = (u32)param_2;
        args.r[1] = (u32)param_2;
        result = tc_call(0x8c040e98, &args);
        if (result != 0) {
            wr32((u32)param_1 + 0x10, result);
            args.r[0] = (u32)param_1;
            args.r[1] = 0;
            args.r[2] = 0;
            args.r[3] = 0;
            tc_call(0x8c014e6c, &args);
            return 1;
        }
    }
    return 0;
}
