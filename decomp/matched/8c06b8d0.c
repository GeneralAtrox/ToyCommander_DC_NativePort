#include "tc_rt.h"

static TcArgs make_args(u32 r4, u32 r5, u32 r6)
{
    TcArgs a = { { 0, 0, 0, 0 }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }, { 0, 0, 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0 } };
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    return a;
}

u32 fn_8c06b8d0(u32 param_1, s32 param_2)
{
    u32 r11 = (u32)param_2;
    u32 r12 = param_1;
    u32 r13 = 0;
    u32 r0;
    TcArgs a;

    if (r12 == 0) {
        return 0;
    }

    if (rd32(0x8c0da2b0u) != 0) {
        r13 = r12;
    } else {
        if (rd8(r12) == 0) {
            return 0;
        }
        a = make_args(r12, r11, 0);
        r13 = tc_call(0x8c04ead0u, &a);
        if (r13 == 0) {
            a = make_args(r12, r11, 0);
            r0 = tc_call(0x8c06b896u, &a);
            a = make_args(r0, r11, 0);
            r13 = tc_call(0x8c04ead0u, &a);
            if (r13 == 0) {
                return 0;
            }
        }
    }

    a = make_args(r13, r11, 0);
    r0 = tc_call(0x8c06b6a8u, &a);
    if (r0 != 0) {
        a = make_args(r11 + 0x14u, r11 + 0xcu, r11);
        (void)tc_call(0x8c049ec6u, &a);
        if (rd32(r11 + 0xcu) != 0) {
            if (rd32(0x8c0da2b0u) == 0) {
                a = make_args(r13, 0, 0);
                (void)tc_call(0x8c04f102u, &a);
            }
            return 1;
        }
    }

    if (r13 != 0 && rd32(0x8c0da2b0u) == 0) {
        a = make_args(r13, 0, 0);
        (void)tc_call(0x8c04f102u, &a);
    }
    return 0;
}
