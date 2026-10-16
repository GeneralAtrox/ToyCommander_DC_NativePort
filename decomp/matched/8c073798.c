#include "tc_rt.h"

/* DAZ-style canonicalisation for compares: with FPSCR.DN=1 a denormal operand acts as a zero. */
static f32 canon_f(f32 x)
{
    if (x > -1.17549435e-38f && x < 1.17549435e-38f) {
        return 0.0f;
    }
    return x;
}

/* jsr/bsr to 0x8c073744 with r4 = a0, r5 = a1; returns r0. */
static u32 call_744(u32 a0, u32 a1)
{
    TcArgs a = { { 0, 0, 0, 0 }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
                 { 0, 0, 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0 } };
    a.r[0] = a0;
    a.r[1] = a1;
    return tc_call(0x8c073744u, &a);
}

/* fmov.s @(off,rA),fr2 ; fmov.s @(off,rB),fr3 ; fcmp/eq fr3,fr2 */
static u32 feq_at(u32 pa, u32 pb, u32 off)
{
    f32 x = canon_f(rdf32(pa + off));
    f32 y = canon_f(rdf32(pb + off));
    return (x == y) ? 1u : 0u;
}

u32 fn_8c073798(u32 param_1, u32 param_2)
{
    u32 r13 = param_1;
    u32 r12 = param_2;

    if (r12 == 0) {
        return 0xffffffffu;
    }
    if (rd32(r13) != rd32(r12)) {
        return 0xffffffffu;
    }
    if ((rd8(r13) & 0x1u) != 0) {
        if (call_744(r13 + 4u, r12 + 4u) == 0) {
            return 0xffffffffu;
        }
    }
    if ((rd8(r13) & 0x2u) != 0) {
        if (call_744(r13 + 0x10u, r12 + 0x10u) == 0) {
            return 0xffffffffu;
        }
    }
    if ((rd8(r13) & 0x4u) != 0) {
        if (call_744(r13 + 0x1cu, r12 + 0x1cu) == 0) {
            return 0xffffffffu;
        }
    }
    if ((rd8(r13) & 0x8u) != 0) {
        if (feq_at(r13, r12, 0x2cu) == 0) {
            return 0xffffffffu;
        }
    }
    if ((rd8(r13) & 0x10u) != 0) {
        if (feq_at(r13, r12, 0x30u) != 0) {
            return 0u;
        }
        return 0xffffffffu;
    }
    return 0u;
}
