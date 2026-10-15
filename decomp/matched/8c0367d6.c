#include "tc_rt.h"

void fn_8c0367d6(u32 param_1)
{
    TcArgs args = {0};

    args.r[0] = param_1;
    (void)tc_call(0x8c036790, &args);
}
