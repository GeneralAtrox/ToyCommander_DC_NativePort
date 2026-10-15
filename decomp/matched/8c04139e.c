#include "tc_rt.h"

s32 fn_8c04139e(u32 param_1, u32 param_2, s32 param_3)
{
    TcArgs args = {0};
    u32 r0;
    u32 r1;
    u32 r10;
    s32 r11;

    args.r[0] = param_1;
    args.r[1] = param_2;
    args.r[2] = 0x8c0d6478u;
    args.s[0] = param_1;
    r0 = tc_call(0x8c041202u, &args);
    if (r0 == 0) {
        args.r[0] = 0x8c09fbd0u;
        args.r[1] = 0x20au;
        args.s[0] = 0x8c09fc50u;
        args.s[1] = param_2;
        args.s[2] = param_1;
        (void)tc_call(0x8c0163e6u, &args);
        return 0;
    }

    r10 = rd32(0x8c0d6478u);
    r1 = rd32(0x8c0d6450u);
    if ((u32)param_3 + r10 >= r1) {
        r1 = rd32(0x8c0d6474u);
        r10 = ((u32)param_3 + r10) - r1;
        args.r[0] = 0x8c09fbd0u;
        args.r[1] = 0x1ffu;
        args.s[0] = 0x8c09fbfcu;
        args.s[1] = r10;
        args.s[2] = param_1;
        (void)tc_call(0x8c0163e6u, &args);
    }

    args.r[0] = param_1;
    args.r[1] = 0x8c0d6478u;
    args.r[2] = (u32)param_3;
    args.s[0] = param_1;
    r11 = (s32)tc_call(0x8c04126cu, &args);
    if (r11 == 0) {
        args.r[0] = 0x8c09fbd0u;
        args.r[1] = 0x205u;
        args.s[0] = 0x8c09fc2cu;
        args.s[1] = param_2;
        args.s[2] = param_1;
        (void)tc_call(0x8c0163e6u, &args);
    }
    return r11;
}
