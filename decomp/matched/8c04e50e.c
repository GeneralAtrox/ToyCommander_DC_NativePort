#include "tc_rt.h"

void fn_8c04e50e(u32 param_r4)
{
    TcArgs args = {{0}};
    args.r[0] = param_r4;
    (void)tc_call(0x8c06e298u, &args);
}
