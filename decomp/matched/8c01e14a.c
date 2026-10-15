#include "tc_rt.h"

u32 fn_8c01e14a(u32 param_r4)
{
    TcArgs args1 = {{0}, {0}, {0}, {0}};
    TcArgs args2 = {{0}, {0}, {0}, {0}};

    args1.r[0] = param_r4;
    args2.fr[0] = tc_callf(0x8c01c0e8u, &args1);
    (void)tc_call(0x8c0230c6u, &args2);
    return 0;
}
