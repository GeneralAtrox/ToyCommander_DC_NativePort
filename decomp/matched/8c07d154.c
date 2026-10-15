#include "tc_rt.h"

static TcArgs make_args(u32 r4, u32 r5, u32 r6, u32 r7)
{
    TcArgs a;
    u32 i;

    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    for (i = 0; i < 8; i++) {
        a.fr[i] = 0.0f;
        a.s[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        a.rlo[i] = 0;
    }
    return a;
}

u32 fn_8c07d154(s32 param_2)
{
    TcArgs a;
    u32 p;
    u32 sp;
    u32 flags;
    u32 r9v;
    u32 r12v;
    u32 r8v;
    u32 r10v;
    u32 oldp4;
    u32 t5;
    u32 l0;
    u32 p68;
    u32 t3;
    u32 t4;
    u32 v;
    u32 i;
    f32 f2;
    f32 f3;
    f32 f4;
    f32 f5;

    p = (u32)param_2;
    sp = 0x8cffdfd0u; /* r15 after the prologue: 0x8cffe000 - 0x30 */

    if (p == 0) {
        return 0;
    }
    flags = rd32(p + 0x5c);
    if ((flags & 0x80u) == 0) {
        return 0;
    }
    a = make_args(p, 0x70000003u, 0, 0);
    if (tc_call(0x8c077098u, &a) == 0) {
        return 0;
    }
    a = make_args(0xbu, 0, 0, 0);
    r12v = tc_call(0x8c04f0ccu, &a);
    if (r12v == 0) {
        return 0;
    }
    a = make_args(p, 0x70000001u, 0, 0);
    r9v = tc_call(0x8c077098u, &a);
    oldp4 = rd32(p + 4);
    r8v = rd32(p + 0x20);
    wr32(sp + 4, oldp4);
    a = make_args(0xdc8u, 0, 0, 0);
    t5 = tc_call(0x8c04f0ccu, &a);
    wr32(p + 0x20, t5);
    if (t5 == 0) {
        wr32(p + 0x20, r8v);
        return 0;
    }
    r10v = rd32(p + 0x5c);
    wr32(p + 4, 0);
    if (r9v == 0) {
        for (i = 0; i < 8; i++) {
            wr8(r12v + i, rd8(0x8c0a27c4u + i));
        }
        l0 = 0xffcfcf27u;
        wr32(sp, l0);
    } else {
        if (rd32(r9v + 0x20) != 0) {
            a = make_args(r12v, rd32(r9v + 0x20), 8, 0);
            tc_call(0x8c068370u, &a);
        }
        l0 = rd32(r9v + 0x38);
        wr32(sp, l0);
    }
    wr8(r12v + 9, 0x2eu);
    wr8(r12v + 8, 0x2eu);
    wr8(r12v + 0xa, 0);
    wr32(p + 0x5c, 0);
    p68 = rd32(p + 0x68);
    wr32(sp - 4, p68);
    wr32(sp - 8, l0);
    wr32(sp - 12, r12v);
    wr32(sp - 16, 0x20020240u);
    wr32(sp - 20, 1);
    wr32(sp - 24, 6);
    a = make_args(p, 0x70000001u, 0, 0);
    a.s[0] = 6;
    a.s[1] = 1;
    a.s[2] = 0x20020240u;
    a.s[3] = r12v;
    a.s[4] = l0;
    a.s[5] = p68;
    tc_call(0x8c07989cu, &a);
    wr32(0x8c0fce00u, 1);
    wr32(sp - 28, 0xffffff57u);
    wr32(sp - 32, l0);
    wr32(sp - 36, 0x8c0afda0u);
    wr32(sp - 40, 0x00040000u);
    wr32(sp - 44, 1);
    wr32(sp - 48, 1);
    a = make_args(p, 0x70000004u, 6, 0);
    a.s[0] = 1;
    a.s[1] = 1;
    a.s[2] = 0x00040000u;
    a.s[3] = 0x8c0afda0u;
    a.s[4] = l0;
    a.s[5] = 0xffffff57u;
    tc_call(0x8c07989cu, &a);
    wr32(0x8c0fce00u, 0);
    f3 = rdf32(p + 0x44);
    wrf32(sp + 0x10, f3);
    a = make_args(p, 0x70000001u, 0, 0);
    t3 = tc_call(0x8c077098u, &a);
    if (t3 != 0) {
        r12v = t3;
        wr32(t3 + 0x24, r8v);
        wr32(t3 + 0x2c, oldp4);
        wr32(t3 + 0x34, 0x00020000u & r10v);
        r10v = r10v & 0xfffdffffu;
        a = make_args(0x18u, 0, 0, 0);
        t4 = tc_call(0x8c04f0ccu, &a);
        if (t4 != 0) {
            f3 = rdf32(p + 0x3c);
            wrf32(t4, f3);
            f3 = rdf32(p + 0x40);
            wrf32(t4 + 4, f3);
            f3 = rdf32(p + 0x44);
            wrf32(t4 + 8, f3);
            f3 = rdf32(p + 0x48);
            wrf32(t4 + 0xc, f3);
            wr32(t4 + 0x10, rd32(p + 0x24));
            wr32(t4 + 0x14, rd32(p + 0x28));
            wr32(r12v + 0x28, t4);
        }
    }
    f4 = 1.0f;
    f4 = f4 + f4;
    v = rd32(p + 0x2c);
    wr32(sp + 8, v);
    v = rd32(p + 0x30);
    wr32(sp + 0xc, v);
    v = rd32(p + 0x34);
    wr32(sp + 4, v);
    v = rd32(p + 0x38);
    wr32(sp, v);
    wr32(p + 0x2c, 0);
    wr32(p + 0x30, 0);
    f3 = rdf32(0x8c0fc5dcu + 0x81cu);
    f2 = rdf32(0x8c0fc430u);
    f3 = f3 * f4;
    f2 = f2 / f3;
    wr32(p + 0x34, (u32)sh4_ftrc(f2));
    f3 = rdf32(0x8c0fc5dcu + 0x820u);
    f2 = rdf32(0x8c0fc430u + 4u);
    f3 = f3 * f4;
    f2 = f2 / f3;
    wr32(p + 0x38, (u32)sh4_ftrc(f2));
    a = make_args(p, 7, 1, 0);
    tc_call(0x8c07ca3cu, &a);
    f5 = rdf32(p + 0x40);
    f3 = rdf32(p + 0x44);
    f2 = rdf32(sp + 0x10);
    f2 = f2 - f3;
    f3 = rdf32(p + 0x3c);
    f4 = f2;
    f4 = f4 + f3;
    a = make_args(p, 0, 0, 0);
    a.fr[0] = f4;
    a.fr[1] = f5;
    tc_call(0x8c07c964u, &a);
    wr32(p + 0x5c, r10v & 0xffffff7fu);
    wr32(p + 0x5c, rd32(p + 0x5c) | 0x00010000u);
    wr32(p + 0x2c, rd32(sp + 8));
    wr32(p + 0x30, rd32(sp + 0xc));
    wr32(p + 0x34, rd32(sp + 4));
    wr32(p + 0x38, rd32(sp));
    wr32(0x8c0ad6b8u, 0xffffffffu);
    wr32(0x8c1128c8u, 0);
    wr32(p + 8, 0xffffffffu);
    wr32(0x8c1128ccu, 1);
    return 1;
}
