#include "tc_rt.h"

void fn_8c05ba5a(u32 param_1, u32 param_2, u32 param_r5)
{
    TcArgs args = {0};

    if ((param_2 & 1) != 0) {
        args.r[0] = param_1;
        args.r[1] = param_r5;
        (void)tc_call(0x8c05b6ce, &args);
    }
    if ((param_2 & 2) != 0) {
        args.r[0] = param_1;
        (void)tc_call(0x8c05b87c, &args);
    }
    if ((param_2 & 4) != 0) {
        args.r[0] = param_1;
        (void)tc_call(0x8c060578, &args);
    }
}
