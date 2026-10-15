#include "tc_rt.h"

static u32 call_r1(u32 target, u32 a0)
{
    TcArgs args = {{0, 0, 0, 0}, {0}};
    args.r[0] = a0;
    return tc_call(target, &args);
}

static u32 call_r2(u32 target, u32 a0, u32 a1)
{
    TcArgs args = {{0, 0, 0, 0}, {0}};
    args.r[0] = a0;
    args.r[1] = a1;
    return tc_call(target, &args);
}

s32 fn_8c063fe0(s32 param_1, s32 param_2)
{
    u32 p1 = (u32)param_1;
    u32 p2 = (u32)param_2;
    u32 ret0;
    u32 ret1;
    u32 ret2;
    u32 ret3;
    u32 arg4;
    u32 arg5;

    wr32(0x8c0a84b4, 0);
    wr32(0x8c0a84b8, 0);

    ret0 = call_r1(0x8c04f0cc, p1 * 96u);
    wr32(0x8c0fd670, ret0);
    if (ret0 == 0) {
        return 0;
    }

    ret1 = call_r1(0x8c04f0cc, p2 * 92u);
    wr32(0x8c0fd674, ret1);
    if (ret1 == 0) {
        return 0;
    }

    wr32(0x8c0a84b4, p1);
    wr32(0x8c0a84b8, p2);

    arg5 = rd32(0x8c0a84b4) * 96u;
    arg4 = rd32(0x8c0fd670);
    (void)call_r2(0x8c04eed8, arg4, arg5);

    arg5 = rd32(0x8c0a84b8) * 92u;
    arg4 = rd32(0x8c0fd674);
    (void)call_r2(0x8c04eed8, arg4, arg5);

    if (rd32(0x8c0fd67c) == 0) {
        ret2 = call_r1(0x8c04f116, 0x20u);
        wr32(0x8c0fd67c, ret2);
        if (ret2 == 0) {
            return 0;
        }
    }

    if (rd32(0x8c0fd678) == 0) {
        ret3 = call_r1(0x8c04f116, 0x10u);
        wr32(0x8c0fd678, ret3);
        if (ret3 == 0) {
            return 0;
        }
    }

    arg5 = rd32(0x8c0a84b8);
    arg4 = rd32(0x8c0a84b4);
    return (s32)(arg4 * 96u + arg5 * 92u);
}
