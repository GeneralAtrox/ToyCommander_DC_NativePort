#include "tc_rt.h"

/* Calls target with r4..r7 and fr4 set, and the stack words at sp as its stack arguments. */
static u32 call_r_f4(u32 target, u32 a4, u32 a5, u32 a6, u32 a7, f32 f4, u32 sp)
{
    TcArgs args;
    u32 i;

    args.r[0] = a4;
    args.r[1] = a5;
    args.r[2] = a6;
    args.r[3] = a7;
    for (i = 0; i < 8; i++) {
        args.fr[i] = 0.0f;
        args.s[i] = rd32(sp + 4 * i);
    }
    args.fr[0] = f4;
    return tc_call(target, &args);
}

static u32 call_r(u32 target, u32 a4, u32 a5, u32 a6, u32 a7, u32 sp)
{
    return call_r_f4(target, a4, a5, a6, a7, 0.0f, sp);
}

static f32 callf_r(u32 target, u32 a4, u32 a5, u32 a6, u32 a7, u32 sp)
{
    TcArgs args;
    u32 i;

    args.r[0] = a4;
    args.r[1] = a5;
    args.r[2] = a6;
    args.r[3] = a7;
    for (i = 0; i < 8; i++) {
        args.fr[i] = 0.0f;
        args.s[i] = rd32(sp + 4 * i);
    }
    return tc_callf(target, &args);
}

void fn_8c017382(void)
{
    u32 sp = 0x8cffe000u;
    u32 r0 = 0u;
    u32 r1 = 0u;
    u32 r2 = 0u;
    u32 r3 = 0u;
    u32 r4 = 0u;
    u32 r5 = 0u;
    u32 r6 = 0u;
    u32 r7 = 0u;
    u32 r8 = 0u;
    u32 r9 = 0u;
    u32 r10 = 0u;
    u32 r11 = 0u;
    u32 r12 = 0u;
    u32 r13 = 0u;
    u32 pr = 0u;
    f32 fr0 = 0.0f;
    f32 fr2 = 0.0f;
    f32 fr3 = 0.0f;
    f32 fr4 = 0.0f;
    f32 fr5 = 0.0f;
    f32 fr6 = 0.0f;
    f32 fr7 = 0.0f;
    f32 fr8 = 0.0f;
    f32 fr9 = 0.0f;
    f32 fr10 = 0.0f;

    /* 8c017382: prologue, saves r13..r8 and PR (PR and the entry values of r8..r13 are not readable here) */
    sp -= 4; wr32(sp, r13);
    sp -= 4; wr32(sp, r12);
    sp -= 4; wr32(sp, r11);
    sp -= 4; wr32(sp, r10);
    sp -= 4; wr32(sp, r9);
    sp -= 4; wr32(sp, r8);
    sp -= 4; wr32(sp, pr);
    sp -= 0x5c;

    /* 8c017392 */
    r3 = 0x8c0c78a0u;
    r0 = 0xfcu;
    r4 = rd32(r3);
    r2 = rd32(r4 + r0);
    if (r2 == 0) goto LAB_8c017966;
    r0 = 0xb8u;
    r1 = 0x8c0fcfe0u;
    r2 = rd32(r4 + r0);
    r0 = r0 + 0x38u;
    wr32(r1, r2);
    r2 = 0x8c0c78a0u;
    r3 = rd32(r2);
    r1 = rd32(r3 + r0);
    wr32(sp, r1);
    goto LAB_8c01795c;

LAB_8c0173d0:
    /* 8c0173d0 */
    r0 = 0x1b4u;
    r4 = 0x8u;
    r2 = rd32(sp);
    r3 = rd32(r2 + r0);
    if ((r3 & r4) == 0) goto LAB_8c0173ec;
    r4 = rd32(sp);
    r0 = call_r(0x8c017978u, r4, r5, r6, r7, sp);
    if (r0 != 0) goto LAB_8c017954;
    goto LAB_8c01795c;

LAB_8c0173ec:
    r3 = rd32(sp);
    r4 = 2u;
    r0 = 0x1b4u;
    wr32(sp + 4, r3);
    r2 = rd32(sp);
    r3 = rd32(r2 + r0);
    if ((r3 & r4) == 0) goto LAB_8c01741a;
    /* 8c0173fc */
    r0 = 0x228u;
    r1 = rd32(sp);
    r3 = rd32(r1 + r0);
    r1 = 0x8c0a76c4u;
    r2 = rd32(r1);
    if (!(r2 >= r3)) goto LAB_8c01741a;
    /* 8c01740a */
    r13 = 0x8c016cd8u;
    r4 = rd32(sp);
    r0 = call_r(r13, r4, r5, r6, r7, sp);
    r3 = 0x8c016dc0u;
    r4 = rd32(sp);
    r0 = call_r(r3, r4, r5, r6, r7, sp);
    goto LAB_8c01792c;

LAB_8c01741a:
    /* 8c01741a */
    r2 = rd32(sp);
    r8 = 0x20u;
    r0 = 0x1b4u;
    r11 = 0x8c0a76c8u;
    r3 = rd32(r2 + r0);
    if ((r3 & r8) != 0) goto LAB_8c01742c;
    goto LAB_8c0175f8;

LAB_8c01742c:
    /* 8c01742c */
    r2 = 0x230u;
    r1 = rd32(sp);
    r3 = rd32(sp + 4);
    r1 = r1 + r2;
    r5 = 0x400u;
    r2 = rd32(r3 + 0x24);
    r0 = rd32(r3 + 0x28);
    wr32(r1, r2);
    wr32(r1 + 4, r0);
    r2 = rd32(r3 + 0x2c);
    r0 = 0x1b4u;
    wr32(r1 + 8, r2);
    r3 = rd32(sp);
    r2 = rd32(r3 + r0);
    if ((r2 & r5) == 0) goto LAB_8c01750e;
    /* 8c01744c */
    r0 = 0x1c0u;
    r1 = rd32(sp);
    r3 = rd32(r1 + r0);
    r0 = 0x64u;
    r2 = rd32(r3 + r0);
    if ((r2 & r4) == 0) goto LAB_8c017474;
    /* 8c01745a */
    r0 = 0x1b4u;
    r2 = 0u;
    r5 = rd32(sp);
    r4 = 0xfffffbffu;
    r3 = rd32(r5 + r0);
    r3 = r3 & r4;
    r4 = r2;
    wr32(r5 + r0, r3);
    r0 = r0 + 0x10u;
    wr32(r5 + r0, r2);
    r0 = r0 + 0xfffffffcu;
    wr32(r5 + r0, r2);
    goto LAB_8c01749a;

LAB_8c017474:
    /* 8c017474 */
    r0 = 0x1c4u;
    r2 = rd32(sp);
    r3 = rd32(r2 + r0);
    r5 = 1u;
    if (r3 == 0) goto LAB_8c017498;
    /* 8c017480 */
    r0 = 0x1c4u;
    r4 = rd32(sp);
    r3 = rd32(sp);
    r4 = rd32(r4 + r0);
    r0 = 0x14cu;
    r2 = rd32(r4 + r0);
    r0 = r0 + 0x74u;
    r1 = rd32(r3 + r0);
    if (r1 == r2) goto LAB_8c017498;
    r4 = 0u;
    goto LAB_8c01749a;

LAB_8c017498:
    r4 = r5;

LAB_8c01749a:
    if (r4 == 0) goto LAB_8c01750e;
    /* 8c01749e */
    r0 = 0x1c0u;
    r13 = rd32(sp);
    r1 = 0x21cu;
    r13 = rd32(r13 + r0);
    r0 = 0x108u;
    r13 = rd32(r13 + r0);
    r0 = rd32(sp);
    r0 = rd32(r0 + r1);
    if (r0 != 3u) goto LAB_8c0174e0;
    /* 8c0174b2 */
    r7 = rd32(r11);
    r7 = r7 << 2;
    r7 = r7 << 1;
    r7 = r7 + 1u;
    goto LAB_8c0174fe;

LAB_8c0174e0:
    r2 = 0x21cu;
    r0 = rd32(sp);
    r0 = rd32(r0 + r2);
    if (r0 != 2u) goto LAB_8c0174f8;
    /* 8c0174ea */
    r7 = rd32(r11);
    r3 = r7;
    r3 = r3 << 2;
    r7 = r7 << 1;
    r7 = r7 + r3;
    goto LAB_8c0174fc;

LAB_8c0174f8:
    r7 = rd32(r11);
    r7 = r7 << 2;

LAB_8c0174fc:
    r7 = r7 + 1u;

LAB_8c0174fe:
    /* 8c0174fe */
    r3 = 0xa8u;
    r6 = r13;
    r5 = rd32(sp);
    r6 = r6 + 0x24u;
    r12 = 0x8c033f90u;
    r5 = r5 + r3;
    r4 = rd32(sp + 4);
    r0 = call_r(r12, r4, r5, r6, r7, sp);

LAB_8c01750e:
    /* 8c01750e */
    r13 = rd32(sp);
    r12 = 0x8c0633ccu;
    r4 = r13;
    r5 = r13;
    r4 = r4 + 0x54u;
    r0 = call_r(r12, r4, r5, r6, r7, sp);
    r0 = 0x1b4u;
    r3 = rd32(sp);
    r4 = 0x80u;
    r2 = rd32(r3 + r0);
    if ((r2 & r4) == 0) goto LAB_8c0175f8;
    /* 8c017526 */
    r3 = 0xe8u;
    r5 = sp;
    r1 = rd32(sp);
    r4 = sp;
    r13 = 0x8c0612f4u;
    r5 = r5 + 0x50u;
    r1 = r1 + r3;
    r3 = sp;
    r2 = rd32(r1);
    r3 = r3 + 0x50u;
    r0 = rd32(r1 + 4);
    wr32(r3, r2);
    wr32(r3 + 4, r0);
    r2 = rd32(r1 + 8);
    wr32(r3 + 8, r2);
    r4 = r4 + 0x50u;
    r0 = call_r(r13, r4, r5, r6, r7, sp);
    /* 8c017548 */
    r2 = 0xa8u;
    r3 = rd32(sp);
    r12 = rd32(sp + 4);
    r3 = r3 + r2;
    r13 = 0x8c061344u;
    r2 = rd32(r3);
    r5 = r12;
    r1 = rd32(r3 + 4);
    r4 = r12;
    wr32(r12 + 0x18, r2);
    r5 = r5 + 0x18u;
    wr32(r12 + 0x1c, r1);
    r2 = rd32(r3 + 8);
    wr32(r12 + 0x20, r2);
    r4 = r4 + 0x18u;
    r0 = call_r(r13, r4, r5, r6, r7, sp);
    /* 8c017568 */
    r5 = sp;
    r4 = r12;
    r5 = r5 + 0x50u;
    r6 = r12;
    fr6 = rdf32(r5); r5 = r5 + 4u;
    r4 = r4 + 0x18u;
    fr10 = rdf32(r4); r4 = r4 + 4u;
    r6 = r6 + 8u;
    fr7 = rdf32(r5); r5 = r5 + 4u;
    r7 = r12;
    fr9 = rdf32(r4); r4 = r4 + 4u;
    fr4 = rdf32(r5);
    r5 = r7;
    fr3 = fr9;
    fr9 = fr9 * fr6;
    fr3 = fr3 * fr4;
    fr5 = rdf32(r4);
    fr2 = fr5;
    fr5 = fr5 * fr6;
    fr2 = fr2 * fr7;
    fr8 = fr3;
    fr3 = fr10;
    fr10 = fr10 * fr7;
    fr3 = fr3 * fr4;
    fr8 = fr8 - fr2;
    fr4 = fr10;
    fr4 = fr4 - fr9;
    fr5 = fr5 - fr3;
    wrf32(r6, fr4);
    r6 = r6 - 4u;
    wrf32(r6, fr5);
    wrf32(r7, fr8);
    r4 = r7;
    r0 = call_r(r13, r4, r5, r6, r7, sp);
    /* 8c0175aa */
    r4 = r12;
    r5 = r12;
    fr7 = rdf32(r5); r5 = r5 + 4u;
    r4 = r4 + 0x18u;
    fr10 = rdf32(r4); r4 = r4 + 4u;
    r7 = r12;
    fr6 = rdf32(r5); r5 = r5 + 4u;
    r7 = r7 + 0xcu;
    fr9 = rdf32(r4); r4 = r4 + 4u;
    r6 = r7;
    fr4 = rdf32(r5);
    r6 = r6 + 8u;
    fr3 = fr9;
    fr9 = fr9 * fr7;
    fr3 = fr3 * fr4;
    fr5 = rdf32(r4);
    r5 = r12;
    r5 = r5 + 0xcu;
    fr2 = fr5;
    fr5 = fr5 * fr7;
    fr2 = fr2 * fr6;
    fr8 = fr3;
    fr3 = fr10;
    fr10 = fr10 * fr6;
    fr3 = fr3 * fr4;
    fr8 = fr8 - fr2;
    fr4 = fr10;
    fr4 = fr4 - fr9;
    fr5 = fr5 - fr3;
    wrf32(r6, fr4);
    r6 = r6 - 4u;
    wrf32(r6, fr5);
    wrf32(r7, fr8);
    r4 = r12;
    r4 = r4 + 0xcu;
    r0 = call_r(r13, r4, r5, r6, r7, sp);
    /* 8c0175f0 */
    r13 = 0x8c062e1eu;
    r5 = r12;
    r4 = r12;
    r0 = call_r(r13, r4, r5, r6, r7, sp);

LAB_8c0175f8:
    /* 8c0175f8 */
    r0 = 0x1b4u;
    r2 = rd32(sp);
    r4 = 0x1000u;
    r3 = rd32(r2 + r0);
    if ((r3 & r4) == 0) goto LAB_8c01761a;
    /* 8c017604 */
    r3 = rd32(r11);
    r0 = 0x1f8u;
    r2 = r3;
    r3 = r3 << 2;
    r1 = rd32(sp);
    r3 = r3 + r2;
    r3 = r3 << 2;
    r2 = (u32)(s32)(s16)rd16(r1 + r0);
    r3 = r3 << 1;
    r2 = r2 + r3;
    wr16(r1 + r0, (u16)r2);

LAB_8c01761a:
    /* 8c01761a */
    r5 = rd32(sp);
    r6 = 3u;
    r0 = 0x1ccu;
    r13 = 0x8c05ba5au;
    r5 = rd32(r5 + r0);
    r4 = rd32(sp);
    r0 = call_r(r13, r4, r5, r6, r7, sp);
    r0 = 0x8c0fcfe0u;
    r4 = 0x10u;
    r2 = 0x8c0c78a0u;
    r1 = rd32(r0);
    r0 = 0xb8u;
    r3 = rd32(r2);
    r11 = 0x8c065df6u;
    wr32(r3 + r0, r1);
    r0 = 0x1b4u;
    r3 = rd32(sp);
    r12 = 0x8c040f5au;
    r1 = rd32(r3 + r0);
    if ((r1 & r4) == 0) goto LAB_8c0176e4;
    /* 8c017644 */
    r0 = 0x22cu;
    r3 = rd32(sp);
    r2 = 0x8c0a76c4u;
    r1 = rd32(r3 + r0);
    r3 = rd32(r2);
    if (!(r3 > r1)) goto LAB_8c0176e4;
    /* 8c017652 */
    r5 = rd32(sp);
    r13 = 0x8c039446u;
    r0 = 0x21cu;
    r4 = rd32(sp);
    r5 = rd32(r5 + r0);
    r0 = 0x218u;
    r4 = rd32(r4 + r0);
    r0 = call_r(r13, r4, r5, r6, r7, sp);
    r13 = r0;
    if (r13 == 0) goto LAB_8c0176e4;
    /* 8c0176ae */
    r0 = 0x22cu;
    r2 = rd32(sp);
    r3 = rd32(r13 + 8);
    r1 = rd32(r2 + r0);
    r1 = r1 + r3;
    wr32(r2 + r0, r1);
    r2 = rd32(r13);
    if (r2 == 0) goto LAB_8c0176e4;
    /* 8c0176c0 */
    r10 = 0x8c01151eu;
    r0 = 0x1b8u;
    sp -= 4; wr32(sp, r10);
    r3 = rd32(sp + 4);
    r2 = rd32(r3 + r0);
    sp -= 4; wr32(sp, r2);
    r1 = rd32(r13 + 4);
    sp -= 4; wr32(sp, r1);
    r7 = rd32(sp + 0xc);
    sp -= 4; wr32(sp, r7);
    r4 = rd32(r13);
    r0 = call_r(r12, r4, r5, r6, r7, sp);
    r6 = rd32(sp + 0x14);
    r5 = 0u;
    r4 = r0;
    r7 = rd32(sp);
    sp += 4;
    r0 = call_r(r11, r4, r5, r6, r7, sp);
    sp += 0xc;

LAB_8c0176e4:
    /* 8c0176e4 */
    r0 = 0x1b4u;
    r3 = rd32(sp);
    r4 = 0x800u;
    r2 = rd32(r3 + r0);
    if ((r2 & r4) == 0) goto LAB_8c01776c;
    /* 8c0176f0 */
    r0 = 0x21cu;
    r5 = rd32(sp);
    r4 = rd32(sp);
    r5 = rd32(r5 + r0);
    r0 = 0x218u;
    r13 = 0x8c039474u;
    r4 = rd32(r4 + r0);
    r0 = call_r(r13, r4, r5, r6, r7, sp);
    r13 = r0;
    if (r13 == 0) goto LAB_8c01776c;
    /* 8c017706 */
    r10 = rd32(sp);
    r4 = sp;
    r6 = rd32(r13);
    r9 = 0x8c011498u;
    r5 = r10;
    r4 = r4 + 0x50u;
    r0 = call_r(r9, r4, r5, r6, r7, sp);
    r6 = rd32(r13 + 4);
    r4 = sp;
    r5 = r10;
    r4 = r4 + 0x44u;
    r0 = call_r(r9, r4, r5, r6, r7, sp);
    /* 8c01771e */
    r0 = 0x23cu;
    r3 = rd32(sp);
    r2 = rd32(r3 + r0);
    if (r2 != 0) goto LAB_8c01775a;
    /* 8c017728 */
    r1 = 0x23cu;
    r3 = 0u;
    r2 = rd32(sp);
    r1 = r1 + r2;
    sp -= 4; wr32(sp, r1);
    sp -= 4; wr32(sp, r3);
    sp -= 4; wr32(sp, r3);
    r2 = sp;
    r2 = r2 + 0x50u;
    sp -= 4; wr32(sp, r2);
    r7 = sp;
    r7 = r7 + 0x60u;
    sp -= 4; wr32(sp, r7);
    sp -= 4; wr32(sp, r3);
    r4 = rd32(r13 + 8);
    r0 = call_r(r12, r4, r5, r6, r7, sp);
    r5 = rd32(sp);
    sp += 4;
    r6 = r10;
    r4 = r0;
    r7 = rd32(sp);
    sp += 4;
    r0 = call_r(r11, r4, r5, r6, r7, sp);
    sp += 0xc;
    r3 = rd32(sp);
    sp += 4;
    wr32(r3, r0);
    goto LAB_8c01776c;

LAB_8c01775a:
    /* 8c01775a */
    r5 = sp;
    r4 = rd32(sp);
    r0 = 0x23cu;
    r6 = sp;
    r13 = 0x8c064be2u;
    r6 = r6 + 0x44u;
    r5 = r5 + 0x50u;
    r4 = rd32(r4 + r0);
    r0 = call_r(r13, r4, r5, r6, r7, sp);

LAB_8c01776c:
    /* 8c01776c */
    r13 = 0x8c045faau;
    r4 = rd32(sp);
    r0 = call_r(r13, r4, r5, r6, r7, sp);
    r0 = 0x1b4u;
    r3 = rd32(sp);
    r2 = rd32(r3 + r0);
    if ((r2 & r8) != 0) goto LAB_8c017780;
    goto LAB_8c017954;

LAB_8c017780:
    /* 8c017780 */
    r4 = rd32(sp + 4);
    r3 = 0x230u;
    r5 = rd32(sp);
    r4 = r4 + 0x24u;
    fr9 = rdf32(r4); r4 = r4 + 4u;
    r5 = r5 + r3;
    fr7 = rdf32(r5); r5 = r5 + 4u;
    fr8 = rdf32(r4); r4 = r4 + 4u;
    fr6 = rdf32(r5); r5 = r5 + 4u;
    fr5 = rdf32(r4);
    fr4 = rdf32(r5);
    if (!(fr9 == fr7)) goto LAB_8c0177cc;
    if (!(fr8 == fr6)) goto LAB_8c0177cc;
    if (!(fr5 == fr4)) goto LAB_8c0177cc;
    r4 = 1u;
    goto LAB_8c0177ce;

LAB_8c0177cc:
    r4 = 0u;

LAB_8c0177ce:
    if (r4 == 0) goto LAB_8c0177d6;
    goto LAB_8c017954;

LAB_8c0177d6:
    /* 8c0177d6 */
    r3 = 0x8c0c78a0u;
    r7 = sp;
    r0 = 0xccu;
    r7 = r7 + 0x38u;
    r4 = rd32(r3);
    r5 = r7;
    r5 = r5 + 8u;
    r13 = 0x8c0612e4u;
    r4 = rd32(r4 + r0);
    r2 = rd32(r4);
    r2 = r2 + 1u;
    wr32(r4, r2);
    r4 = rd32(sp + 4);
    r2 = 0x230u;
    r6 = rd32(sp);
    r4 = r4 + 0x24u;
    fr9 = rdf32(r4); r4 = r4 + 4u;
    r6 = r6 + r2;
    fr6 = rdf32(r6); r6 = r6 + 4u;
    fr8 = rdf32(r4); r4 = r4 + 4u;
    fr7 = rdf32(r6); r6 = r6 + 4u;
    fr9 = fr9 - fr6;
    fr5 = rdf32(r4);
    r4 = sp;
    fr4 = rdf32(r6);
    fr8 = fr8 - fr7;
    fr5 = fr5 - fr4;
    wrf32(r5, fr5);
    r5 = r5 - 4u;
    wrf32(r5, fr8);
    wrf32(r7, fr9);
    r4 = r4 + 0x38u;
    fr0 = callf_r(r13, r4, r5, r6, r7, sp);
    /* 8c017816 */
    r4 = sp;
    r4 = r4 + 0x38u;
    fr3 = fr0;
    fr3 = sh4_fsrra(fr3);
    r6 = sp;
    r6 = r6 + 0x38u;
    r0 = 8u;
    r5 = r6;
    r5 = r5 + 8u;
    fr5 = fr0;
    wrf32(sp + r0, fr3);
    fr6 = rdf32(r4); r4 = r4 + 4u;
    fr7 = rdf32(r4); r4 = r4 + 4u;
    fr6 = fr6 * fr3;
    fr4 = rdf32(r4);
    fr7 = fr7 * fr3;
    fr4 = fr4 * fr3;
    wrf32(r5, fr4);
    r5 = r5 - 4u;
    wrf32(r5, fr7);
    wrf32(r6, fr6);
    r2 = rd32(sp);
    wr32(sp + 0x28, r2);
    r3 = rd32(sp);
    r2 = 0x230u;
    r3 = r3 + r2;
    r2 = sp;
    r1 = rd32(r3);
    r2 = r2 + 0x2cu;
    r0 = rd32(r3 + 4);
    wr32(r2, r1);
    wr32(r2 + 4, r0);
    r1 = rd32(r3 + 8);
    r0 = 8u;
    wr32(r2 + 8, r1);
    fr3 = rdf32(sp + r0);
    r0 = 0x44u;
    r3 = 0u;
    r12 = sp;
    fr5 = fr5 * fr3;
    r4 = 0x8c017248u;
    r12 = r12 + 0x28u;
    r11 = 0x8c060808u;
    r1 = 0xcu;
    wrf32(sp + r0, fr5);
    r0 = 0x48u;
    fr2 = fr5;
    wrf32(sp + r0, fr2);
    r0 = 0x58u;
    wr32(sp + r0, r3);
    r3 = 0x8c0c78a0u;
    r0 = 0xccu;
    r5 = rd32(r3);
    r5 = rd32(r5 + r0);
    r2 = rd32(r5);
    r2 = r2 + 1u;
    wr32(r5, r2);
    r13 = rd32(r3);
    r13 = rd32(r13 + r0);
    r0 = 0x44u;
    sp -= 4; wr32(sp, r12);
    sp -= 4; wr32(sp, r4);
    r2 = rd32(r13 + r0);
    sp -= 4; wr32(sp, r2);
    sp -= r1;
    r1 = rd32(r12 + 0x10);
    r0 = 0x1cu;
    r2 = rd32(r12 + 0x14);
    r5 = r13;
    wr32(sp, r1);
    r5 = r5 + 0x30u;
    wr32(sp + 4, r2);
    r2 = 0xcu;
    r1 = rd32(r12 + 0x18);
    r4 = r13;
    wr32(sp + 8, r1);
    sp -= r2;
    r2 = rd32(r12 + 4);
    r1 = rd32(r12 + 8);
    wr32(sp, r2);
    wr32(sp + 4, r1);
    r2 = rd32(r12 + 0xc);
    wr32(sp + 8, r2);
    fr4 = rdf32(r12 + r0);
    r0 = 0x40u;
    r6 = rd32(r13 + 0x3c);
    r7 = rd32(r13 + r0);
    r4 = r4 + 0xcu;
    r0 = call_r_f4(r11, r4, r5, r6, r7, fr4, sp);
    sp += 0x24;
    r0 = 0x58u;
    r3 = rd32(sp + r0);
    if (r3 == 0) goto LAB_8c017918;
    /* 8c0178d0 */
    r2 = sp;
    r2 = r2 + 0x4cu;
    r1 = rd32(r2);
    r6 = sp;
    r6 = r6 + 0xcu;
    r3 = rd32(sp + 4);
    r0 = rd32(r2 + 4);
    wr32(r3 + 0x24, r1);
    wr32(r3 + 0x28, r0);
    r1 = rd32(r2 + 8);
    r13 = 0x8c016ff0u;
    wr32(r3 + 0x2c, r1);
    r1 = sp;
    r3 = rd32(r2);
    r1 = r1 + 0xcu;
    r0 = rd32(r2 + 4);
    wr32(r1, r3);
    wr32(r1 + 4, r0);
    r3 = rd32(r2 + 8);
    wr32(r1 + 8, r3);
    r3 = sp;
    r3 = r3 + 0x38u;
    r1 = sp;
    r1 = r1 + 0x18u;
    r2 = rd32(r3);
    r0 = rd32(r3 + 4);
    wr32(r1, r2);
    wr32(r1 + 4, r0);
    r0 = 0x58u;
    r2 = rd32(r3 + 8);
    wr32(r1 + 8, r2);
    r5 = rd32(sp + r0);
    r4 = rd32(sp);
    r0 = call_r(r13, r4, r5, r6, r7, sp);
    goto LAB_8c01792c;

LAB_8c017918:
    /* 8c017918 */
    r3 = 0xf8u;
    r4 = rd32(sp);
    r13 = 0x8c04472au;
    r4 = r4 + r3;
    r0 = call_r(r13, r4, r5, r6, r7, sp);
    if (r0 != 0) goto LAB_8c017954;
    /* 8c017926 */
    r3 = 0x8c016dc0u;
    r4 = rd32(sp);
    r0 = call_r(r3, r4, r5, r6, r7, sp);

LAB_8c01792c:
    wr32(sp, r0);
    goto LAB_8c01795c;

LAB_8c017954:
    /* 8c017954 */
    r0 = 0x244u;
    r2 = rd32(sp);
    r3 = rd32(r2 + r0);
    wr32(sp, r3);

LAB_8c01795c:
    r2 = rd32(sp);
    if (r2 == 0) goto LAB_8c017966;
    goto LAB_8c0173d0;

LAB_8c017966:
    /* 8c017966: epilogue */
    return;
}
