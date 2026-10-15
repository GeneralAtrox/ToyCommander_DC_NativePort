#include "tc_rt.h"

s32 fn_8c04d2c4(u32 param_1, u32 param_2)
{
    TcArgs args = { { 0 }, { 0 }, { 0 }, { 0 } };
    u32 sp = 0x8cffe000u - 0x118u;
    u32 r2;
    u32 r3;
    u32 r4;

    wr32(sp, param_1);

    args.r[0] = sp + 4u;
    args.r[1] = 0x10cu;
    tc_call(0x8c04eed8u, &args);

    args.r[0] = rd32(sp);
    args.r[1] = sp + 4u;
    r4 = tc_call(0x8c06eee0u, &args);

    if (r4 != 0xffffffffu) {
        r3 = rd32(sp + 8u);
        wr32(param_2, r3);
        r2 = rd32(sp + 4u);
        wr32(param_2 + 0x10u, r2);

        args.r[0] = r4;
        args.r[1] = sp + 4u;
        args.rlo[0] = param_2 + 0x14u;
        args.rlo[1] = sp + 0xcu;
        args.rlo[2] = r2;
        args.rlo[3] = r3;
        tc_call(0x8c067e88u, &args);
    }

    return (s32)r4;
}
