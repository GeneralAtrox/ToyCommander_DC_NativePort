#include "tc_rt.h"

/* Calls with float argument fr4 (8c033ecc, 8c033eb0). */
static void call_fr(u32 target, u32 r4, u32 r5, u32 r6, f32 fr4)
{
    TcArgs a = {0};
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.fr[0] = fr4;
    (void)tc_call(target, &a);
}

/* Calls with integer arguments only (8c033ee6, 8c063082, 8c062d38). */
static void call_int(u32 target, u32 r4, u32 r5, u32 r6)
{
    TcArgs a = {0};
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    (void)tc_call(target, &a);
}

/* 8c033f22 returns a float in fr0. */
static f32 call_f22(u32 r4)
{
    TcArgs a = {0};
    a.r[0] = r4;
    return tc_callf(0x8c033f22, &a);
}

void fn_8c0345f8(s32 param_2, s32 param_3, s32 param_4)
{
    /* r15 after the prologue: 0x8cffe000 - 0x38 */
    const u32 sp = 0x8cffdfc8u;
    u32 r13 = (u32)param_3;
    u32 r6 = (u32)param_4;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fa;
    f32 fb;
    f32 fc;

    wr32(sp + 0x8u, (u32)param_2);     /* mov.l r4,@(0x8,r15) */

    if (r6 != 0u) {
        /* 8c0346c8 */
        call_fr(0x8c033eb0, r13 + 0x48u, 0u, r6, 0.0f);
        call_fr(0x8c033eb0, r13 + 0x60u, 0u, r6, 0.0f);
        return;
    }

    /* 8c034606 */
    fr3 = rdf32(0x8c0346e4u);                      /* literal-pool float */
    fr4 = rdf32(r13 + 132u);                       /* fmov.s @(r0,r13): r0 = 0x84 */
    fr4 = fr4 * fr3;
    call_fr(0x8c033ecc, r13 + 0x48u, rd32(sp + 0x8u) + 232u, r6, fr4);

    /* 8c03461e */
    call_fr(0x8c033eb0, r13 + 0x60u, 0u, r6, 0.0f);

    /* 8c034624 */
    fa = call_f22(r13 + 0x54u);
    fr3 = 1.0f;
    fr3 = fr3 + fr3;
    wrf32(sp + 0u, fa);                            /* delay slot of bf/s: always stored */
    if (fa > fr3) {
        /* 8c034634 */
        fr4 = 1.0f;
        fr4 = fr4 + fr4;
        fr3 = rdf32(sp + 0u);
        fr4 = fr4 / fr3;
        call_fr(0x8c033ecc, r13 + 0x54u, r13 + 0x54u, r6, fr4);
    }

    /* 8c034646 */
    fr2 = rdf32(sp + 0u);
    if (fr2 > 0.0f) {
        /* 8c03464e */
        fr4 = rdf32(0x8c0346e8u);
        call_fr(0x8c033ecc, sp + 0x24u, r13 + 0x54u, r6, fr4);
        call_int(0x8c033ee6, r13 + 0x48u, sp + 0x24u, r6);
    }

    /* 8c034666 */
    fb = call_f22(r13 + 0x6cu);
    wrf32(sp + 0x4u, fb);                          /* fmov fr0,@(r0,r15): r0 = 4 */
    fr3 = rdf32(0x8c0346e4u);
    if (fb > fr3) {
        /* 8c034678 */
        fr3 = rdf32(sp + 0x4u);
        fr4 = rdf32(0x8c0346e4u);
        fr4 = fr4 / fr3;
        call_fr(0x8c033ecc, r13 + 0x6cu, r13 + 0x6cu, r6, fr4);
        call_int(0x8c063082, sp + 0xcu, r13 + 0x24u, r6);
        call_int(0x8c062d38, r13 + 0x78u, sp + 0xcu, r13 + 0x6cu);
    }

    /* 8c0346a8 */
    fc = call_f22(r13 + 0x78u);
    if (fc > 0.0f) {
        /* 8c0346b6 */
        fr4 = rdf32(0x8c0346e8u);
        call_fr(0x8c033ecc, r13 + 0x60u, r13 + 0x78u, r6, fr4);
    }
}
