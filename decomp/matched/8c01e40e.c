#include "tc_rt.h"

u32 fn_8c01e40e(u32 param_1)
{
    TcArgs args = {0};
    u32 sp = 0x8cffe000u;
    u32 frame = sp - 0x1cu;
    u32 a1;
    u32 a2;
    u32 a3;
    u32 a4;
    u32 a5;
    u32 a6;
    u32 i;

    args.r[0] = param_1;

    a1 = tc_call(0x8c01ca2c, &args);
    wr32(frame + 0x0u, a1);
    a2 = tc_call(0x8c01ca2c, &args);
    wr32(frame + 0x4u, a2);
    a3 = tc_call(0x8c01ca2c, &args);
    wr32(frame + 0x8u, a3);
    a4 = tc_call(0x8c01ca2c, &args);
    wr32(frame + 0xcu, a4);
    a5 = tc_call(0x8c01ca2c, &args);
    wr32(frame + 0x10u, a5);
    a6 = tc_call(0x8c01ca2c, &args);
    wr32(frame - 0x4u, a6);
    wr32(frame - 0x8u, a5);

    args.r[0] = a1;
    args.r[1] = a2;
    args.r[2] = a3;
    args.r[3] = a4;
    for (i = 0u; i < 8u; i++) {
        args.s[i] = rd32(frame - 0x8u + 4u * i);
    }
    (void)tc_call(0x8c023454, &args);

    return 0;
}
