#include "tc_rt.h"

void fn_8c02130a(s32 param_1, s32 param_2)
{
    TcArgs args_018bd0 = {0};
    TcArgs args_01ea4a = {0};
    TcArgs args_04472a = {0};
    u32 p1 = (u32)param_1;
    u32 r1;
    u32 g;
    u32 b;
    u32 c;
    u32 d;
    u32 e;
    u32 f;
    u32 v;
    u32 flag;
    u32 s0;
    u32 s1;
    u32 s2;

    /* mov.l r5,@r15 (delay slot of bt/s, always executed) */
    wr32(0x8cffdff0u, (u32)param_2);
    if (p1 == 0u) {
        return;
    }
    if (param_2 == 0) {
        return;
    }

    if (p1 == 0xffffffffu) {
        p1 = rd32(0x8c0a72bcu);
    }

    g = rd32(0x8c0c78a0u);
    b = rd32(g + 456u);
    c = rd32(b + (p1 - 1u) * 4u);
    d = rd32(rd32(c + 256u));
    if ((s32)d < 2) {
        return;
    }

    args_018bd0.r[0] = (u32)param_2;
    r1 = tc_call(0x8c018bd0u, &args_018bd0);

    d = rd32(rd32(c + 256u));
    if ((s32)d >= 5) {
        e = rd32(c + 264u);
        v = rd32(e + 0x30u);
        if ((v & 1u) != 0u) {
            wr32(e + 0x30u, rd32(e + 0x30u) & 0xfffffffeu);
            flag = 1u;
        } else {
            flag = 0u;
        }
        s0 = rd32(r1 + 0x24u);
        s1 = rd32(r1 + 0x28u);
        wr32(e + 0x24u, s0);
        wr32(e + 0x28u, s1);
        s2 = rd32(r1 + 0x2cu);
        wr32(e + 0x2cu, s2);
        if (flag != 0u) {
            args_01ea4a.r[0] = e;
            args_01ea4a.r[1] = 1u;
            tc_call(0x8c01ea4au, &args_01ea4a);
        }
    } else {
        f = rd32(c + 264u);
        s0 = rd32(r1 + 0x24u);
        s1 = rd32(r1 + 0x28u);
        wr32(f + 0x24u, s0);
        wr32(f + 0x28u, s1);
        s2 = rd32(r1 + 0x2cu);
        wr32(f + 0x2cu, s2);
    }

    args_04472a.r[0] = c + 164u;
    tc_call(0x8c04472au, &args_04472a);
    return;
}
