#include "tc_rt.h"

u32 fn_8c01d578(u32 param_1)
{
    TcArgs args = {{0}, {0}, {0}, {0}};
    u32 sp = 0x8cffe000u;
    u32 r0_a;
    u32 r0_b;
    u32 r0_c;
    u32 r0_d;

    args.r[0] = param_1;
    r0_a = tc_call(0x8c01ca2c, &args);
    wr32(sp - 0x14u, r0_a);

    args.r[0] = param_1;
    r0_b = tc_call(0x8c01ca2c, &args);
    wr32(sp - 0x10u, r0_b);

    args.r[0] = param_1;
    r0_c = tc_call(0x8c01ca2c, &args);
    wr32(sp - 0xcu, r0_c);

    args.r[0] = param_1;
    r0_d = tc_call(0x8c01ca2c, &args);

    wr32(sp - 0x18u, 0);
    args.r[0] = r0_a;
    args.r[1] = r0_b;
    args.r[2] = r0_d;
    args.r[3] = r0_c;
    args.s[0] = 0;
    (void)tc_call(0x8c022116, &args);

    return 0;
}
