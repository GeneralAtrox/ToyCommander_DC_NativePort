#include "tc_rt.h"

/* Calls a callee that takes its arguments in r4..r7 and returns its r0. */
static u32 call_int(u32 target, u32 a0, u32 a1, u32 a2, u32 a3)
{
    TcArgs args = { { a0, a1, a2, a3 }, { 0 }, { 0 } };
    return tc_call(target, &args);
}

/* The six range tests at 0x8c0167c6..0x8c016814: nonzero when one of them
 * takes its branch to the copy-out path at 0x8c016816. */
static s32 out_of_range(u32 p2, u32 pp)
{
    f32 fr2;
    f32 fr3;
    f32 fr4;

    fr4 = rdf32(p2);
    fr3 = rdf32(pp + 0x0cu);
    if (fr3 > fr4) {
        return 1;
    }
    fr3 = rdf32(pp + 0x10u);
    fr2 = rdf32(p2 + 0x4u);
    if (fr3 > fr2) {
        return 1;
    }
    fr3 = rdf32(pp + 0x14u);
    fr2 = rdf32(p2 + 0x8u);
    if (fr3 > fr2) {
        return 1;
    }
    fr3 = rdf32(pp + 0x18u);
    if (fr4 > fr3) {
        return 1;
    }
    fr3 = rdf32(pp + 0x1cu);
    fr2 = rdf32(p2 + 0x4u);
    if (fr2 > fr3) {
        return 1;
    }
    fr3 = rdf32(pp + 0x20u);
    fr2 = rdf32(p2 + 0x8u);
    if (fr2 > fr3) {
        return 1;
    }
    return 0;
}

void fn_8c0166dc(u32 param_2, s32 param_3, s32 param_4, u32 param_r6)
{
    /* r15 after the prologue: 0x8cffe000 minus 7 pushes and the 0x74 frame. */
    u32 sp = 0x8cffe000u - 0x90u;
    u32 p2 = param_2;
    u32 p3 = (u32)param_3;
    u32 p4 = (u32)param_4;
    u32 r6;
    u32 r7;
    u32 r8;
    u32 r12;
    u32 r13;
    u32 pp;
    u32 v0;
    u32 v1;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fr8;
    f32 fr9;

    wr32(sp, p4);
    r13 = rd32(p3 + 0x108u);
    r12 = rd32(p3 + 0x10cu);
    (void)call_int(0x8c0113b8u, sp + 0x1cu, r13, param_r6, p4);

    v0 = rd32(sp + 0x40u);
    v1 = rd32(sp + 0x44u);
    wr32(sp + 0x10u, v0);
    wr32(sp + 0x14u, v1);
    wr32(sp + 0x18u, rd32(sp + 0x48u));

    r8 = call_int(0x8c0396c8u, rd32(p4 + 0x18u), rd32(p4 + 0x10u), param_r6, p4);
    if (r8 == 0u) {
        v1 = rd32(sp + 0x44u);
        v0 = rd32(sp + 0x40u);
        wr32(p2, v0);
        wr32(p2 + 0x4u, v1);
        wr32(p2 + 0x8u, rd32(sp + 0x48u));
        return;
    }

    fr4 = rdf32(r8);
    wrf32(sp + 0xcu, fr4);
    wrf32(sp + 0x8u, 0.0f);
    wrf32(sp + 0x4u, 0.0f);
    (void)call_int(0x8c062d38u, sp + 0x64u, sp + 0x1cu, sp + 0x4u, p4);

    fr9 = rdf32(r13 + 0xa8u);
    fr7 = rdf32(sp + 0x64u);
    fr8 = rdf32(r13 + 0xacu);
    fr5 = rdf32(sp + 0x68u);
    fr7 = fr7 + fr9;
    fr4 = rdf32(r13 + 0xb0u);
    fr6 = rdf32(sp + 0x6cu);
    fr5 = fr5 + fr8;
    fr6 = fr6 + fr4;
    fr4 = 0.0f;
    wrf32(sp + 0x6cu, fr6);
    wrf32(sp + 0x68u, fr5);
    wrf32(sp + 0x64u, fr7);
    fr3 = rdf32(0x8c01683cu);
    fr2 = rdf32(r8 + 0x4u);
    fr2 = fr2 * fr3;
    wrf32(sp + 0x70u, fr2);
    wrf32(sp + 0x58u, fr4);
    wrf32(sp + 0x60u, fr4);
    wrf32(sp + 0x5cu, fr4);

    fr5 = rdf32(r12 + 0xd8u);
    fr7 = rdf32(r12 + 0xe4u);
    fr6 = rdf32(r12 + 0xdcu);
    fr5 = fr5 * fr7;
    fr4 = rdf32(r12 + 0xe0u);
    fr6 = fr6 * fr7;
    fr4 = fr4 * fr7;
    wrf32(sp + 0x54u, fr4);
    wrf32(sp + 0x50u, fr6);
    wrf32(sp + 0x4cu, fr5);

    r6 = sp + 0x4cu;
    r7 = p4;
    for (;;) {
        (void)call_int(0x8c016574u, p2, sp + 0x1cu, r6, r7);

        pp = rd32(rd32(0x8c0c78a0u) + 0xccu);
        if (out_of_range(p2, pp) != 0) {
            v0 = rd32(sp + 0x10u);
            v1 = rd32(sp + 0x14u);
            wr32(p2, v0);
            wr32(p2 + 0x4u, v1);
            wr32(p2 + 0x8u, rd32(sp + 0x18u));
            return;
        }

        if (call_int(0x8c046ffau, p2, p3, sp + 0x40u, p2) != 0u) {
            return;
        }
        v0 = rd32(p2);
        v1 = rd32(p2 + 0x4u);
        wr32(sp + 0x40u, v0);
        wr32(sp + 0x44u, v1);
        wr32(sp + 0x48u, rd32(p2 + 0x8u));
        r6 = sp + 0x40u;
        r7 = p2;
    }
}
