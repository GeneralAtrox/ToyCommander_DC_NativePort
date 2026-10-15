#include "tc_rt.h"

/* fabs: clears the sign bit only. A bit operation, so a denormal stays a denormal. */
static f32 fabs_bits(f32 x)
{
    union {
        f32 f;
        u32 u;
    } v;

    v.f = x;
    v.u &= 0x7fffffffu;
    return v.f;
}

void fn_8c03a2f6(s32 param_r4, f32 param_fr8)
{
    u32 r2, r3, r4, r5, r6, r10, r11, r13, sp;
    f32 fr0, fr1, fr2, fr3, fr4, fr5, fr6, fr7, fr8;
    TcArgs args = { 0 };

    /* r15 after the prologue. The prologue pushes the caller's r13, r12, r11, r10 and PR;
       those values are not inputs of this function, so only the local at @r15 is written. */
    sp = 0x8cffdfe8u;
    fr8 = param_fr8;
    r11 = (u32)param_r4;
    r4 = rd32(r11 + 0x10cu);
    r13 = rd32(r4 + 0x20cu);
    if (r13 == 0u) {
        goto epilogue;
    }
    r2 = rd32(r13 + 0x48u);
    if ((r2 & 0x40000u) == 0u) {
        goto epilogue;
    }
    r3 = rd32(r4 + 0x210u);
    wr32(sp, r3);
    r10 = rd32(r11 + 0x108u);
    fr6 = rdf32(r10 + 0x20u);
    fr5 = rdf32(r10 + 0x14u);
    fr4 = rdf32(r10 + 0x8u);
    args.r[0] = r10 + 0xa8u;
    args.fr[0] = fr4;
    args.fr[1] = fr5;
    args.fr[2] = fr6;
    fr0 = tc_callf(0x8c061394u, &args);
    fr3 = fr0;
    r5 = rd32(r13 + 0x94u);
    fr2 = rdf32(0x8c03a3bcu);
    fr3 = fabs_bits(fr3);
    r4 = r3;
    r4 = rd32(r4 + 0x18u);
    r6 = 0x8c0a76ccu;
    fr7 = 1.0f;
    fr7 = -fr7;
    fr6 = fr0;
    fr4 = 1.0f;
    if (!(fr3 > fr2)) {
        goto L3c0;
    }

    /* LAB_8c03a360 */
    fr0 = rdf32(r6);
    fr3 = fr6;
    fr3 = fr3 * fr0;
    fr0 = rdf32(r5);
    fr5 = rdf32(r4);
    fr5 = fr0 * fr3 + fr5;
    if (fr4 > fr5) {
        goto L374;
    }
    fr5 = fr5 - fr4;
    goto L37a;
L374:
    if (fr5 > fr7) {
        goto L37a;
    }
    fr5 = fr5 + fr4;
L37a:
    wrf32(r4, fr5);
    fr0 = rdf32(r6);
    fr5 = rdf32(r4 + 4u);
    fr6 = fr6 * fr0;
    fr0 = rdf32(r5 + 4u);
    fr5 = fr0 * fr6 + fr5;
    if (fr4 > fr5) {
        goto L390;
    }
    fr5 = fr5 - fr4;
    goto L41c;
L390:
    if (fr5 > fr7) {
        goto L41c;
    }
    fr5 = fr5 + fr4;
    goto L41c;

L3c0:
    r3 =rd32(r11 + 0x100u);
    r3 = rd32(r3);
    if (r3 != 10u) {
        goto L3ee;
    }
    r5 = rd32(r11 + 0x108u);
    fr3 = rdf32(r5 + 0x140u);
    fr1 = rdf32(0x8c03a49cu);
    fr3 = fabs_bits(fr3);
    if (fr1 > fr3) {
        goto epilogue;
    }

    /* 8c03a3dc */
    fr2 = rdf32(r6);
    fr3 = rdf32(r5 + 0x140u);
    fr2 = fr2 * fr3;
    fr3 = rdf32(r5 + 0x124u);
    fr3 = fabs_bits(fr3);
    fr8 = fr2;
    fr8 = fr8 / fr3;

L3ee:
    fr3 = rdf32(0x8c03a4a0u);
    fr6 = rdf32(r4);
    fr5 = rdf32(r4 + 4u);
    fr8 = fr8 * fr3;
    fr6 = fr6 + fr8;
    fr5 = fr5 - fr8;
    if (fr4 > fr6) {
        goto L406;
    }
    fr6 = fr6 - fr4;
    goto L40c;
L406:
    if (fr6 > fr7) {
        goto L40c;
    }
    fr6 = fr6 + fr4;
L40c:
    wrf32(r4, fr6);
    if (fr4 > fr5) {
        goto L416;
    }
    fr5 = fr5 - fr4;
    goto L41c;
L416:
    if (fr5 > fr7) {
        goto L41c;
    }
    fr5 = fr5 + fr4;
L41c:
    wrf32(r4 + 4u, fr5);
epilogue:
    return;
}
