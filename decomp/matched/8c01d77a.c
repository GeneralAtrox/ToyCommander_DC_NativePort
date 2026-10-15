#include "tc_rt.h"

u32 fn_8c01d77a(u32 param_2)
{
    TcArgs args = {{0, 0, 0, 0}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};
    u32 r0_ca2c;
    f32 fr0_c0e8;

    args.r[0] = param_2;
    r0_ca2c = tc_call(0x8c01ca2c, &args);

    args.r[0] = param_2;
    fr0_c0e8 = tc_callf(0x8c01c0e8, &args);

    args.r[0] = r0_ca2c;
    args.fr[0] = fr0_c0e8;
    tc_call(0x8c01f002, &args);

    return 0;
}
