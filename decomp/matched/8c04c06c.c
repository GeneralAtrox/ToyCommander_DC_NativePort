#include "tc_rt.h"

u32 fn_8c04c06c(u32 param_1)
{
    TcArgs args = {{0, 0, 0, 0}, {0}};

    args.r[0] = param_1;

    (void)tc_call(0x8c06bd4cu, &args);

    return 0;
}
