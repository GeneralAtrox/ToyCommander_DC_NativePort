#include "tc_rt.h"

u32 fn_8c01dfc8(u32 param_2)
{
    TcArgs args = {0};
    u32 sp = 0x8cffdfec;
    u32 a;
    u32 b;
    u32 c;
    f32 f;

    args.r[0] = param_2;
    a = tc_call(0x8c01ca2c, &args);
    wr32(sp, a);

    args.r[0] = param_2;
    b = tc_call(0x8c01ca2c, &args);
    wr32(sp + 4, b);

    args.r[0] = param_2;
    c = tc_call(0x8c01ca2c, &args);
    wr32(sp + 8, c);

    args.r[0] = param_2;
    f = tc_callf(0x8c01c0e8, &args);

    a = rd32(sp);
    b = rd32(sp + 4);
    c = rd32(sp + 8);
    args.r[0] = a;
    args.r[1] = b;
    args.r[2] = c;
    args.fr[0] = f;
    (void)tc_call(0x8c022cb4, &args);

    return 0;
}
