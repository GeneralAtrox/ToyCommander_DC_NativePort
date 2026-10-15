#include "tc_rt.h"

u32 fn_8c01e2c4(u32 param_2)
{
    TcArgs args = { { 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0, 0, 0 } };
    u32 a;
    f32 f;

    args.r[0] = param_2;
    a = tc_call(0x8c01ca2c, &args);

    args.r[0] = param_2;
    f = tc_callf(0x8c01c0e8, &args);

    args.r[0] = a;
    args.fr[0] = f;
    (void)tc_call(0x8c020ce0, &args);

    return 0;
}
