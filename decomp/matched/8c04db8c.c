#include "tc_rt.h"

s32 fn_8c04db8c(u32 param_1, s32 param_2, u32 param_3)
{
    TcArgs args;
    s32 r13;
    u32 r0;

    r13 = param_2;
    if (param_2 < 0) {
        r13 = (s32)((u32)param_2 + 2047u);
    }
    r13 = r13 >> 11;

    if (r13 != 0) {
        args = (TcArgs){0};
        args.r[0] = param_1;
        args.r[1] = (u32)r13;
        args.r[2] = param_3;
        r0 = tc_call(0x8c0b288eu, &args);
        if (r0 != 0) {
            return 0;
        }

        args = (TcArgs){0};
        args.r[0] = param_1;
        args.r[1] = 1u;
        args.r[2] = rd32(0x8c0df82cu);
        r0 = tc_call(0x8c0b2932u, &args);
        if (r0 != 0) {
            return 0;
        }
    }

    r13 = (s32)((u32)r13 << 11);
    wr32(0x8c0a7594u, (u32)param_2 - (u32)r13);
    if (param_2 < 0) {
        wr32(0x8c0a7594u, rd32(0x8c0a7594u) + 2047u);
    }

    args = (TcArgs){0};
    args.r[0] = param_1;
    r0 = tc_call(0x8c0b28dau, &args);
    return (s32)((r0 << 11) + rd32(0x8c0a7594u));
}
