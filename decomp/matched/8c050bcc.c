#include "tc_rt.h"

u32 fn_8c050bcc(s32 param_1, s32 param_2, s32 param_3)
{
    TcArgs args = {{0}, {0}};

    if (param_1 == 0 || param_2 == 0 || param_3 == 0) {
        return 0;
    }
    args.r[0] = (u32)param_2;
    args.r[1] = (u32)param_3;
    tc_call(0x8c06fc14u, &args);
    wr32((u32)param_1 + 0x38u, (u32)param_2);
    args.r[0] = (u32)param_1;
    tc_call(0x8c050b6cu, &args);
    return 1;
}
