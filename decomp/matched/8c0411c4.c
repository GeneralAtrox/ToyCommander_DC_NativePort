#include "tc_rt.h"

s32 fn_8c0411c4(u32 param_1, u32 param_r4)
{
    TcArgs args = {0};
    u32 r0;
    u32 r2;
    u32 r3;
    u32 r6;

    args.r[0] = param_r4;
    args.r[1] = 0;
    r0 = tc_call(0x8c04cf18u, &args);
    r2 = r0;
    wr32(param_1, r0);
    if (r2 != 0) {
        args.r[0] = rd32(param_1);
        args.r[1] = rd32(param_1 + 4u);
        args.r[2] = 4;
        tc_call(0x8c04cfacu, &args);

        r2 = rd32(param_1 + 4u);
        r3 = rd32(r2);
        r3 = r3 >> 2;
        r3 = r3 - 1u;
        r6 = r3;
        wr32(param_1 + 8u, r3);
        args.r[1] = rd32(param_1 + 4u) + 4u;
        r6 = r6 << 2;
        args.r[2] = r6;
        args.r[0] = rd32(param_1);
        tc_call(0x8c04cfacu, &args);
    }
    return (s32)rd32(param_1);
}
