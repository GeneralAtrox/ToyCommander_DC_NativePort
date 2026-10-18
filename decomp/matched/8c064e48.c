#include "tc_rt.h"

/* Frame: r15 = 0x8cffe000 - 0x20 (pushes) - 0x15c = 0x8cffde88 for the whole body. */
static u32 slot(u32 off) { return rd32(0x8cffde88u + off); }
static void set_slot(u32 off, u32 v) { wr32(0x8cffde88u + off, v); }
static f32 slotf(u32 off) { return rdf32(0x8cffde88u + off); }
static void set_slotf(u32 off, f32 v) { wrf32(0x8cffde88u + off, v); }

static void init_args(TcArgs *a, u32 r4, u32 r5, u32 r6, u32 r7)
{
    u32 i;
    a->r[0] = r4;
    a->r[1] = r5;
    a->r[2] = r6;
    a->r[3] = r7;
    for (i = 0; i < 8; i++) {
        a->fr[i] = 0.0f;
        a->s[i] = slot(4u * i);
    }
    for (i = 0; i < 4; i++) {
        a->rlo[i] = 0;
    }
}

void fn_8c064e48(u32 param_r4, f32 param_fr4)
{
    TcArgs a;
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = param_r4, r5 = 0, r6 = 0, r7 = 0;
    u32 r8 = sh4_r(8), r9 = sh4_r(9), r10 = sh4_r(10), r11 = sh4_r(11), r12 = sh4_r(12), r13 = sh4_r(13);
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = param_fr4;
    f32 fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f, fr10 = 0.0f;
    u32 fpul = 0;
    int t = 0;

    /* prologue: mov.l r13..r8,@-r15; sts.l PR,@-r15 (PR not modelled); add #-0x15c,r15 */
    wr32(0x8cffdffcu, r13);
    wr32(0x8cffdff8u, r12);
    wr32(0x8cffdff4u, r11);
    wr32(0x8cffdff0u, r10);
    wr32(0x8cffdfecu, r9);
    wr32(0x8cffdfe8u, r8);
    wr32(0x8cffdfe4u, 0);
    r0 = 0xfffffea4u;
    r2 = 0x8c0fd670u;
    set_slot(0x14, r4);
    r3 = rd32(r2);
    set_slot(0, r3);
    r3 = 0x8c0a84b4u;
    r1 = rd32(r3);
    r0 = 0x60u;
    set_slot(r0, r1);
    goto L_8c065c20;

L_8c064e6e:
    r2 = slot(0);
    r3 = rd32(r2);
    t = ((s32)r3 > 0);
    if (t) goto L_8c064e7a;
    goto L_8c065c10;

L_8c064e7a:
    fr3 = 1.0f;
    r0 = 0x10u;
    set_slotf(r0, fr3);
    r4 = 1u;
    r3 = slot(0);
    r5 = 0x10000u;
    r2 = rd32(r3 + 0x1c);
    r6 = 0x2000u;
    r1 = rd32(r2);
    r2 = 0x8cffde88u + 0x5cu;
    r10 = 0x4000u;
    r9 = 0x8000u;
    r12 = 0x8c0553fcu;
    r7 = 0x20000000u;
    r11 = 0x80000000u;
    set_slot(0x8, r1);
    set_slot(0x30, r4);
    r0 = slot(0x8) & 0x4u;
    wr32(r2, r0);
    r0 = slot(0x8);
    r3 = slot(0x8);
    r0 = r0 & 0x40u;
    r13 = r0;
    r3 = r3 & r5;
    set_slot(0x24, r3);
    r0 = slot(0x8);
    r2 = slot(0x8);
    r0 = r0 & 0x8u;
    r2 = r2 & r6;
    r8 = r0;
    set_slot(0x38, r2);
    r0 = 0x58u;
    r1 = slot(0x8) & r4;
    set_slot(r0, r1);
    r0 = 0x50u;
    r3 = slot(0x8) & r9;
    set_slot(r0, r3);
    r2 = slot(0x8) & r10;
    set_slot(0x28, r2);
    r0 = slot(0x8) & 0x2u;
    set_slot(0x3c, r0);
    r0 = 0x54u;
    r2 = slot(0x8) & r11;
    set_slot(r0, r2);
    r0 = 0x5cu;
    r3 = slot(0x8) & r7;
    set_slot(0x2c, r3);
    r2 = slot(r0);
    t = (r2 == 0);
    if (t) goto L_8c064f4c;

    /* 8c064eee: jsr @r12 (8c0553fc), delay slot r4 = @r15 + 0xc */
    r4 = slot(0) + 0xcu;
    /* r14 stays live in the harness (callees advance it): no set_r here */
    init_args(&a, r4, r5, r6, r7);
    r0 = tc_call(r12, &a);
    t = (r13 == 0);
    if (t) goto L_8c064f18;

    r2 = slot(0x24);
    if (r2 != 0) goto L_8c064f28;
    r3 = slot(0);
    r1 = 0x8cffde88u + 0x120u;
    r2 = rd32(r3 + 0x1c) + 0x40u;
    r0 = rd32(r2);
    r3 = rd32(r2 + 4);
    wr32(r1, r0);
    wr32(r1 + 4, r3);
    r0 = rd32(r2 + 8);
    wr32(r1 + 8, r0);
    goto L_8c064f28;

L_8c064f18:
    r5 = 0x8cffde88u + 0x120u;
    fr4 = 1.0f;
    r4 = r5 + 0x8u;
    wrf32(r5, fr4);
    wrf32(r4, fr4);
    r4 -= 4u;
    wrf32(r4, fr4);

L_8c064f28:
    if (r8 == 0) goto L_8c064f44;
    r3 = slot(0x38);
    if (r3 == 0) goto L_8c064f36;
    goto L_8c06519c;

L_8c064f36:
    r3 = slot(0);
    r0 = 0x60u;
    r2 = rd32(r3 + 0x1c);
    fr3 = rdf32(r2 + 0x60);
    r0 = 0x10u;
    set_slotf(r0, fr3);
    goto L_8c06519c;

L_8c064f44:
    r0 = 0x10u;
    fr3 = 1.0f;
    set_slotf(r0, fr3);
    goto L_8c06519c;

L_8c064f4c:
    r0 = slot(0x8);
    t = (r1 == 0);
    r0 = r0 & 0x10u;
    r11 = r0;
    if (!t) goto L_8c064f5a;
    goto L_8c065098;

L_8c064f5a:
    /* jsr @r12 (8c0553fc), delay slot r4 = @r15 + 0xc */
    r4 = slot(0) + 0xcu;
    /* r14 stays live in the harness (callees advance it): no set_r here */
    init_args(&a, r4, r5, r6, r7);
    r0 = tc_call(r12, &a);

    r4 = slot(0);
    r0 = 0x78u;
    r4 = rd32(r4 + 0x1c);
    r3 = rd32(r4 + 0x78);
    set_slot(0x64, r3);
    r2 = rd32(r4 + 0x7c);
    set_slot(0x68, r2);
    r4 = rd32(r4 + 0x70);
    fr3 = 1.0f;
    t = (r4 == 0);
    if (t) goto L_8c064fa8;
    r0 = 0x28u;
    fr4 = rdf32(r4 + 0x28);
    goto L_8c064faa;

L_8c064fa8:
    fr4 = 0.0f;

L_8c064faa:
    fr3 = fr3 / fr4;
    r0 = 0x4cu;
    set_slotf(r0, fr3);
    r0 = 0x70u;
    r4 = slot(0);
    r4 = rd32(r4 + 0x1c);
    r4 = rd32(r4 + 0x70);
    fr3 = 1.0f;
    t = (r4 == 0);
    if (t) goto L_8c064fc4;
    r0 = 0x2cu;
    fr4 = rdf32(r4 + 0x2c);
    goto L_8c064fc6;

L_8c064fc4:
    fr4 = 0.0f;

L_8c064fc6:
    fr3 = fr3 / fr4;
    r0 = 0x40u;
    fr0 = 1.0f;
    set_slotf(r0, fr3);
    r0 = 0x8c065094u;
    fr2 = rdf32(0x8c065094u);
    r0 = 0x4cu;
    fr1 = slotf(r0);
    r0 = 0x70u;
    fr1 = fr1 * fr2;
    set_slotf(r0, fr1);
    r0 = 0x40u;
    fr3 = slotf(r0);
    r0 = 0x74u;
    fr3 = fr3 * fr2;
    fr2 = 1.0f;
    set_slotf(r0, fr3);
    r0 = 0x64u;
    r3 = slot(r0);
    r0 = 0x48u;
    fpul = r3;
    fr3 = (f32)(s32)fpul;
    fr2 = fr2 / fr3;
    set_slotf(r0, fr2);
    r0 = 0x68u;
    r3 = slot(r0);
    r0 = 0x44u;
    fpul = r3;
    fr3 = (f32)(s32)fpul;
    fr0 = fr0 / fr3;
    set_slotf(r0, fr0);
    r0 = 0x50u;
    r3 = slot(r0);
    t = (r3 == 0);
    if (!t) goto L_8c065018;
    r3 = slot(0);
    r2 = rd32(r3 + 0x1c);
    r0 = 0x80u;
    r1 = rd32(r2 + r0);
    r0 = 0x6cu;
    set_slot(r0, r1);

L_8c065018:
    t = (r13 == 0);
    if (t) goto L_8c06503c;
    r2 = slot(0x24);
    if (r2 != 0) goto L_8c06504c;
    r3 = slot(0);
    r1 = 0x8cffde88u + 0x120u;
    r2 = rd32(r3 + 0x1c) + 0x40u;
    r0 = rd32(r2);
    r3 = rd32(r2 + 4);
    wr32(r1, r0);
    wr32(r1 + 4, r3);
    r0 = rd32(r2 + 8);
    wr32(r1 + 8, r0);
    goto L_8c06504c;

L_8c06503c:
    r5 = 0x8cffde88u + 0x120u;
    fr4 = 1.0f;
    r4 = r5 + 0x8u;
    wrf32(r5, fr4);
    wrf32(r4, fr4);
    r4 -= 4u;
    wrf32(r4, fr4);

L_8c06504c:
    t = (r11 == 0);
    if (t) goto L_8c065064;
    r3 = slot(0x28);
    t = (r3 == 0);
    if (!t) goto L_8c06506a;
    r3 = slot(0);
    r2 = rd32(r3 + 0x1c);
    r0 = 0x38u;
    fr3 = rdf32(r2 + 0x38);
    r0 = 0x18u;
    set_slotf(r0, fr3);
    goto L_8c06506a;

L_8c065064:
    r0 = 0x18u;
    fr3 = 1.0f;
    set_slotf(r0, fr3);

L_8c06506a:
    t = (r8 == 0);
    if (t) goto L_8c065086;
    r2 = slot(0x38);
    t = (r2 == 0);
    if (t) goto L_8c065078;
    goto L_8c06519c;

L_8c065078:
    r3 = slot(0);
    r0 = 0x60u;
    r2 = rd32(r3 + 0x1c);
    fr3 = rdf32(r2 + 0x60);
    r0 = 0x10u;
    set_slotf(r0, fr3);
    goto L_8c06519c;

L_8c065086:
    r0 = 0x10u;
    fr3 = 1.0f;
    set_slotf(r0, fr3);
    goto L_8c06519c;

L_8c065098:
    r2 = slot(0x3c);
    t = (r2 == 0);
    if (t) goto L_8c06511c;
    r0 = 0x54u;
    r2 = slot(r0);
    t = (r2 == 0);
    if (t) goto L_8c0650fc;

    r2 = slot(0);
    r0 = 0x64u;
    fr3 = 1.0f;
    r3 = rd32(r2 + 0x1c);
    r4 = 0x8c0fd680u;
    fr2 = rdf32(r3 + 0x64);
    t = (fr2 == fr3);
    if (t) goto L_8c0650e0;
    r5 = 0x1bu;
    wr32(r4, r5);
    r2 = slot(0);
    r3 = rd32(r2 + 0x1c) + 0x40u;
    r1 = rd32(r3);
    r0 = rd32(r3 + 4);
    wr32(r4 + 4, r1);
    wr32(r4 + 8, r0);
    r1 = rd32(r3 + 8);
    wr32(r4 + 0xc, r1);
    r2 = slot(0);
    r3 = rd32(r2 + 0x1c) + 0x40u;
    r1 = rd32(r3);
    r0 = rd32(r3 + 4);
    wr32(r4 + 0x10, r1);
    wr32(r4 + 0x14, r0);
    r1 = rd32(r3 + 8);
    wr32(r4 + 0x18, r1);
    goto L_8c0650e4;

L_8c0650e0:
    r3 = 0x8u;
    wr32(r4, r3);

L_8c0650e4:
    r2 = slot(0);
    r0 = 0x64u;
    r3 = rd32(r2 + 0x1c);
    fr3 = rdf32(r3 + 0x64);
    r0 = 0x30u;
    wrf32(r4 + r0, fr3);
    r0 = 0x60u;
    r3 = slot(0);
    r2 = rd32(r3 + 0x1c);
    fr3 = rdf32(r2 + 0x60);
    r0 = 0x2cu;
    wrf32(r4 + r0, fr3);

L_8c0650fc:
    t = (r11 == 0);
    if (t) goto L_8c065114;
    r2 = slot(0x28);
    if (r2 != 0) goto L_8c06519c;
    r3 = slot(0);
    r2 = rd32(r3 + 0x1c);
    r0 = 0x38u;
    fr3 = rdf32(r2 + 0x38);
    r0 = 0x18u;
    set_slotf(r0, fr3);
    goto L_8c06519c;

L_8c065114:
    r0 = 0x18u;
    fr3 = 1.0f;
    set_slotf(r0, fr3);
    goto L_8c06519c;

L_8c06511c:
    t = (r3 == 0);
    if (t) goto L_8c06519c;
    t = (r13 == 0);
    if (t) goto L_8c065140;
    r2 = slot(0x24);
    t = (r2 == 0);
    if (!t) goto L_8c065140;

    r2 = slot(0);
    r1 = 0x8cffde88u + 0x120u;
    r3 = rd32(r2 + 0x1c) + 0x40u;
    r0 = rd32(r3);
    r2 = rd32(r3 + 4);
    wr32(r1, r0);
    wr32(r1 + 4, r2);
    r0 = rd32(r3 + 8);
    wr32(r1 + 8, r0);

L_8c065140:
    t = (r11 == 0);
    if (t) goto L_8c065158;
    r0 = slot(0x28);
    t = (r0 == 0);
    if (!t) goto L_8c06515e;
    r1 = slot(0);
    r3 = rd32(r1 + 0x1c);
    r0 = 0x38u;
    fr3 = rdf32(r3 + 0x38);
    r0 = 0x18u;
    set_slotf(r0, fr3);
    goto L_8c06515e;

L_8c065158:
    r0 = 0x18u;
    fr3 = 1.0f;
    set_slotf(r0, fr3);

L_8c06515e:
    r3 = slot(0);
    r2 = rd32(r3);
    t = ((s32)r2 > (s32)r4);
    if (!t) goto L_8c065198;

    /* jsr @r12 (8c0553fc), delay slot r4 = @r15 + 0xc */
    r4 = slot(0) + 0xcu;
    /* r14 stays live in the harness (callees advance it): no set_r here */
    init_args(&a, r4, r5, r6, r7);
    r0 = tc_call(r12, &a);
    r5 = 0x8cffde88u + 0x114u;
    fr4 = 0.0f;
    r4 = r5 + 0x8u;
    wrf32(r5, fr4);
    wrf32(r4, fr4);
    r4 -= 4u;
    wrf32(r4, fr4);
    r2 = slot(0);
    r3 = rd32(r2 + 0x1c);
    r0 = 0x70u;
    r1 = rd32(r3 + r0);
    t = (r1 == 0);
    if (t) goto L_8c06519c;
    r1 = 2u;
    set_slot(0x30, r1);
    goto L_8c06519c;

L_8c065198:
    r2 = 0;
    set_slot(0x30, r2);

L_8c06519c:
    r13 = slot(0);
    r13 = rd32(r13 + 4);
    set_slot(4, r13);

L_8c0651a2:
    r3 = slot(4);
    r1 = slot(0x14);
    r2 = rd32(r3 + 0x20);
    t = (r1 >= r2);
    if (t) goto L_8c0651b0;
    goto L_8c065bdc;

L_8c0651b0:
    r3 = slot(4);
    r1 = slot(0x14);
    r2 = rd32(r3 + 0x24);
    t = (r1 > r2);
    if (!t) goto L_8c0651be;
    goto L_8c065ba4;

L_8c0651be:
    r2 = slot(4);
    r12 = 0x14u;
    r1 = slot(0x14);
    r3 = rd32(r2 + 0x20);
    r1 = r1 - r3;
    r0 = r12;
    r2 = 0x8c067d18u;
    init_args(&a, r4, r5, r6, r7);
    a.rlo[0] = r0;
    a.rlo[1] = r1;
    a.rlo[2] = r2;
    a.rlo[3] = r3;
    r0 = tc_call(0x8c067d18u, &a);
    r11 = r0;

    r3 = slot(4);
    r4 = 6u;
    r2 = rd32(r3);
    t = ((r2 & r4) == 0);
    if (t) goto L_8c06526c;

    r1 = slot(0);
    r0 = 0x5cu;
    r4 = 0x8cffde88u + 0x12cu;
    r5 = r1;
    r3 = rd32(r1 + r0);
    r5 = r5 + 0x50u;
    init_args(&a, r4, r5, r6, r7);
    r0 = tc_call(r3, &a);
    if (r0 != 0) goto L_8c0651f6;
    goto L_8c065ba4;

L_8c0651f6:
    r2 = 0x8cffde88u + 0x150u;
    r3 = 0x8cffde88u + 0x108u;
    r1 = rd32(r2);
    r0 = rd32(r2 + 4);
    wr32(r3, r1);
    wr32(r3 + 4, r0);
    r1 = rd32(r2 + 8);
    r0 = 0x8cffde88u + 0xf0u;
    wr32(r3 + 8, r1);
    r4 = slot(4);
    r3 = 0x8cffde88u + 0xfcu;
    r2 = rd32(r4 + 8);
    r1 = rd32(r4 + 0xc);
    wr32(r3, r2);
    wr32(r3 + 4, r1);
    r2 = rd32(r4 + 0x10);
    wr32(r3 + 8, r2);
    r3 = rd32(r4 + 0x30);
    r2 = rd32(r4 + 0x34);
    wr32(r0, r3);
    wr32(r0 + 4, r2);
    r3 = rd32(r4 + 0x38);
    wr32(r0 + 8, r3);
    r0 = rd32(r4);
    t = ((r0 & 0x4u) == 0);
    if (t) goto L_8c0652d6;

    r3 = 0x8cffde88u + 0x108u;
    r4 = 0xfffffffbu;
    r5 = slot(4);
    r0 = 0x8cffde88u + 0xf0u;
    r2 = rd32(r3);
    r1 = rd32(r3 + 4);
    wr32(r5 + 0x14, r2);
    wr32(r5 + 0x18, r1);
    r2 = rd32(r3 + 8);
    wr32(r5 + 0x1c, r2);
    r3 = rd32(r0);
    r2 = rd32(r0 + 4);
    wr32(r5 + 0x30, r3);
    wr32(r5 + 0x34, r2);
    r3 = rd32(r0 + 8);
    wr32(r5 + 0x38, r3);
    r3 = rd32(r5);
    r3 = r3 & r4;
    wr32(r5, r3);
    goto L_8c0652d6;

L_8c06526c:
    r1 = slot(0);
    r3 = 0x8cffde88u + 0x12cu;
    r1 = r1 + 0x20u;
    r2 = rd32(r1);
    r0 = rd32(r1 + 4);
    wr32(r3, r2);
    wr32(r3 + 4, r0);
    r0 = rd32(r1 + 0xc);
    r2 = rd32(r1 + 8);
    wr32(r3 + 8, r2);
    wr32(r3 + 0xc, r0);
    r0 = rd32(r1 + 0x14);
    r2 = rd32(r1 + 0x10);
    wr32(r3 + 0x10, r2);
    wr32(r3 + 0x14, r0);
    r0 = rd32(r1 + 0x1c);
    r2 = rd32(r1 + 0x18);
    wr32(r3 + 0x18, r2);
    wr32(r3 + 0x1c, r0);
    r0 = rd32(r1 + 0x24);
    r2 = rd32(r1 + 0x20);
    wr32(r3 + 0x20, r2);
    wr32(r3 + 0x24, r0);
    r0 = rd32(r1 + 0x2c);
    r2 = rd32(r1 + 0x28);
    wr32(r3 + 0x28, r2);
    wr32(r3 + 0x2c, r0);
    r4 = slot(4);
    r2 = rd32(r4 + 0x14);
    r1 = rd32(r4 + 0x18);
    r3 = 0x8cffde88u + 0x108u;
    wr32(r3, r2);
    wr32(r3 + 4, r1);
    r2 = rd32(r4 + 0x1c);
    r0 = 0x8cffde88u + 0xfcu;
    r1 = 0x8cffde88u + 0xf0u;
    wr32(r3 + 8, r2);
    r3 = rd32(r4 + 8);
    r2 = rd32(r4 + 0xc);
    wr32(r0, r3);
    wr32(r0 + 4, r2);
    r3 = rd32(r4 + 0x10);
    wr32(r0 + 8, r3);
    r3 = rd32(r4 + 0x30);
    r2 = rd32(r4 + 0x34);
    wr32(r1, r3);
    wr32(r1 + 4, r2);
    r3 = rd32(r4 + 0x38);
    wr32(r1 + 8, r3);

L_8c0652d6:
    r0 = rd32(slot(4));
    t = ((r0 & 0x40u) == 0);
    if (t) goto L_8c0652ee;
    r5 = 0x8cffde88u + 0x12cu;
    r6 = slot(4) + 0x30u;
    r13 = 0x8c062d38u;
    r4 = 0x8cffde88u + 0xf0u;
    init_args(&a, r4, r5, r6, r7);
    r0 = tc_call(r13, &a);

L_8c0652ee:
    r0 = rd32(slot(4));
    if ((r0 & 0x8u) != 0) goto L_8c0653e2;

    /* FPU section */
    fpul = r11;
    fr3 = (f32)(s32)fpul;
    r0 = 0xf0u;
    fr2 = slotf(r0);
    r0 = 0xfcu;
    fr0 = fr3;
    fr4 = fr3;
    fr3 = slotf(r0);
    r0 = 0xfcu;
    fr3 = fr3 + fr0 * fr2;
    set_slotf(r0, fr3);
    r0 = 0x8c065408u;
    fr5 = rdf32(0x8c065408u);
    r0 = 0xf4u;
    r3 = slot(4);
    fr3 = slotf(r0);
    r0 = 0x28u;
    fr2 = rdf32(r3 + r0);
    fr3 = fr3 * fr4;
    r0 = 0x100u;
    fr2 = fr2 * fr4;
    fr2 = fr2 * fr4;
    fr2 = fr2 * fr5;
    fr3 = fr3 - fr2;
    fr2 = slotf(r0);
    r0 = 0x100u;
    fr2 = fr2 + fr3;
    set_slotf(r0, fr2);
    r0 = 0xf8u;
    fr3 = slotf(r0);
    r0 = 0x104u;
    fr2 = slotf(r0);
    fr2 = fr2 + fr0 * fr3;
    r4 = 0x200000u;
    r0 = 0x104u;
    set_slotf(r0, fr2);
    r3 = slot(8);
    t = ((r3 & r4) == 0);
    if (t) goto L_8c0653e2;

    r7 = slot(4);
    r2 = 0x8c067d18u;
    r1 = rd32(r7 + 0x24);
    r3 = rd32(r7 + 0x20);
    r1 = r1 - r3;
    r0 = r12;
    init_args(&a, r4, r5, r6, r7);
    a.rlo[0] = r0;
    a.rlo[1] = r1;
    a.rlo[2] = r2;
    a.rlo[3] = r3;
    r0 = tc_call(0x8c067d18u, &a);
    r6 = r0;
    r0 = 0x10u;
    fr3 = rdf32(r7 + r0);
    r6 = r6 - r11;
    r3 = r6;
    r6 = r6 << 8;
    r5 = 0xbcu;
    r0 = 0x104u;
    fr5 = slotf(r0);
    fr5 = fr5 - fr3;
    fr3 = rdf32(r7 + 8);
    r6 = r6 << 2;
    r6 = r6 - r3;
    r5 = 0x8cffde88u + 0xbcu;
    r0 = 0xfcu;
    fr4 = slotf(r0);
    r4 = r5;
    r4 = r4 + 4u;
    fr4 = fr4 - fr3;
    wrf32(r5, fr4);
    wrf32(r4, fr5);
    r0 = 0xf4u;
    fr3 = slotf(r0);
    fpul = (u32)sh4_ftrc(fr3);
    r2 = fpul;
    r3 = r2;
    r2 = r2 << 8;
    r2 = r2 << 2;
    r2 = r2 << 1;
    r2 = r2 - r3;
    r6 = r6 + r2;
    fpul = r6;
    r5 = 0xb4u;
    r0 = 0xbcu;
    sh4_fsca(fpul, &fr0, &fr1);
    r5 = 0x8cffde88u + 0xb4u;
    r4 = r5;
    r4 = r4 + 4u;
    r7 = 0xbcu;
    r3 = 0x8cffde88u + 0xbcu;
    r2 = 0xacu;
    wrf32(r4, fr0);
    r7 = 0x8cffde88u + 0xbcu;
    r4 = 0xb4u;
    r6 = r7;
    wrf32(r5, fr1);
    r2 = 0x8cffde88u + 0xacu;
    r5 = 0xacu;
    r4 = 0x8cffde88u + 0xb4u;
    r1 = rd32(r3);
    r6 = r6 + 4u;
    r5 = 0x8cffde88u + 0xacu;
    r0 = rd32(r3 + 4);
    wr32(r2, r1);
    wr32(r2 + 4, r0);
    fr8 = rdf32(r4);
    r4 = r4 + 4u;
    fr6 = rdf32(r5);
    r5 = r5 + 4u;
    fr5 = rdf32(r4);
    fr4 = rdf32(r5);
    fr2 = fr5;
    fr3 = fr8;
    fr3 = fr3 * fr6;
    fr2 = fr2 * fr4;
    fr5 = fr5 * fr6;
    fr0 = fr4;
    fr7 = fr3;
    fr7 = fr7 - fr2;
    fr5 = fr5 + fr0 * fr8;
    wrf32(r7, fr7);
    fr4 = fr5;
    wrf32(r6, fr4);

L_8c0653e2:
    r2 = slot(0x2c);
    t = (r2 == 0);
    if (!t) goto L_8c065436;
    goto L_8c065414;

L_8c065414:
    r6 = 0x8cffde88u + 0x108u;
    r4 = 0x8cffde88u + 0xfcu;
    r5 = r6;
    fr8 = rdf32(r4);
    r4 = r4 + 4u;
    fr7 = rdf32(r5);
    r5 = r5 + 4u;
    fr9 = rdf32(r4);
    r4 = r4 + 4u;
    fr6 = rdf32(r5);
    r5 = r5 + 4u;
    fr7 = fr7 + fr8;
    fr4 = rdf32(r4);
    fr5 = rdf32(r5);
    fr6 = fr6 + fr9;
    fr5 = fr5 + fr4;
    wrf32(r5, fr5);
    r5 = r5 - 4u;
    wrf32(r5, fr6);
    wrf32(r6, fr7);

L_8c065436:
    r2 = slot(8);
    r4 = 0x01000000u;
    t = ((r2 & r4) == 0);
    if (t) goto L_8c065446;
    r1 = slot(4);
    r3 = rd32(r1 + 0x2c);
    set_slot(0xc, r3);
    goto L_8c06544a;

L_8c065446:
    r1 = 0u;
    set_slot(0xc, r1);

L_8c06544a:
    r4 = 0x8001e000u;
    r3 = slot(8);
    r8 = 0x8c0fc3a8u;
    r9 = 0x8c0fc3acu;
    t = ((r3 & r4) == 0);
    if (!t) goto L_8c06545a;
    goto L_8c065644;

L_8c06545a:
    r11 = slot(4);
    r0 = 0x20u;
    r10 = slot(0x14);
    r4 = r11;
    r4 = rd32(r4 + 0x20);
    r11 = rd32(r11 + 0x24);
    r10 = r10 - r4;
    fpul = r10;
    r11 = r11 - r4;
    fr3 = (f32)(s32)fpul;
    fpul = r11;
    fr2 = (f32)(s32)fpul;
    set_slotf(r0, fr3);
    r0 = 0x1cu;
    set_slotf(r0, fr2);
    r3 = slot(0x24);
    t = (r3 == 0);
    if (t) goto L_8c0654fc;
    t = ((s32)r10 >= (s32)r11);
    if (t) goto L_8c0654e6;

    r0 = 0x20u;
    r3 = 0x120u;
    set_slotf(r0, fr3);
    r0 = 0x1cu;
    set_slotf(r0, fr2);
    r0 = 0x1cu;
    fr3 = 0.0f;
    r3 = r3 + 0x8cffde88u;
    r12 = slot(4);
    r13 = slot(4);
    r12 = r12 + 0x4cu;
    set_slot(0x34, r3);
    fr2 = slotf(r0);
    t = (fr2 > fr3);
    r13 = r13 + 0x40u;
    if (!t) goto L_8c0654d6;

    r0 = 0x20u;
    r5 = r12;
    fr10 = slotf(r0);
    r4 = r13;
    r6 = r3;
    set_slot(0x34, r3);
    fr10 = fr10 / fr2;
    fr7 = rdf32(r5);
    r5 = r5 + 4u;
    fr8 = rdf32(r4);
    r4 = r4 + 4u;
    r6 = r6 + 8u;
    fr6 = rdf32(r5);
    r5 = r5 + 4u;
    fr9 = rdf32(r4);
    r4 = r4 + 4u;
    fr7 = fr7 - fr8;
    fr4 = rdf32(r5);
    fr5 = rdf32(r4);
    fr6 = fr6 - fr9;
    fr4 = fr4 - fr5;
    fr0 = fr10;
    fr5 = fr5 + fr0 * fr4;
    fr9 = fr9 + fr0 * fr6;
    fr8 = fr8 + fr0 * fr7;
    wrf32(r6, fr5);
    r6 = r6 - 4u;
    wrf32(r6, fr9);
    r3 = slot(0x34);
    wrf32(r3, fr8);
    goto L_8c0654fc;

L_8c0654d6:
    r1 = rd32(r13);
    r2 = rd32(r13 + 4);
    wr32(r3, r1);
    wr32(r3 + 4, r2);
    r1 = rd32(r13 + 8);
    wr32(r3 + 8, r1);
    goto L_8c0654fc;

L_8c0654e6:
    r0 = slot(0);
    r2 = 0x8cffde88u + 0x120u;
    r3 = rd32(r0 + 0x1c);
    r3 = r3 + 0x50u;
    r1 = rd32(r3);
    r0 = rd32(r3 + 4);
    wr32(r2, r1);
    wr32(r2 + 4, r0);
    r1 = rd32(r3 + 8);
    wr32(r2 + 8, r1);

L_8c0654fc:
    r0 = 0x54u;
    r13 = 0x8c04f154u;
    r3 = slot(r0);
    t = (r3 == 0);
    if (t) goto L_8c065556;
    r3 = slot(0x3c);
    t = (r3 == 0);
    if (t) goto L_8c065556;
    r3 = 0x8c0fd680u;
    t = ((s32)r10 >= (s32)r11);
    wr32(r8, r3);
    if (t) goto L_8c06554c;

    r0 = 0x20u;
    r12 = slot(0);
    fr7 = slotf(r0);
    r0 = 0x1cu;
    r12 = rd32(r12 + 0x1c);
    fr6 = slotf(r0);
    r0 = 0x5cu;
    fr5 = rdf32(r12 + 0x5c);
    r0 = 0x4cu;
    fr4 = rdf32(r12 + 0x4c);
    init_args(&a, r4, r5, r6, r7);
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    a.fr[3] = fr7;
    fr0 = tc_callf(0x8c04f154u, &a);
    wrf32(r9, fr0);
    goto L_8c065556;

L_8c06554c:
    r2 = slot(0);
    r0 = 0x5cu;
    r3 = rd32(r2 + 0x1c);
    fr3 = rdf32(r3 + 0x5c);
    wrf32(r9, fr3);

L_8c065556:
    r3 = slot(0x38);
    t = (r3 == 0);
    if (t) goto L_8c065598;
    t = ((s32)r10 >= (s32)r11);
    if (t) goto L_8c06557c;

    r0 = 0x20u;
    r12 = slot(0);
    fr7 = slotf(r0);
    r0 = 0x1cu;
    r12 = rd32(r12 + 0x1c);
    fr6 = slotf(r0);
    r0 = 0x64u;
    fr5 = rdf32(r12 + 0x64);
    r0 = 0x60u;
    fr4 = rdf32(r12 + 0x60);
    init_args(&a, r4, r5, r6, r7);
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    a.fr[3] = fr7;
    fr0 = tc_callf(0x8c04f154u, &a);
    r0 = 0x10u;
    set_slotf(r0, fr0);
    goto L_8c065588;

L_8c06557c:
    r2 = slot(0);
    r0 = 0x64u;
    r3 = rd32(r2 + 0x1c);
    fr3 = rdf32(r3 + 0x64);
    r0 = 0x10u;
    set_slotf(r0, fr3);

L_8c065588:
    fr4 = rdf32(0x8c065630u);
    r0 = 0x10u;
    fr3 = slotf(r0);
    t = (fr4 > fr3);
    if (!t) goto L_8c065598;
    goto L_8c065bdc;

L_8c065598:
    r3 = slot(0x28);
    t = (r3 == 0);
    if (t) goto L_8c0655ca;
    t = ((s32)r10 >= (s32)r11);
    if (t) goto L_8c0655be;

    r0 = 0x20u;
    r12 = slot(0);
    fr7 = slotf(r0);
    r0 = 0x1cu;
    r12 = rd32(r12 + 0x1c);
    fr6 = slotf(r0);
    r0 = 0x3cu;
    fr5 = rdf32(r12 + 0x3c);
    r0 = 0x38u;
    fr4 = rdf32(r12 + 0x38);
    init_args(&a, r4, r5, r6, r7);
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    a.fr[3] = fr7;
    fr0 = tc_callf(0x8c04f154u, &a);
    r0 = 0x18u;
    set_slotf(r0, fr0);
    goto L_8c0655ca;

L_8c0655be:
    r2 = slot(0);
    r0 = 0x3cu;
    r3 = rd32(r2 + 0x1c);
    fr3 = rdf32(r3 + 0x3c);
    r0 = 0x18u;
    set_slotf(r0, fr3);

L_8c0655ca:
    r0 = 0x50u;
    r3 = slot(r0);
    t = (r3 == 0);
    if (t) goto L_8c065644;

    r3 = slot(0);
    r0 = 0x88u;
    r2 = rd32(r3 + 0x1c);
    r1 = rd32(r2 + r0);
    t = ((s32)r1 > 0);
    if (!t) goto L_8c0655f2;

    r12 = slot(0);
    r1 = r10;
    r0 = 0x88u;
    r12 = rd32(r12 + 0x1c);
    r3 = 0x8c067dc0u;
    r12 = rd32(r12 + r0);
    r0 = r12;
    init_args(&a, r4, r5, r6, r7);
    a.rlo[0] = r0;
    a.rlo[1] = r1;
    a.rlo[2] = r2;
    a.rlo[3] = r3;
    r0 = tc_call(0x8c067dc0u, &a);
    r11 = r0;
    goto L_8c0655f6;

L_8c0655f2:
    r12 = r11;
    r11 = r10;

L_8c0655f6:
    t = ((s32)r11 >= (s32)r12);
    if (t) goto L_8c065638;

    fpul = r11;
    r10 = slot(0);
    r0 = 0x84u;
    r10 = rd32(r10 + 0x1c);
    fr3 = (f32)(s32)fpul;
    fpul = r12;
    r3 = rd32(r10 + r0);
    r0 = 0x80u;
    r3 = r3 + 1u;
    fr2 = (f32)(s32)fpul;
    fpul = r3;
    r3 = rd32(r10 + r0);
    fr7 = fr3;
    fr1 = (f32)(s32)fpul;
    fpul = r3;
    fr6 = fr2;
    fr0 = (f32)(s32)fpul;
    fr5 = fr1;
    fr4 = fr0;
    init_args(&a, r4, r5, r6, r7);
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    a.fr[3] = fr7;
    fr0 = tc_callf(0x8c04f154u, &a);
    fpul = (u32)sh4_ftrc(fr0);
    r0 = 0x6cu;
    r3 = fpul;
    set_slot(0x6c, r3);
    goto L_8c065644;

L_8c065638:
    r1 = slot(0);
    r0 = 0x84u;
    r3 = rd32(r1 + 0x1c);
    r2 = rd32(r3 + r0);
    r0 = 0x6cu;
    set_slot(r0, r2);

L_8c065644:
    r0 = 0x5cu;
    r10 = 0x8c061f60u;
    r11 = 0x8c063198u;
    r3 = slot(r0);
    t = (r3 == 0);
    if (t) goto L_8c0656f0;

    r6 = 0x8cffde88u + 0x108u;
    r5 = 0x8c0fd58cu;
    r4 = 0x8cffde88u + 0xe4u;
    init_args(&a, r4, r5, r6, r7);
    r0 = tc_call(r11, &a);
    r5 = 0x8cffde88u + 0xe4u;
    r4 = 0x8cffde88u + 0xd4u;
    init_args(&a, r4, r5, r6, r7);
    r0 = tc_call(r10, &a);
    if (r0 != 0) goto L_8c06566e;
    goto L_8c065bdc;

L_8c06566e:
    r11 = 0x8cffde88u + 0x120u;
    r0 = 0x10u;
    r13 = 0x8cffde88u + 0xd4u;
    r4 = 0x8c0fc3b0u;
    fr4 = slotf(r0);
    r5 = r11;
    r12 = 0x8c075768u;
    wrf32(r4, fr4);
    r4 = r13;
    /* r14 stays live in the harness (callees advance it): no set_r here */
    init_args(&a, r4, r5, r6, r7);
    r0 = tc_call(r12, &a);
    r0 = 0x4u;
    fr2 = 1.0f;
    fr3 = rdf32(r13 + r0);
    r5 = r11;
    fr3 = fr3 + fr2;
    wrf32(r13 + r0, fr3);
    r4 = r13;
    /* r14 stays live in the harness (callees advance it): no set_r here */
    init_args(&a, r4, r5, r6, r7);
    r0 = tc_call(r12, &a);
    r0 = 0x4u;
    fr2 = 1.0f;
    fr3 = rdf32(r13 + r0);
    r5 = r11;
    fr3 = fr3 - fr2;
    wrf32(r13 + r0, fr3);
    r0 = 0x8u;
    fr3 = rdf32(r13 + r0);
    fr3 = fr3 + fr2;
    wrf32(r13 + r0, fr3);
    r4 = r13;
    /* r14 stays live in the harness (callees advance it): no set_r here */
    init_args(&a, r4, r5, r6, r7);
    r0 = tc_call(r12, &a);
    r0 = 0x4u;
    fr2 = 1.0f;
    fr3 = rdf32(r13 + r0);
    r5 = r11;
    fr3 = fr3 + fr2;
    wrf32(r13 + r0, fr3);
    r4 = r13;
    /* r14 stays live in the harness (callees advance it): no set_r here */
    init_args(&a, r4, r5, r6, r7);
    r0 = tc_call(r12, &a);
    r5 = 0xf0000000u;
    r4 = sh4_r(14) - 0x20u;
    wr32(r4, r5);
    goto L_8c065bdc;

L_8c0656f0:
    r0 = 0x58u;
    r2 = slot(r0);
    t = (r2 == 0);
    r12 = 0x20u;
    if (!t) goto L_8c0656fe;
    goto L_8c065818;

L_8c0656fe:
    r0 = 0x8c065800u;
    r4 = 0x8c0fd678u;
    fr4 = rdf32(0x8c065800u);
    r0 = 0x18u;
    fr3 = slotf(r0);
    t = (fr4 > fr3);
    r13 = rd32(r4);
    if (!t) goto L_8c065712;
    goto L_8c065bdc;

L_8c065712:
    r6 = 0x8cffde88u + 0x108u;
    r5 = 0x8c0fd58cu;
    r4 = 0x8cffde88u + 0xe4u;
    init_args(&a, r4, r5, r6, r7);
    r0 = tc_call(r11, &a);
    r5 = 0x8cffde88u + 0xe4u;
    r4 = 0x8cffde88u + 0xd4u;
    init_args(&a, r4, r5, r6, r7);
    r0 = tc_call(r10, &a);
    if (r0 != 0) goto L_8c065730;
    goto L_8c065bdc;

L_8c065730:
    r0 = 0x6cu;
    r3 = 0x8c067dc0u;
    r1 = slot(r0);
    r0 = 0x64u;
    r0 = slot(r0);
    init_args(&a, r4, r5, r6, r7);
    a.rlo[0] = r0;
    a.rlo[1] = r1;
    a.rlo[2] = r2;
    a.rlo[3] = r3;
    r0 = tc_call(r3, &a);
    fpul = r0;
    r0 = 0x70u;
    fr2 = slotf(r0);
    r0 = 0x48u;
    fr0 = slotf(r0);
    r0 = 0x6cu;
    fr3 = (f32)(s32)fpul;
    r3 = 0x8c067c64u;
    fr2 = fr2 + fr0 * fr3;
    wrf32(r13, fr2);
    r1 = slot(r0);
    r0 = 0x68u;
    r0 = slot(r0);
    init_args(&a, r4, r5, r6, r7);
    a.rlo[0] = r0;
    a.rlo[1] = r1;
    a.rlo[2] = r2;
    a.rlo[3] = r3;
    r0 = tc_call(r3, &a);
    fpul = r0;
    r0 = 0x74u;
    fr2 = slotf(r0);
    r0 = 0x44u;
    fr0 = slotf(r0);
    r0 = 0x4u;
    fr3 = (f32)(s32)fpul;
    r4 = r13;
    r4 = r4 + 0x8u;
    fr2 = fr2 + fr0 * fr3;
    wrf32(r13 + r0, fr2);
    r0 = 0x48u;
    fr3 = slotf(r0);
    r0 = 0x4cu;
    fr2 = rdf32(r13);
    fr1 = slotf(r0);
    r0 = 0x44u;
    fr2 = fr2 + fr3;
    fr2 = fr2 - fr1;
    wrf32(r4, fr2);
    fr3 = slotf(r0);
    r0 = 0x4u;
    fr2 = rdf32(r13 + r0);
    r0 = 0x40u;
    fr1 = slotf(r0);
    r0 = 0x4u;
    fr2 = fr2 + fr3;
    fr2 = fr2 - fr1;
    wrf32(r4 + r0, fr2);
    r0 = slot(4);
    r0 = rd32(r0);
    t = ((r0 & 0x10u) == 0);
    if (t) goto L_8c0657d0;

    r5 = slot(4);
    r4 = slot(0x14);
    r3 = rd32(r5 + 0x20);
    r4 = r4 - r3;
    fpul = r4;
    t = ((s32)r4 >= 0);
    fr3 = (f32)(s32)fpul;
    if (t) goto L_8c0657b2;

    r2 = 0x4f800000u;
    fpul = r2;
    fr2 = 4294967296.0f;
    fr3 = fr3 + fr2;

L_8c0657b2:
    r0 = 0x3cu;
    r3 = rd32(r5);
    fr1 = rdf32(r5 + r0);
    t = ((r3 & r12) == 0);
    fr1 = fr1 * fr3;
    fpul = (u32)sh4_ftrc(fr1);
    r4 = fpul;
    if (t) goto L_8c0657ca;

    r1 = slot(0xc);
    r1 = r1 + r4;
    set_slot(0xc, r1);
    goto L_8c0657d0;

L_8c0657ca:
    r2 = slot(0xc);
    r2 = r2 - r4;
    set_slot(0xc, r2);

L_8c0657d0:
    r0 = 0x10u;
    r3 = slot(0);
    fr6 = slotf(r0);
    r0 = 0x18u;
    fr5 = slotf(r0);
    r0 = 0x74u;
    r2 = rd32(r3 + 0x1c);
    r5 = r13;
    r7 = 0x8cffde88u + 0x120u;
    r4 = 0x8cffde88u + 0xd4u;
    r12 = 0x8c0661f4u;
    r6 = slot(0xc);
    fr4 = rdf32(r2 + r0);
    init_args(&a, r4, r5, r6, r7);
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    /* r14 stays live in the harness (callees advance it): no set_r here */
    r0 = tc_call(r12, &a);
    goto L_8c065bdc;

L_8c065818:
    r2 = slot(0x3c);
    t = (r2 == 0);
    if (!t) goto L_8c065822;
    goto L_8c065954;

L_8c065822:
    r0 = 0x8c065928u;
    fr4 = rdf32(0x8c065928u);
    r0 = 0x18u;
    fr3 = slotf(r0);
    t = (fr3 > fr4);
    if (!t) goto L_8c06590e;

    r0 = slot(4);
    r7 = slot(0xc);
    r0 = rd32(r0);
    r6 = r7;
    t = ((r0 & 0x10u) == 0);
    r5 = r7;
    if (t) goto L_8c065890;

    r13 = slot(4);
    r4 = slot(0x14);
    r3 = rd32(r13 + 0x20);
    r4 = r4 - r3;
    fpul = r4;
    t = ((s32)r4 >= 0);
    fr3 = (f32)(s32)fpul;
    if (t) goto L_8c065854;

    r2 = 0x4f800000u;
    fpul = r2;
    fr2 = 4294967296.0f;
    fr3 = fr3 + fr2;

L_8c065854:
    r0 = 0x3cu;
    r3 = rd32(r13);
    fr1 = rdf32(r13 + r0);
    t = ((r3 & r12) == 0);
    fr1 = fr1 * fr3;
    fpul = (u32)sh4_ftrc(fr1);
    r4 = fpul;
    if (t) goto L_8c06586c;

    r1 = slot(0xc);
    r1 = r1 + r4;
    set_slot(0xc, r1);
    goto L_8c065872;

L_8c06586c:
    r2 = slot(0xc);
    r2 = r2 - r4;
    set_slot(0xc, r2);

L_8c065872:
    r3 = slot(8);
    r4 = 0x100u;
    t = ((r3 & r4) == 0);
    if (t) goto L_8c06587c;
    r5 = slot(0xc);

L_8c06587c:
    r3 = slot(8);
    r4 = 0x200u;
    t = ((r3 & r4) == 0);
    if (t) goto L_8c065886;
    r6 = slot(0xc);

L_8c065886:
    r3 = slot(8);
    r4 = 0x400u;
    t = ((r3 & r4) == 0);
    if (t) goto L_8c065890;
    r7 = slot(0xc);

L_8c065890:
    r3 = slot(0);
    r0 = 0x70u;
    r13 = 0x8c0624b6u;
    r2 = rd32(r3 + 0x1c);
    r3 = 2u;
    r1 = rd32(r2 + r0);
    r0 = 0xacu;
    set_slot(r0, r1);
    r0 = 0xa8u;
    set_slot(r0, r3);
    r4 = 0x8cffde88u + 0x78u;
    init_args(&a, r4, r5, r6, r7);
    r0 = tc_call(r13, &a);
    r0 = 0x18u;
    fr4 = slotf(r0);
    r5 = 0x8cffde88u + 0x78u;
    r4 = 0x8cffde88u + 0x78u;
    r13 = 0x8c06263au;
    init_args(&a, r4, r5, r6, r7);
    a.fr[0] = fr4;
    r0 = tc_call(r13, &a);
    r0 = rd32(slot(4));
    t = ((r0 & 0x40u) == 0);
    if (t) goto L_8c0658da;

    r13 = 0x8c0613ccu;
    r4 = 0x8cffde88u + 0x78u;
    init_args(&a, r4, r5, r6, r7);
    r0 = tc_call(r13, &a);
    r4 = 0x8cffde88u + 0x12cu;
    r13 = 0x8c061664u;
    init_args(&a, r4, r5, r6, r7);
    r0 = tc_call(r13, &a);
    r13 = 0x8c06141cu;
    r4 = 0x8cffde88u + 0x78u;
    init_args(&a, r4, r5, r6, r7);
    r0 = tc_call(r13, &a);

L_8c0658da:
    r2 = 0x8cffde88u + 0x108u;
    r3 = 0x8cffde88u + 0x9cu;
    r13 = 0x8c05b410u;
    r1 = rd32(r2);
    r0 = rd32(r2 + 4);
    wr32(r3, r1);
    wr32(r3 + 4, r0);
    r1 = rd32(r2 + 8);
    wr32(r3 + 8, r1);
    init_args(&a, r4, r5, r6, r7);
    r0 = tc_call(r13, &a);
    r13 = 0x8c05ba5au;
    r4 = 0x8cffde88u + 0x78u;
    r5 = 0u;
    r6 = 7u;
    init_args(&a, r4, r5, r6, r7);
    r0 = tc_call(r13, &a);
    r13 = 0x8c05d42cu;
    r4 = 0x8cffde88u + 0x78u;
    r5 = 0u;
    /* r14 stays live in the harness (callees advance it): no set_r here */
    init_args(&a, r4, r5, r6, r7);
    r0 = tc_call(r13, &a);
    r13 = 0x8c05b41au;
    init_args(&a, r4, r5, r6, r7);
    r0 = tc_call(r13, &a);

L_8c06590e:
    r3 = 0u;
    fr3 = 0.0f;
    wr32(r8, r3);
    wrf32(r9, fr3);
    goto L_8c065bdc;

L_8c065954:
    r2 = slot(0x2c);
    t = (r2 == 0);
    if (!t) goto L_8c06595e;
    goto L_8c065bdc;

L_8c06595e:
    r3 = slot(0x30);
    t = (r3 == 0);
    if (!t) goto L_8c065968;
    goto L_8c065bdc;

L_8c065968:
    r0 = 0x18u;
    fr3 = 1.0f;
    fr2 = slotf(r0);
    t = (fr2 == fr3);
    if (!t) goto L_8c065976;
    goto L_8c065aa8;

L_8c065976:
    r2 = slot(8);
    r4 = 0x800u;
    t = ((r2 & r4) == 0);
    if (t) goto L_8c065a28;

    r4 = 0x8cffde88u + 0xfcu;
    r0 = 0x18u;
    r5 = 0x8cffde88u + 0x108u;
    r7 = 0x8cffde88u + 0xb8u;
    fr9 = rdf32(r4);
    r4 = r4 + 4u;
    fr7 = rdf32(r5);
    r5 = r5 + 4u;
    fr8 = rdf32(r4);
    r4 = r4 + 4u;
    r6 = r7;
    fr6 = rdf32(r5);
    r5 = r5 + 4u;
    r6 = r6 + 8u;
    fr5 = rdf32(r4);
    fr9 = fr9 - fr7;
    fr4 = rdf32(r5);
    fr8 = fr8 - fr6;
    fr2 = 1.0f;
    fr5 = fr5 - fr4;
    r4 = 0x8cffde88u + 0xb8u;
    wrf32(r6, fr5);
    r6 = r6 - 4u;
    wrf32(r6, fr8);
    r6 = 0x8cffde88u + 0xb8u;
    wrf32(r7, fr9);
    fr3 = slotf(r0);
    r0 = 0x8c065a24u;
    fr1 = rdf32(0x8c065a24u);
    fr2 = fr2 - fr3;
    fr7 = fr2;
    fr7 = fr7 * fr1;
    fr6 = rdf32(r4);
    r4 = r4 + 4u;
    r5 = r6;
    r5 = r5 + 8u;
    fr5 = rdf32(r4);
    r4 = r4 + 4u;
    fr6 = fr6 * fr7;
    fr4 = rdf32(r4);
    fr5 = fr5 * fr7;
    r4 = 0x8cffde88u + 0xb8u;
    fr4 = fr4 * fr7;
    wrf32(r5, fr4);
    r5 = r5 - 4u;
    wrf32(r5, fr5);
    wrf32(r6, fr6);
    r6 = 0x8cffde88u + 0x108u;
    fr8 = rdf32(r4);
    r4 = r4 + 4u;
    r5 = r6;
    fr6 = rdf32(r5);
    r5 = r5 + 4u;
    fr9 = rdf32(r4);
    r4 = r4 + 4u;
    fr7 = rdf32(r5);
    r5 = r5 + 4u;
    fr6 = fr6 + fr8;
    fr4 = rdf32(r4);
    fr5 = rdf32(r5);
    fr7 = fr7 + fr9;
    r4 = 0x8cffde88u + 0xb8u;
    fr5 = fr5 + fr4;
    wrf32(r5, fr5);
    r5 = r5 - 4u;
    wrf32(r5, fr7);
    wrf32(r6, fr6);
    r6 = 0x8cffde88u + 0xfcu;
    r5 = r6;
    fr8 = rdf32(r4);
    r4 = r4 + 4u;
    fr7 = rdf32(r5);
    r5 = r5 + 4u;
    fr9 = rdf32(r4);
    r4 = r4 + 4u;
    fr6 = rdf32(r5);
    r5 = r5 + 4u;
    fr7 = fr7 - fr8;
    fr4 = rdf32(r4);
    fr5 = rdf32(r5);
    fr6 = fr6 - fr9;
    fr5 = fr5 - fr4;
    wrf32(r5, fr5);
    r5 = r5 - 4u;
    wrf32(r5, fr6);
    wrf32(r6, fr7);
    goto L_8c065aa8;

L_8c065a28:
    /* 8c065a28: fr9/fr7 pairs from F+0xfc / F+0x108, then copy F+0x108 -> F+0xfc */
    r4 = 0x8cffde88u + 0xfcu;
    r0 = 0x18u;
    r5 = 0x8cffde88u + 0x108u;
    r7 = 0x8cffde88u + 0xb8u;
    fr9 = rdf32(r4);
    r4 = r4 + 4u;
    fr7 = rdf32(r5);
    r5 = r5 + 4u;
    fr8 = rdf32(r4);
    r4 = r4 + 4u;
    r6 = r7;
    fr6 = rdf32(r5);
    r5 = r5 + 4u;
    r6 = r6 + 8u;
    fr5 = rdf32(r4);
    fr9 = fr9 - fr7;
    fr4 = rdf32(r5);
    fr8 = fr8 - fr6;
    r4 = 0x8cffde88u + 0xb8u;
    fr5 = fr5 - fr4;
    wrf32(r6, fr5);
    r6 = r6 - 4u;
    wrf32(r6, fr8);
    r6 = 0x8cffde88u + 0xb8u;
    wrf32(r7, fr9);
    fr6 = rdf32(r4);
    r4 = r4 + 4u;
    r6 = 0x8cffde88u + 0xb8u;
    fr7 = slotf(r0);
    r5 = r6;
    fr5 = rdf32(r4);
    r4 = r4 + 4u;
    r5 = r5 + 8u;
    fr6 = fr6 * fr7;
    fr4 = rdf32(r4);
    fr5 = fr5 * fr7;
    r4 = 0x8cffde88u + 0xb8u;
    fr4 = fr4 * fr7;
    r2 = 0x8cffde88u + 0x108u;
    r3 = 0x8cffde88u + 0xfcu;
    wrf32(r5, fr4);
    r5 = r5 - 4u;
    wrf32(r5, fr5);
    wrf32(r6, fr6);
    r6 = 0x8cffde88u + 0xfcu;
    r1 = rd32(r2);
    r0 = rd32(r2 + 4);
    r5 = r6;
    wr32(r3, r1);
    wr32(r3 + 4, r0);
    r1 = rd32(r2 + 8);
    wr32(r3 + 8, r1);
    fr5 = rdf32(r5);
    r5 = r5 + 4u;
    fr8 = rdf32(r4);
    r4 = r4 + 4u;
    fr6 = rdf32(r5);
    r5 = r5 + 4u;
    fr9 = rdf32(r4);
    r4 = r4 + 4u;
    fr5 = fr5 + fr8;
    fr7 = rdf32(r5);
    fr4 = rdf32(r4);
    fr6 = fr6 + fr9;
    fr7 = fr7 + fr4;
    wrf32(r5, fr7);
    r5 = r5 - 4u;
    wrf32(r5, fr6);
    wrf32(r6, fr5);

L_8c065aa8:
    r4 = 0x8c0fd58cu;
    r13 = 0x8c061498u;
    init_args(&a, r4, r5, r6, r7);
    fr0 = tc_callf(r13, &a);
    r5 = 0x8cffde88u + 0x108u;
    r4 = 0x8cffde88u + 0xe4u;
    r13 = 0x8c061bbcu;
    init_args(&a, r4, r5, r6, r7);
    r0 = tc_call(r13, &a);
    r5 = 0x8cffde88u + 0xe4u;
    r4 = 0x8cffde88u + 0xd4u;
    init_args(&a, r4, r5, r6, r7);
    r0 = tc_call(r10, &a);
    r5 = 0x8cffde88u + 0xfcu;
    r4 = 0x8cffde88u + 0xe4u;
    r13 = 0x8c061bbcu;
    init_args(&a, r4, r5, r6, r7);
    r0 = tc_call(r13, &a);
    r5 = 0x8cffde88u + 0xe4u;
    r4 = 0x8cffde88u + 0xc4u;
    init_args(&a, r4, r5, r6, r7);
    r0 = tc_call(r10, &a);
    r0 = slot(0x30);
    t = (r0 == 2u);
    if (!t) goto L_8c065b4e;

    r2 = slot(4);
    r1 = slot(0x14);
    r3 = rd32(r2 + 0x20);
    r1 = r1 - r3;
    fpul = r1;
    t = ((s32)r1 >= 0);
    fr3 = (f32)(s32)fpul;
    if (t) goto L_8c065af8;

    r2 = 0x4f800000u;
    fpul = r2;
    fr2 = 4294967296.0f;
    fr3 = fr3 + fr2;

L_8c065af8:
    r3 = slot(0);
    r0 = 0xbcu;
    r2 = rd32(r3 + 0x1c);
    r13 = 0x8c0a89a0u;
    r1 = rd32(r2 + 0x10);
    r7 = 0x8cffde88u + 0x114u;
    fpul = r1;
    r6 = 0x8cffde88u + 0x120u;
    r5 = 0x8cffde88u + 0xbcu;
    fr2 = (f32)(s32)fpul;
    r4 = 0xd4u;
    fr3 = fr3 / fr2;
    wrf32(0x8cffde88u + 0xbcu, fr3);
    r0 = 0xb4u;
    wrf32(0x8cffde88u + 0xb4u, fr3);
    r0 = 0xb8u;
    fr3 = 0.0f;
    wrf32(0x8cffde88u + 0xb8u, fr3);
    r0 = 0xc0u;
    fr3 = 1.0f;
    wrf32(0x8cffde88u + 0xc0u, fr3);
    r0 = 0x10u;
    r3 = rd32(r13);
    fr4 = slotf(r0);
    r4 = 0x8cffde88u + 0xd4u;
    init_args(&a, r4, r5, r6, r7);
    a.fr[0] = fr4;
    r0 = tc_call(r3, &a);
    r7 = 0x8cffde88u + 0x114u;
    r0 = 0x10u;
    r6 = 0x8cffde88u + 0x120u;
    r5 = 0x8cffde88u + 0xb4u;
    r3 = rd32(r13);
    r4 = 0x8cffde88u + 0xc4u;
    fr4 = slotf(r0);
    init_args(&a, r4, r5, r6, r7);
    a.fr[0] = fr4;
    r0 = tc_call(r3, &a);
    goto L_8c065bdc;

L_8c065b4e:
    r13 = 0x8c0a899cu;
    r0 = 0x10u;
    r5 = 0x8cffde88u + 0x120u;
    r2 = rd32(r13);
    fr4 = slotf(r0);
    r4 = 0x8cffde88u + 0xd4u;
    init_args(&a, r4, r5, r6, r7);
    a.fr[0] = fr4;
    r0 = tc_call(r2, &a);
    r5 = 0x8cffde88u + 0x120u;
    r0 = 0x10u;
    r4 = 0x8cffde88u + 0xc4u;
    r3 = rd32(r13);
    fr4 = slotf(r0);
    init_args(&a, r4, r5, r6, r7);
    a.fr[0] = fr4;
    r0 = tc_call(r3, &a);
    goto L_8c065bdc;

L_8c065ba4:
    r2 = slot(4);
    r3 = 0u;
    wr32(r2, r3);
    r2 = slot(0);
    r3 = rd32(r2);
    t = (r3 == 0);
    if (t) goto L_8c065bd0;

    r3 = slot(0);
    r2 = slot(4);
    r1 = rd32(r3 + 4);
    t = (r1 == r2);
    if (t) goto L_8c065bc4;

    r3 = slot(4);
    r2 = rd32(r3 + 4);
    wr32(r13 + 4, r2);
    goto L_8c065bd0;

L_8c065bc4:
    r3 = slot(4);
    r1 = slot(0);
    r2 = rd32(r3 + 4);
    wr32(r1 + 4, r2);
    r13 = slot(0);
    r13 = rd32(r13 + 4);

L_8c065bd0:
    r3 = slot(0);
    r2 = rd32(r3);
    r2 = r2 - 1u;
    wr32(r3, r2);
    goto L_8c065bde;

L_8c065bdc:
    r13 = slot(4);

L_8c065bde:
    r3 = slot(4);
    r2 = rd32(r3 + 4);
    r3 = r2;
    t = (r3 == 0);
    set_slot(4, r2);
    if (t) goto L_8c065bee;
    goto L_8c0651a2;

L_8c065bee:
    r3 = slot(0x2c);
    t = (r3 == 0);
    if (t) goto L_8c065c10;

    r0 = slot(0x30);
    t = (r0 == 1u);
    if (!t) goto L_8c065c04;
    r13 = 0x8c070244u;
    /* r14 stays live in the harness (callees advance it): no set_r here */
    init_args(&a, r4, r5, r6, r7);
    r0 = tc_call(r13, &a);
    goto L_8c065c10;

L_8c065c04:
    r0 = slot(0x30);
    t = (r0 == 2u);
    if (!t) goto L_8c065c10;
    r13 = 0x8c07086cu;
    /* r14 stays live in the harness (callees advance it): no set_r here */
    init_args(&a, r4, r5, r6, r7);
    a.fr[0] = fr4;
    r0 = tc_call(r13, &a);

L_8c065c10:
    r0 = 0x60u;
    r2 = slot(r0);
    r0 = 0x60u;
    r2 = r2 - 1u;
    set_slot(r0, r2);
    r3 = slot(0);
    r3 = r3 + 0x60u;
    set_slot(0, r3);

L_8c065c20:
    r0 = 0x60u;
    r2 = slot(r0);
    t = ((s32)r2 > 0);
    if (!t) goto L_8c065c2c;
    goto L_8c064e6e;

L_8c065c2c:
    /* epilogue: add #0x15c,r15; pops of r8..r13 and PR (no guest writes) */
    return;
}
