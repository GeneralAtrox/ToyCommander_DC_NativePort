#include "tc_rt.h"

u32 fn_8c04c79c(u32 param_1)
{
    TcArgs args = {0};

    args.r[0] = 0x8c0df2fc;
    args.r[1] = param_1;
    (void)tc_call(0x8c0682e4, &args);
    return 1;
}
