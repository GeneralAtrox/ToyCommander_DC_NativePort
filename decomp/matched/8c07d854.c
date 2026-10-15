#include "tc_rt.h"

/* fabs: clear the sign bit only (denormals stay as they are) */
static f32 f_abs(f32 x)
{
    union {
        f32 f;
        u32 u;
    } v;
    v.f = x;
    v.u = v.u & 0x7fffffffu;
    return v.f;
}

/* argument block for a call: r4..r7 given, everything else zero */
static TcArgs make_args(u32 r4, u32 r5, u32 r6, u32 r7)
{
    TcArgs a;
    u32 i;
    for (i = 0u; i < 8u; i++) {
        a.fr[i] = 0.0f;
        a.s[i] = 0u;
    }
    for (i = 0u; i < 4u; i++) {
        a.rlo[i] = 0u;
    }
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    return a;
}

u32 fn_8c07d854(s32 param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_s0, u32 param_s1)
{
    /* r15 after the prologue: 0x8cffe000 - 0x88 */
    const u32 F = 0x8cffdf78u;
    const u32 P2 = param_2;
    const u32 S0 = param_s0;
    const u32 S1 = param_s1;
    u32 P3;
    TcArgs a;
    f32 c1;
    f32 c2;
    f32 c3;
    f32 rf;
    f32 rg;
    f32 rh;
    f32 x;
    f32 y;
    f32 z;
    f32 w;
    f32 v;
    f32 u;
    f32 t;
    f32 acc;
    f32 fr6;
    f32 fr7;
    f32 fr8;
    f32 fr9;
    f32 fr4;
    f32 fr5;

    /* literal-pool constants (mova targets) */
    c1 = rdf32(0x8c07d990u);
    c2 = rdf32(0x8c07dc6cu);
    c3 = rdf32(0x8c07de60u);

    /* stack frame: the entry arguments are stored in the frame */
    wr32(F + 0x00u, (u32)param_1);
    wr32(F + 0x08u, param_3);
    wr32(F + 0x04u, param_4);

    /* call A: 8c062e1e(F+0x30, param_4) */
    a = make_args(F + 0x30u, param_4, param_3, param_4);
    tc_call(0x8c062e1eu, &a);

    /* call B: 8c06161c(F+0x54, mem[F], F+0x30) */
    a = make_args(F + 0x54u, rd32(F), F + 0x30u, param_4);
    tc_call(0x8c06161cu, &a);

    /* call C: 8c062b70(F+0x30, F+0x54) */
    a = make_args(F + 0x30u, F + 0x54u, F + 0x30u, param_4);
    tc_call(0x8c062b70u, &a);

    /* build the difference vector S1 - P3 at F+0x24..F+0x2c */
    P3 = rd32(F + 0x08u);
    fr6 = rdf32(P3);
    fr9 = rdf32(S1);
    fr7 = rdf32(P3 + 4u);
    fr8 = rdf32(S1 + 4u);
    fr9 = fr9 - fr6;
    fr4 = rdf32(P3 + 8u);
    fr5 = rdf32(S1 + 8u);
    fr8 = fr8 - fr7;
    fr5 = fr5 - fr4;
    wrf32(F + 0x2cu, fr5);
    wrf32(F + 0x28u, fr8);
    wrf32(F + 0x24u, fr9);

    /* call D: 8c062d38(F+0x18, mem[F], F+0x24) */
    a = make_args(F + 0x18u, rd32(F), F + 0x24u, F + 0x24u);
    tc_call(0x8c062d38u, &a);

    /* call E: 8c062d38(F+0xc, mem[F+4], F+0x24) */
    a = make_args(F + 0x0cu, rd32(F + 0x04u), F + 0x24u, F + 0x24u);
    tc_call(0x8c062d38u, &a);

    /* test 1 */
    x = f_abs(rdf32(F + 0x18u)) + c1;
    wrf32(F - 4u, x);
    a = make_args(F + 0x30u, S0, F + 0x24u, F + 0x24u);
    rf = tc_callf(0x8c0612ccu, &a);
    if (rdf32(F - 4u) > (rdf32(P2) + rf)) {
        return 1u;
    }

    /* test 2 */
    x = f_abs(rdf32(F + 0x1cu)) + c1;
    wrf32(F - 4u, x);
    a = make_args(F + 0x3cu, S0, F + 0x24u, F + 0x24u);
    rg = tc_callf(0x8c0612ccu, &a);
    if (rdf32(F - 4u) > (rdf32(P2 + 4u) + rg)) {
        return 2u;
    }

    /* test 3 */
    x = f_abs(rdf32(F + 0x20u)) + c1;
    wrf32(F - 4u, x);
    a = make_args(F + 0x48u, S0, F + 0x24u, F + 0x24u);
    rh = tc_callf(0x8c0612ccu, &a);
    if (rdf32(F - 4u) > (rdf32(P2 + 8u) + rh)) {
        return 3u;
    }

    /* test 4 */
    y = f_abs(rdf32(F + 0x0cu)) + c1;
    acc = rdf32(F + 0x30u) * rdf32(P2) + rdf32(S0);
    acc = rdf32(F + 0x3cu) * rdf32(P2 + 4u) + acc;
    acc = rdf32(F + 0x48u) * rdf32(P2 + 8u) + acc;
    if (y > acc) {
        return 4u;
    }

    /* test 5 */
    z = f_abs(rdf32(F + 0x10u)) + c2;
    acc = rdf32(F + 0x34u) * rdf32(P2) + rdf32(S0 + 4u);
    acc = rdf32(F + 0x40u) * rdf32(P2 + 4u) + acc;
    acc = rdf32(F + 0x4cu) * rdf32(P2 + 8u) + acc;
    if (z > acc) {
        return 5u;
    }

    /* test 6 */
    w = f_abs(rdf32(F + 0x14u)) + c2;
    acc = rdf32(F + 0x38u) * rdf32(P2) + rdf32(S0 + 8u);
    acc = rdf32(F + 0x44u) * rdf32(P2 + 4u) + acc;
    acc = rdf32(F + 0x50u) * rdf32(P2 + 8u) + acc;
    if (w > acc) {
        return 6u;
    }

    /* test 7 */
    t = rdf32(F + 0x20u) * rdf32(F + 0x60u);
    u = rdf32(F + 0x1cu) * rdf32(F + 0x6cu);
    v = t - u;
    u = f_abs(v) + c2;
    t = rdf32(P2 + 8u) * rdf32(F + 0x3cu);
    acc = rdf32(F + 0x48u) * rdf32(P2 + 4u) + t;
    acc = rdf32(F + 0x38u) * rdf32(S0 + 4u) + acc;
    acc = rdf32(F + 0x34u) * rdf32(S0 + 8u) + acc;
    if (u > acc) {
        return 7u;
    }

    /* test 8 */
    t = rdf32(F + 0x18u) * rdf32(F + 0x6cu);
    u = rdf32(F + 0x20u) * rdf32(F + 0x54u);
    v = t - u;
    u = f_abs(v) + c2;
    t = rdf32(P2 + 8u) * rdf32(F + 0x30u);
    acc = rdf32(F + 0x48u) * rdf32(P2) + t;
    acc = rdf32(F + 0x44u) * rdf32(S0 + 4u) + acc;
    acc = rdf32(F + 0x40u) * rdf32(S0 + 8u) + acc;
    if (u > acc) {
        return 8u;
    }

    /* test 9 */
    t = rdf32(F + 0x1cu) * rdf32(F + 0x54u);
    u = rdf32(F + 0x18u) * rdf32(F + 0x60u);
    v = t - u;
    u = f_abs(v) + c2;
    t = rdf32(P2 + 4u) * rdf32(F + 0x30u);
    acc = rdf32(F + 0x3cu) * rdf32(P2) + t;
    acc = rdf32(F + 0x50u) * rdf32(S0 + 4u) + acc;
    acc = rdf32(F + 0x4cu) * rdf32(S0 + 8u) + acc;
    if (u > acc) {
        return 9u;
    }

    /* test 10 */
    t = rdf32(F + 0x20u) * rdf32(F + 0x64u);
    u = rdf32(F + 0x1cu) * rdf32(F + 0x70u);
    v = t - u;
    u = f_abs(v) + c2;
    t = rdf32(P2 + 8u) * rdf32(F + 0x40u);
    acc = rdf32(F + 0x4cu) * rdf32(P2 + 4u) + t;
    acc = rdf32(F + 0x38u) * rdf32(S0) + acc;
    acc = rdf32(F + 0x30u) * rdf32(S0 + 8u) + acc;
    if (u > acc) {
        return 0xau;
    }

    /* test 11 */
    t = rdf32(F + 0x18u) * rdf32(F + 0x70u);
    u = rdf32(F + 0x20u) * rdf32(F + 0x58u);
    v = t - u;
    u = f_abs(v) + c2;
    t = rdf32(P2 + 8u) * rdf32(F + 0x34u);
    acc = rdf32(F + 0x4cu) * rdf32(P2) + t;
    acc = rdf32(F + 0x44u) * rdf32(S0) + acc;
    acc = rdf32(F + 0x3cu) * rdf32(S0 + 8u) + acc;
    if (u > acc) {
        return 0xbu;
    }

    /* test 12 */
    t = rdf32(F + 0x1cu) * rdf32(F + 0x58u);
    u = rdf32(F + 0x18u) * rdf32(F + 0x64u);
    v = t - u;
    u = f_abs(v) + c2;
    t = rdf32(P2 + 4u) * rdf32(F + 0x34u);
    acc = rdf32(F + 0x40u) * rdf32(P2) + t;
    acc = rdf32(F + 0x50u) * rdf32(S0) + acc;
    acc = rdf32(F + 0x48u) * rdf32(S0 + 8u) + acc;
    if (u > acc) {
        return 0xcu;
    }

    /* test 13 */
    t = rdf32(F + 0x20u) * rdf32(F + 0x68u);
    u = rdf32(F + 0x1cu) * rdf32(F + 0x74u);
    v = t - u;
    u = f_abs(v) + c2;
    t = rdf32(P2 + 8u) * rdf32(F + 0x44u);
    acc = rdf32(F + 0x50u) * rdf32(P2 + 4u) + t;
    acc = rdf32(F + 0x34u) * rdf32(S0) + acc;
    acc = rdf32(F + 0x30u) * rdf32(S0 + 4u) + acc;
    if (u > acc) {
        return 0xdu;
    }

    /* test 14 */
    t = rdf32(F + 0x18u) * rdf32(F + 0x74u);
    u = rdf32(F + 0x20u) * rdf32(F + 0x5cu);
    v = t - u;
    u = f_abs(v) + c2;
    t = rdf32(P2 + 8u) * rdf32(F + 0x38u);
    acc = rdf32(F + 0x50u) * rdf32(P2) + t;
    acc = rdf32(F + 0x40u) * rdf32(S0) + acc;
    acc = rdf32(F + 0x3cu) * rdf32(S0 + 4u) + acc;
    if (u > acc) {
        return 0xeu;
    }

    /* test 15 */
    t = rdf32(F + 0x1cu) * rdf32(F + 0x5cu);
    u = rdf32(F + 0x18u) * rdf32(F + 0x68u);
    v = t - u;
    u = f_abs(v) + c3;
    t = rdf32(P2 + 4u) * rdf32(F + 0x38u);
    acc = rdf32(F + 0x44u) * rdf32(P2) + t;
    acc = rdf32(F + 0x4cu) * rdf32(S0) + acc;
    acc = rdf32(F + 0x48u) * rdf32(S0 + 4u) + acc;
    if (u > acc) {
        return 0xfu;
    }

    return 0u;
}
