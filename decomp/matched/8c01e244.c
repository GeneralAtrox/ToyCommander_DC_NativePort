#include "tc_rt.h"

u32 fn_8c01e244(u32 param_1)
{
    TcArgs args = {0};
    u32 sp = 0x8cffe000u - 0x14u;
    u32 a;
    f32 fb;
    u32 c;
    f32 fd;

    args.r[0] = param_1;
    a = tc_call(0x8c01ca2c, &args);
    wr32(sp, a);

    args.r[0] = param_1;
    fb = tc_callf(0x8c01c0e8, &args);
    wrf32(sp + 4, fb);

    args.r[0] = param_1;
    c = tc_call(0x8c01ca2c, &args);
    wr32(sp + 8, c);

    args.r[0] = param_1;
    fd = tc_callf(0x8c01c0e8, &args);

    args.r[0] = a;
    args.r[1] = c;
    args.fr[0] = fb;
    args.fr[1] = fd;
    (void)tc_call(0x8c020c48, &args);
    return 0;
}
