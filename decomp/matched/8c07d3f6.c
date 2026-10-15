#include "tc_rt.h"

static TcArgs targs(u32 r4, u32 r5, u32 r6, u32 r7, f32 fr4, f32 fr5)
{
    TcArgs a;
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = 0.0f;
    a.fr[3] = 0.0f;
    a.fr[4] = 0.0f;
    a.fr[5] = 0.0f;
    a.fr[6] = 0.0f;
    a.fr[7] = 0.0f;
    a.s[0] = 0u;
    a.s[1] = 0u;
    a.s[2] = 0u;
    a.s[3] = 0u;
    a.s[4] = 0u;
    a.s[5] = 0u;
    a.s[6] = 0u;
    a.s[7] = 0u;
    a.rlo[0] = 0u;
    a.rlo[1] = 0u;
    a.rlo[2] = 0u;
    a.rlo[3] = 0u;
    return a;
}

u32 fn_8c07d3f6(s32 param_2)
{
    u32 sp = 0x8cffdfd0u;
    u32 r13 = (u32)param_2;
    u32 r12 = 0u;
    u32 r11 = 0u;
    u32 r9 = 0u;
    u32 r8 = 0u;
    u32 t;
    u32 r0;
    f32 f2;
    f32 f3;
    f32 f4;
    f32 f5;
    TcArgs a;

    if (r13 == 0u) {
        return 0u;
    }

    t = rd32(0x8c1128c8u);
    if (r13 == t) {
        wr32(0x8c0ad6b8u, 0xffffffffu);
        wr32(0x8c1128c8u, r11);
    }
    wr32(r13 + 0x5cu, rd32(r13 + 0x5cu) & 0xfffffbffu);
    wr32(0x8c1128ccu, 1u);
    if ((rd32(r13 + 0x5cu) & 0x10000u) == 0u) {
        return 0u;
    }

    a = targs(r13, 0x70000004u, 0u, 0u, 0.0f, 0.0f);
    r0 = tc_call(0x8c077098u, &a);
    if (r0 == 0u) {
        return 0u;
    }

    a = targs(r13, 0x70000001u, 0u, 0u, 0.0f, 0.0f);
    r12 = tc_call(0x8c077098u, &a);

    t = rd32(r12 + 0x20u);
    if (t != 0u) {
        a = targs(rd32(r12 + 0x20u), 0u, 0u, 0u, 0.0f, 0.0f);
        tc_call(0x8c04f102u, &a);
        wr32(r12 + 0x20u, r11);
    }

    t = rd32(r12 + 0x24u);
    r9 = rd32(r12 + 0x34u) & 0x20000u;
    wr32(sp + 8u, t);
    wr32(sp + 4u, rd32(r12 + 0x2cu));
    t = rd32(r13 + 0x20u);
    r12 = rd32(r12 + 0x28u);
    if (t != 0u) {
        a = targs(rd32(r13 + 0x20u), 0u, 0u, 0u, 0.0f, 0.0f);
        tc_call(0x8c04f102u, &a);
    }

    f3 = rdf32(r13 + 0x40u);
    wrf32(sp, f3);
    if (r12 != 0u) {
        f4 = rdf32(r12);
        f3 = rdf32(r12 + 8u);
        f2 = rdf32(r13 + 0x44u);
        f2 = f2 - f3;
        f2 = f2 + f4;
        wrf32(sp + 0x10u, f2);
        wrf32(r13 + 0x3cu, f4);
        f3 = rdf32(r12 + 4u);
        wrf32(r13 + 0x40u, f3);
        f3 = rdf32(r12 + 8u);
        wrf32(r13 + 0x44u, f3);
        f3 = rdf32(r12 + 0xcu);
        wrf32(r13 + 0x48u, f3);
        t = rd32(r12 + 0x14u);
        r8 = rd32(r12 + 0x10u);
        wr32(sp + 0xcu, t);
        a = targs(r12, 0u, 0u, 0u, 0.0f, 0.0f);
        tc_call(0x8c04f102u, &a);
    } else {
        f3 = rdf32(r13 + 0x3cu);
        wrf32(sp + 0x10u, f3);
        t = rd32(r13 + 0x28u);
        r8 = rd32(r13 + 0x24u);
        wr32(sp + 0xcu, t);
    }

    t = rd32(r13 + 0x5cu);
    wr32(r13 + 0x5cu, r11);
    r9 = r9 | t;
    wr32(r13 + 0x20u, rd32(sp + 8u));
    wr32(r13 + 4u, rd32(sp + 4u));
    f5 = rdf32(sp);
    f4 = rdf32(sp + 0x10u);
    a = targs(r13, 0u, 0u, 0u, f4, f5);
    tc_call(0x8c07c964u, &a);

    a = targs(r13, r8, rd32(sp + 0xcu), 1u, 0.0f, 0.0f);
    tc_call(0x8c07ca3cu, &a);

    wr32(r13 + 0x5cu, r9 & 0xfffeffffu);
    wr32(r13 + 0x5cu, rd32(r13 + 0x5cu) | 0x80u);
    wr32(0x8c0ad6b8u, 0xffffffffu);
    wr32(0x8c1128c8u, r11);
    wr32(r13 + 8u, 0xffffffffu);
    wr32(0x8c1128ccu, 1u);
    return 1u;
}
