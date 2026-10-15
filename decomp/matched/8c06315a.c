#include "tc_rt.h"

void fn_8c06315a(u32 param_1, u32 param_2, u32 param_3)
{
    u32 sp = 0x8cffdfccu;
    TcArgs args;

    wr32(sp + 0x4, param_1);
    wr32(sp, param_2);
    wr32(sp + 0x8, param_3);

    args.r[0] = sp + 0xc;
    args.r[1] = rd32(sp + 0x8);
    args.r[2] = rd32(sp);
    tc_call(0x8c062874, &args);

    args.r[0] = rd32(sp + 0x4);
    args.r[1] = rd32(sp);
    args.r[2] = sp + 0xc;
    tc_call(0x8c06161c, &args);
}
