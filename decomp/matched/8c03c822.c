#include "tc_rt.h"

void fn_8c03c822(s32 param_4)
{
    TcArgs args = {0};

    args.r[0] = rd32((u32)param_4 + 0x88u);
    args.r[1] = (u32)param_4;
    tc_call(0x8c03bf3c, &args);
}
