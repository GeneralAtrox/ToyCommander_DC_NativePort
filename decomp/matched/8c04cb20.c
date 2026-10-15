#include "tc_rt.h"

u32 fn_8c04cb20(u32 param_r4)
{
    TcArgs args = {0};
    args.r[0] = param_r4;
    return tc_call(0x8c04ca3c, &args);
}
