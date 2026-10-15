#include "tc_rt.h"

void fn_8c05cc2a(s32 param_1)
{
    TcArgs args = {0};
    if (param_1 != 0) {
        args.r[0] = (u32)param_1 + 0x34u;
        (void)tc_call(0x8c05cc08u, &args);
    }
}
