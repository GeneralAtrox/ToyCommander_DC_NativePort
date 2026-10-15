#include "tc_rt.h"

static TcArgs mk_args(u32 r4, u32 r5, u32 r6, u32 r7)
{
    TcArgs a = {
        { r4, r5, r6, r7 },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
        { 0u, 0u, 0u, 0u }
    };
    return a;
}

s32 fn_8c06e180(u32 param_1, s32 param_2, s32 param_3, u32 param_4)
{
    u32 r8 = param_1;
    u32 r9 = (u32)param_3;
    u32 r10 = (u32)param_2;
    u32 r12 = param_4;
    u32 r11;
    u32 r13;
    u32 t;
    TcArgs a;

    if (r10 == 1u) {
        if (r12 == 0u) {
            r12 = 50000u;
        }
        r11 = r12;
    } else {
        a = mk_args(r8, 0u, 0u, 0u);
        r11 = tc_call(0x8c04d07au, &a);
        if (r11 == 0u) {
            return 0;
        }
        if (r12 == 0u) {
            r12 = r11;
        } else if (r12 >= r11) {
            /* keep r12 */
        } else if (r9 != 0u) {
            return 0;
        } else {
            r12 = r11;
        }
    }

    a = mk_args(0x114u, 0u, 0u, 0u);
    r13 = tc_call(0x8c04f0ccu, &a);
    if (r13 == 0u) {
        return 0;
    }

    a = mk_args(0x114u, (u32)param_2, r9, r12);
    a.rlo[0] = r13;
    a.rlo[1] = r8;
    tc_call(0x8c067e88u, &a);

    if (r9 != 0u) {
        wr32(r13 + 260u, r9);
        wr32(r13 + 268u, 0u);
    } else {
        a = mk_args(r12 + 1u, (u32)param_2, r9, r12);
        t = tc_call(0x8c04f0ccu, &a);
        wr32(r13 + 260u, t);
        if (t == 0u) {
            a = mk_args(r13, (u32)param_2, r9, r12);
            tc_call(0x8c04f102u, &a);
            return 0;
        }
        wr32(r13 + 268u, 1u);
    }

    wr32(r13 + 256u, r12);
    wr32(r13 + 272u, r10);
    t = rd32(r13 + 260u);
    wr32(r13 + 264u, t);

    if (r10 != 1u) {
        a = mk_args(r8, rd32(r13 + 260u), r9, r12);
        t = tc_call(0x8c04ec28u, &a);
        if (t != r11) {
            if (rd32(r13 + 268u) != 0u) {
                a = mk_args(rd32(r13 + 260u), (u32)param_2, r9, r12);
                tc_call(0x8c04f102u, &a);
            }
            a = mk_args(r13, (u32)param_2, r9, r12);
            tc_call(0x8c04f102u, &a);
            return 0;
        }
    }

    return (s32)r13;
}
