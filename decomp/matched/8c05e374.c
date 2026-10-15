#include "tc_rt.h"

/* Callee wrappers: each one sets the argument registers (and stack words) the original sets. */

static void call_8c05d532(u32 r4, u32 r5)
{
    TcArgs args = { { r4, r5, 0u, 0u }, { 0.0f }, { 0u }, { 0u } };
    (void)tc_call(0x8c05d532u, &args);
}

static void call_8c05d566(u32 r4, u32 r5, u32 r6)
{
    TcArgs args = { { r4, r5, r6, 0u }, { 0.0f }, { 0u }, { 0u } };
    (void)tc_call(0x8c05d566u, &args);
}

static void call_8c05d814(u32 r4, u32 r5, u32 r6, u32 r7)
{
    TcArgs args = { { r4, r5, r6, r7 }, { 0.0f }, { 0u }, { 0u } };
    (void)tc_call(0x8c05d814u, &args);
}

static u32 call_8c07d854(u32 r4, u32 r5, u32 r6, u32 r7, u32 s0, u32 s1)
{
    TcArgs args = { { r4, r5, r6, r7 }, { 0.0f }, { s0, s1 }, { 0u } };
    return tc_call(0x8c07d854u, &args);
}

static void call_8c07de6c(u32 r4, u32 r5, u32 r6, u32 r7, u32 s0)
{
    TcArgs args = { { r4, r5, r6, r7 }, { 0.0f }, { s0 }, { 0u } };
    (void)tc_call(0x8c07de6cu, &args);
}

static u32 call_8c07eadc(u32 r4, u32 r5, f32 fr4, f32 fr5)
{
    TcArgs args = { { r4, r5, 0u, 0u }, { fr4, fr5 }, { 0u }, { 0u } };
    return tc_call(0x8c07eadcu, &args);
}

u32 fn_8c05e374(u32 param_2, u32 param_3, u32 param_4)
{
    u32 sp;
    u32 a;
    u32 b;
    u32 g;
    u32 h;
    u32 t;
    f32 fr2;
    f32 fr3;

    /* Prologue: spill r13..r8 at r15-4..r15-24, then r15 -= 28 + 364.
     * The PR spill at r15-28 is not written: the runtime gives no access to PR. */
    wr32(0x8cffe000u - 4u, sh4_r(13));
    wr32(0x8cffe000u - 8u, sh4_r(12));
    wr32(0x8cffe000u - 12u, sh4_r(11));
    wr32(0x8cffe000u - 16u, sh4_r(10));
    wr32(0x8cffe000u - 20u, sh4_r(9));
    wr32(0x8cffe000u - 24u, sh4_r(8));
    sp = 0x8cffe000u - 28u - 364u;

    wr32(sp, param_2);
    a = rd32(param_3) + 4u;
    b = rd32(param_4) + 4u;

    call_8c05d566(sp + 352u, a, param_3 + 4u);
    call_8c05d566(sp + 340u, b, param_4 + 4u);

    t = call_8c07eadc(sp + 352u, sp + 340u, rdf32(a + 12u), rdf32(b + 12u));
    if (t == 0u) {
        return 0u;
    }

    call_8c05d566(sp + 352u, a + 16u, param_3 + 4u);
    call_8c05d566(sp + 340u, b + 16u, param_4 + 4u);

    /* Two stack words pushed for the callee: s0 at r15-8, s1 at r15-4. */
    wr32(sp - 4u, sp + 340u);
    wr32(sp - 8u, b + 64u);
    if (call_8c07d854(a + 28u, a + 64u, sp + 352u, b + 28u, b + 64u, sp + 340u) != 0u) {
        return 0u;
    }

    call_8c05d814(sp + 244u, a + 28u, a + 64u, sp + 352u);
    call_8c05d814(sp + 148u, b + 28u, b + 64u, sp + 340u);

    /* Block A: copy into the frame at sp+76, then call 8c05d532 on the pieces. */
    g = sp + 76u;
    wr32(g, rd32(a + 52u));
    wr32(g + 4u, rd32(a + 56u));
    wr32(g + 8u, rd32(a + 60u));
    call_8c05d532(g + 12u, a + 28u);
    call_8c05d532(g + 24u, a + 40u);
    wr32(g + 36u, rd32(a + 28u));
    wr32(g + 40u, rd32(a + 32u));
    wr32(g + 44u, rd32(a + 36u));
    wr32(g + 48u, rd32(a + 40u));
    wr32(g + 52u, rd32(a + 44u));
    wr32(g + 56u, rd32(a + 48u));
    call_8c05d532(g + 60u, a + 52u);

    /* Block B: the same copy from b into the frame at sp+4. */
    h = sp + 4u;
    wr32(h, rd32(b + 52u));
    wr32(h + 4u, rd32(b + 56u));
    wr32(h + 8u, rd32(b + 60u));
    call_8c05d532(h + 12u, b + 28u);
    call_8c05d532(h + 24u, b + 40u);
    wr32(h + 36u, rd32(b + 28u));
    wr32(h + 40u, rd32(b + 32u));
    wr32(h + 44u, rd32(b + 36u));
    wr32(h + 48u, rd32(b + 40u));
    wr32(h + 52u, rd32(b + 44u));
    wr32(h + 56u, rd32(b + 48u));
    call_8c05d532(h + 60u, b + 52u);

    /* Call 8c07de6c: its stack word s0 is pushed at r15-4 (the value h). */
    wr32(sp - 4u, h);
    call_8c07de6c(rd32(sp), sp + 244u, sp + 148u, g, h);

    /* fr2 = *(f32 *)(*(u32 *)sp + 24); fr3 = the constant 0xb8d1b717 (-(1 + 0x51b717/2^23) * 2^-14). */
    fr2 = rdf32(rd32(sp) + 24u);
    fr3 = -13743895.0f / 137438953472.0f;
    return (fr2 > fr3) ? 0u : 1u;
}
