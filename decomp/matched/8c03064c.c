#include "tc_rt.h"

/* Builds the argument registers of one call: r4..r7 and fr4..fr8 (fr9..fr11 are not used by any callee). */
static TcArgs make_args(u32 r4, u32 r5, u32 r6, u32 r7, f32 f4, f32 f5, f32 f6, f32 f7, f32 f8)
{
    TcArgs a;
    int i;

    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = f4;
    a.fr[1] = f5;
    a.fr[2] = f6;
    a.fr[3] = f7;
    a.fr[4] = f8;
    a.fr[5] = 0.0f;
    a.fr[6] = 0.0f;
    a.fr[7] = 0.0f;
    for (i = 0; i < 8; i++) {
        a.s[i] = 0u;
    }
    for (i = 0; i < 4; i++) {
        a.rlo[i] = 0u;
    }
    return a;
}

void fn_8c03064c(void)
{
    /* Float literal-pool values read with fmov.s from mova addresses. asm.txt does not annotate them.
       Placeholders until verified. */
    const f32 k1 = rdf32(0x8c030724u);   /* 0.001 */
    const f32 k2 = rdf32(0x8c030728u);   /* 255 */
    const f32 k3 = rdf32(0x8c03073cu);   /* 1e-5 */
    const f32 k4 = rdf32(0x8c030740u);   /* 150 */
    const f32 k5 = rdf32(0x8c030804u);   /* 150 */
    const f32 k6 = rdf32(0x8c03081cu);   /* 200 */
    const f32 k7 = rdf32(0x8c030820u);   /* 100 */
    const f32 k8 = rdf32(0x8c030824u);   /* 400 */
    const f32 k9 = rdf32(0x8c03084cu);   /* 300 */
    const f32 k10 = rdf32(0x8c030a40u);  /* 0.5 */
    const f32 k11 = rdf32(0x8c030a44u);  /* 0.001 */
    const f32 k12 = rdf32(0x8c030b58u);  /* 38 */
    const f32 k13 = rdf32(0x8c030c6cu);  /* -0.01 */

    u32 sp = 0x8cffe000u;
    u32 fp = 0u;
    u32 fpul = 0u;
    u32 r0 = 0u, r1 = 0u, r2 = 0u, r3 = 0u, r4 = 0u, r5 = 0u, r6 = 0u, r7 = 0u;
    u32 r8 = 0u, r9 = 0u, r10 = 0u, r11 = 0u, r12 = 0u, r13 = 0u;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f;
    f32 fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f;
    TcArgs a;

    /* 8c03064c..8c03065a: push r13..r8 and PR, then r15 -= 1060. The PR push is not modelled. */
    sp -= 4u;
    wr32(sp, sh4_r(13));
    sp -= 4u;
    wr32(sp, sh4_r(12));
    sp -= 4u;
    wr32(sp, sh4_r(11));
    sp -= 4u;
    wr32(sp, sh4_r(10));
    sp -= 4u;
    wr32(sp, sh4_r(9));
    sp -= 4u;
    wr32(sp, sh4_r(8));
    sp -= 4u;
    sp += 0xfffffbdcu;
    fp = sp;

    /* 8c03065e..8c030668 */
    r11 = 0x8c0a5a6cu;
    r3 = 0x10000000u;
    r2 = rd32(r11);
    r12 = 0u;
    if ((r2 & r3) == 0u) {
        goto L_756;
    }

    /* 8c03066a..8c030686 */
    r5 = 0x8c0a5b70u;
    r1 = rd32(r11);
    r2 = 0xefffffffu;
    r1 &= r2;
    wr32(r11, r1);
    r4 = rd32(r5);
    if (r4 == 0u) {
        goto L_748;
    }
    /* 8c03067a..8c030686 */
    r1 = rd32(0x8c0a76c4u);
    r1 = r1 - r4;
    fpul = r1;
    fr3 = (f32)(s32)fpul;      /* delay slot: float FPUL,fr3 */
    if ((s32)r1 >= 0) {
        goto L_690;
    }
    /* 8c030688 */
    r3 = 0x4f800000u;
    fpul = r3;
    fr2 = 4294967296.0f;       /* fsts FPUL,fr2: bits 0x4f800000 */
    fr3 = fr3 + fr2;

L_690:
    /* 8c030690..8c03069c */
    fr4 = fr3;
    fr2 = k1;
    fr5 = 1.0f;
    fr4 = fr4 * fr2;
    if (fr4 > fr5) {
        wr32(r5, r12);
        fr4 = fr5;
    }

    /* 8c0306a2..8c0306c2 */
    fr2 = fr4;
    fr3 = k2;
    fr2 = fr2 * fr3;
    r8 = 0x8c0fc430u;
    fr8 = k3;
    fr6 = rdf32(r8);
    r9 = 0x0004192eu;
    r10 = 0x00b9bcdcu;
    fpul = (u32)sh4_ftrc(fr2);
    fr2 = 1.0f;
    fr2 = -fr2;
    fr6 = fr6 + fr2;
    r13 = 0x001031c9u;
    fr7 = k4;

    /* 8c0306c4..8c0306e0: first call to 8c02993c */
    r5 = fpul;
    r3 = 0x8c02993cu;
    fr5 = 0.0f;
    r4 = r5 << 24;
    r13 |= r4;
    r9 |= r4;
    r7 = r13;
    r10 |= r4;
    r6 = r13;
    r5 = r10;
    r4 = r10;
    fr4 = 0.0f;
    a = make_args(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8);
    tc_call(r3, &a);

    /* 8c0306e2..8c030704: second call to 8c02993c */
    fr8 = k3;
    fr3 = 1.0f;
    fr6 = rdf32(r8);
    fr7 = rdf32(r8 + 4u);
    fr3 = -fr3;
    fr6 = fr6 + fr3;
    fr7 = fr7 + fr3;
    fr5 = k4;
    r4 = r13;
    r5 = r13;
    r6 = r9;
    r7 = r9;
    fr4 = 0.0f;
    a = make_args(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8);
    tc_call(0x8c02993cu, &a);
    goto L_756;

L_748:
    /* 8c030748..8c030754: call 8c028f9a */
    r4 = 0xffb9bcdcu;
    r5 = 0xff1031c9u;
    r6 = 0xff04192eu;
    fr4 = k5;
    a = make_args(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8);
    tc_call(0x8c028f9au, &a);

L_756:
    /* 8c030756..8c03075c */
    r4 = 0x8c0a60f8u;
    r3 = rd32(r4);
    if (r3 == 0u) {
        goto L_79e;
    }
    /* 8c03075e..8c030772 */
    r3 = 0x8c09fa5cu;
    r0 = rd32(r3 + 4u);
    r2 = fp + 0x41cu;
    r1 = rd32(r3);
    wr32(r2, r1);
    wr32(r2 + 4u, r0);
    r2 = 0x32u;
    r0 = 0x8c0a76c4u;
    wr32(r4, r12);
    /* 8c030774..8c03079a: call 8c0611c8 (returns fr0) */
    r4 = fp + 0x41cu;
    wr32(fp - 4u, r4);
    r1 = rd32(r0);
    r1 = r1 * r2;
    r4 = r1;                    /* sts MACL,r4 */
    a = make_args(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8);
    a.s[0] = fp + 0x41cu;
    fr0 = tc_callf(0x8c0611c8u, &a);
    fr3 = fr0;
    fr4 = k6;
    fr0 = k7;
    r7 = 0xff04192eu;
    r6 = 0xff1031c9u;
    fr5 = k8;
    r5 = 0xffb9bcdcu;
    fr4 = fr4 + fr0 * fr3;      /* fmac fr0,fr3,fr4 */
    r4 = fp + 0x41cu;           /* delay slot: mov.l @r15+,r4 */
    a = make_args(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8);
    tc_call(0x8c0292b0u, &a);

L_79e:
    /* 8c03079e..8c0307a4 */
    r13 = 0x8c0a60fcu;
    r2 = rd32(r13);
    if (r2 == 0u) {
        goto L_7de;
    }
    /* 8c0307a6..8c0307c4 */
    r3 = 0x8c09fa64u;
    r2 = fp + 0x41cu;
    r1 = rd32(r3);
    r0 = rd32(r3 + 4u);
    wr32(r2, r1);
    wr32(r2 + 4u, r0);
    r2 = 1u;
    r1 = rd32(r13);
    if ((s32)r1 > (s32)r2) {
        r5 = 0x00b41e00u;
        r6 = 0xdcb41e00u;
        r7 = 0xffb41e00u;
    } else {
        r5 = 0x0011429eu;
        r6 = 0xdc11429eu;
        r7 = 0xff11429eu;
    }
    /* 8c0307cc..8c0307dc: call 8c0292dc */
    fr5 = k8;
    r4 = fp + 0x41cu;
    r1 = 0x8c0292dcu;
    fr4 = k9;
    a = make_args(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8);
    tc_call(r1, &a);
    wr32(r13, r12);

L_7de:
    /* 8c0307de..8c0307e4 */
    r2 = rd32(r11);
    r3 = 0x0000c050u;
    if ((r2 & r3) == 0u) {
        /* 8c0307e6..8c0307e8: call 8c048658 */
        r2 = 0x8c048658u;
        a = make_args(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8);
        tc_call(r2, &a);
    }
    /* 8c0307ec..8c0307f4 */
    r3 = 0x8c0a5a8cu;
    r13 = 0x8c0c7fccu;
    wr32(fp + 0x10u, r12);
    r10 = rd32(r3);
    goto L_8e4;

L_864:
    /* 8c030864..8c0308ac: copy record fields to the frame, push args, call 8c0295f6 */
    wrf32(fp + 0u, rdf32(r13 + 0x14u));
    wrf32(fp + 4u, rdf32(r13 + 0x18u));
    wrf32(fp + 0x0cu, rdf32(r13 + 0x24u));
    wrf32(fp + 8u, rdf32(r13 + 0x28u));
    r3 = rd32(r13 + 0x30u);
    wr32(fp + 0x10u, r3);
    wr32(fp - 4u, fp + 0x14u);
    wr32(fp - 8u, fp + 0x10u);
    wr32(fp - 12u, fp + 8u);
    fr4 = rdf32(r13 + 0x1cu);
    r5 = fp;
    r6 = fp + 4u;
    r7 = fp + 0x0cu;
    r4 = rd32(r13 + 0x34u);
    a = make_args(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8);
    a.s[0] = fp + 8u;
    a.s[1] = fp + 0x10u;
    a.s[2] = fp + 0x14u;
    r0 = tc_call(0x8c0295f6u, &a);
    if (r0 == 0u) {
        goto L_8e0;
    }
    /* 8c0308b4..8c0308de: call 8c029308 */
    fr6 = rdf32(fp);
    fr0 = rdf32(fp + 8u);
    fr3 = rdf32(r13 + 0x1cu);
    fr7 = rdf32(fp + 4u);
    fr6 = fr6 + fr0 * fr3;      /* fmac fr0,fr3,fr6 */
    fr3 = rdf32(r13 + 0x20u);
    fr4 = rdf32(fp);
    fr8 = rdf32(fp + 0x0cu);
    fr7 = fr7 + fr0 * fr3;      /* fmac fr0,fr3,fr7 */
    r5 = rd32(r13 + 0x10u);
    r7 = rd32(fp + 0x10u);
    r6 = rd32(r13 + 0x2cu);
    fr5 = rdf32(fp + 4u);
    r4 = r13;
    a = make_args(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8);
    tc_call(0x8c029308u, &a);

L_8e0:
    /* 8c0308e0..8c0308e2 */
    r10 = r10 - 1u;
    r13 = r13 + 0x3cu;

L_8e4:
    if ((s32)r10 > 0) {
        goto L_864;
    }

    /* 8c0308e8..8c0308f4 */
    r2 = rd32(r11);
    r3 = 0xc010c050u;
    if ((r2 & r3) != 0u) {
        goto L_a18;
    }
    r2 = 0x8c0a5a90u;
    r10 = r12;
    r9 = 0x8c0a5a78u;
    r13 = 0x8c0c838cu;
    r11 = rd32(r2);
    goto L_a10;

L_900:
    /* 8c030900..8c030952: copy record fields, push args, call 8c0295f6 */
    wrf32(fp + 0u, rdf32(r13 + 0x28u));
    wrf32(fp + 4u, rdf32(r13 + 0x2cu));
    wrf32(fp + 0x0cu, rdf32(r13 + 0x38u));
    wrf32(fp + 8u, rdf32(r13 + 0x3cu));
    r3 = rd32(r13 + 0x44u);
    wr32(fp + 0x10u, r3);
    wr32(fp - 4u, fp + 0x14u);
    wr32(fp - 8u, fp + 0x10u);
    wr32(fp - 12u, fp + 8u);
    fr4 = rdf32(r13 + 0x30u);
    r5 = fp;
    r6 = fp + 4u;
    r7 = fp + 0x0cu;
    r4 = rd32(r13 + 0x48u);
    a = make_args(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8);
    a.s[0] = fp + 8u;
    a.s[1] = fp + 0x10u;
    a.s[2] = fp + 0x14u;
    r0 = tc_call(0x8c0295f6u, &a);
    if (r0 != 0u) {
        goto L_958;
    }
    r13 = r13 + 0x58u;
    goto L_a0e;

L_958:
    /* 8c030958..8c03096c */
    fr6 = rdf32(fp);
    fr0 = rdf32(fp + 8u);
    fr3 = rdf32(r13 + 0x30u);
    fr7 = rdf32(fp + 4u);
    fr6 = fr6 + fr0 * fr3;      /* fmac fr0,fr3,fr6 */
    r3 = rd32(r9);
    fr3 = rdf32(r13 + 0x34u);
    fr7 = fr7 + fr0 * fr3;      /* fmac fr0,fr3,fr7 (delay slot of bf/s, runs on both paths) */
    if (r3 != r10) {
        goto L_9f4;
    }
    /* 8c030974..8c03097e */
    r1 = rd32(r13 + 0x24u);
    if (r1 == 0u) {
        goto L_990;
    }
    fr4 = rdf32(fp);
    fr8 = rdf32(fp + 0x0cu);
    r5 = rd32(r13 + 0x24u);
    fr5 = rdf32(fp + 4u);
    r6 = 0xffffffffu;
    r7 = rd32(fp + 0x10u);
    r4 = r13 + 0x14u;
    goto L_9ea;

L_9f4:
    /* 8c0309f4..8c030a08: call 8c029308 */
    fr4 = rdf32(fp);
    fr8 = rdf32(fp + 0x0cu);
    r5 = rd32(r13 + 0x10u);
    r6 = 0xffffffffu;
    r7 = rd32(fp + 0x10u);
    fr5 = rdf32(fp + 4u);
    r4 = r13;
    a = make_args(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8);
    tc_call(0x8c029308u, &a);
    goto L_a0a;

L_990:
    /* 8c030990..8c0309e8: compute fr1..fr8 for the call below */
    fr4 = rdf32(r13 + 0x30u);
    fr3 = rdf32(r13 + 0x40u);
    fr2 = fr4;
    fr2 = fr2 * fr3;
    fr3 = rdf32(r13 + 0x3cu);
    fr1 = fr4;
    fr1 = fr1 * fr3;
    fr3 = k10;
    fr2 = fr2 - fr1;
    fr4 = fr2;
    fr4 = fr4 * fr3;
    fr2 = rdf32(fp);
    fr2 = fr2 - fr4;
    wrf32(fp, fr2);
    fr1 = rdf32(fp + 4u);
    fr1 = fr1 - fr4;
    wrf32(fp + 4u, fr1);
    fr4 = rdf32(r13 + 0x40u);
    fr3 = rdf32(r13 + 0x30u);
    fr0 = fr4;
    fr2 = fr2 + fr0 * fr3;      /* fmac fr0,fr3,fr2 */
    fr7 = fr1;
    fr6 = fr2;
    fr3 = rdf32(r13 + 0x34u);
    fr4 = rdf32(fp);
    r4 = r13;
    fr7 = fr7 + fr0 * fr3;      /* fmac fr0,fr3,fr7 */
    fr3 = k11;
    r5 = rd32(r13 + 0x10u);
    fr8 = rdf32(fp + 0x0cu);
    r7 = 0u;
    r6 = 0xffffffffu;
    fr5 = fr1;
    fr8 = fr8 + fr3;

L_9ea:
    /* 8c0309ea..8c0309f2: call 8c029308 */
    a = make_args(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8);
    tc_call(0x8c029308u, &a);
    goto L_a0a;

L_a0a:
    /* 8c030a0a..8c030a0c */
    r10 = r10 + 1u;
    r13 = r13 + 0x58u;

L_a0e:
    /* 8c030a0e */
    r11 = r11 - 1u;

L_a10:
    /* 8c030a10..8c030a14 */
    if ((s32)r11 > 0) {
        goto L_900;
    }

L_a18:
    /* 8c030a18..8c030a24 */
    r2 = 0x8c0a5a98u;
    r8 = 0x8c0a5a64u;
    r3 = rd32(r2);
    r9 = 0x8c0c890cu;
    r13 = 0x8c0c864cu;
    wr32(fp + 0x1cu, r3);
    goto L_bf8;

L_a58:
    /* 8c030a58..8c030a7e: copy record fields, test type */
    wrf32(fp + 0u, rdf32(r13 + 0x0cu));
    wrf32(fp + 4u, rdf32(r13 + 0x10u));
    wrf32(fp + 0x0cu, rdf32(r13 + 0x14u));
    r3 = rd32(r13 + 0x20u);
    wr32(fp + 0x10u, r3);
    wrf32(fp + 8u, rdf32(r13 + 0x18u));
    r3 = rd32(r13);
    if ((s32)r3 < 0) {
        goto L_b5c;
    }

    /* 8c030a80..8c030a94: call 8c068320 with the table entry */
    fr3 = rdf32(fp + 4u);
    wrf32(fp + 0x18u, fr3);
    r11 = rd32(r13);
    r11 = rd32(0x8c0d35dcu + (r11 << 2));
    a = make_args(r11, r5, r6, r7, fr4, fr5, fr6, fr7, fr8);
    r0 = tc_call(0x8c068320u, &a);
    r2 = 0x3ffu;
    if (r0 > r2) {
        wr8(r11 + 0x3ffu, (u8)r12);
    }

    /* 8c030aa0..8c030ab6: push args, call 8c052e5a (returns fr0) */
    wr32(fp - 4u, fp + 0x14u);
    wr32(fp - 8u, fp + 0x10u);
    wr32(fp - 12u, fp + 8u);
    r4 = r11;
    a = make_args(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8);
    fr0 = tc_callf(0x8c052e5au, &a);

    /* 8c030ac2..8c030acc: call 8c0295f6 */
    fr4 = fr0;
    r5 = fp;
    r6 = fp + 4u;
    r7 = fp + 0x0cu;
    r4 = rd32(r13 + 0x24u);
    a = make_args(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8);
    a.s[0] = fp + 8u;
    a.s[1] = fp + 0x10u;
    a.s[2] = fp + 0x14u;
    r0 = tc_call(0x8c0295f6u, &a);
    if (r0 == 0u) {
        goto L_bf0;
    }

    /* 8c030ad6..8c030ae2: call 8c067e88 with r0 = fp+0x24, r1 = r11 */
    r1 = r11;
    r0 = fp + 0x24u;
    a = make_args(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8);
    a.rlo[0] = r0;
    a.rlo[1] = r1;
    tc_call(0x8c067e88u, &a);
    r10 = fp + 0x24u;

L_ae4:
    /* 8c030ae4..8c030aea: call 8c068304 (r4 = r10, r5 = 13) */
    r5 = 0x0du;
    r4 = r10;
    a = make_args(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8);
    r11 = tc_call(0x8c068304u, &a);
    if (r11 == 0u) {
        goto L_af4;
    }
    wr8(r11, (u8)r12);

L_af4:
    /* 8c030af4..8c030b16: push args, call 8c02872c */
    r2 = rd32(fp + 0x14u);
    r4 = r10;
    wr32(fp - 4u, r2);
    r3 = rd32(r13 + 8u);
    wr32(fp - 8u, r3);
    fr7 = rdf32(fp + 0x0cu);
    fr6 = rdf32(fp + 0x18u);
    fr5 = rdf32(fp);
    fr4 = rdf32(fp + 8u);
    r5 = rd32(fp + 0x10u);
    r7 = rd32(r13 + 4u);
    r6 = rd32(r13 + 0x1cu);
    a = make_args(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8);
    a.s[0] = r3;
    a.s[1] = r2;
    tc_call(0x8c02872cu, &a);

    /* 8c030b1a..8c030b32: fr0 = K12, store fr2 back to the frame */
    fr0 = k12;
    r10 = r11;
    fr3 = rdf32(fp + 8u);
    fr2 = rdf32(fp + 0x18u);
    fr2 = fr2 + fr0 * fr3;      /* fmac fr0,fr3,fr2 */
    r10 = r10 + 1u;
    wrf32(fp + 0x18u, fr2);
    if (r11 != 0u) {
        goto L_ae4;
    }
    goto L_bf0;

L_b5c:
    /* 8c030b5c..8c030b84: push args, call 8c052e5a with r4 = r9, then 8c0295f6 */
    wr32(fp - 4u, fp + 0x14u);
    wr32(fp - 8u, fp + 0x10u);
    wr32(fp - 12u, fp + 8u);
    r4 = r9;
    a = make_args(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8);
    fr0 = tc_callf(0x8c052e5au, &a);
    fr4 = fr0;
    r5 = fp;
    r6 = fp + 4u;
    r7 = fp + 0x0cu;
    r4 = rd32(r13 + 0x24u);
    a = make_args(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8);
    a.s[0] = fp + 8u;
    a.s[1] = fp + 0x10u;
    a.s[2] = fp + 0x14u;
    r0 = tc_call(0x8c0295f6u, &a);
    if (r0 == 0u) {
        goto L_bf0;
    }

    /* 8c030b8e..8c030bae: call 8c052568, then 8c0286ee */
    fr4 = rdf32(fp + 8u);
    fr5 = 0.0f;
    fr6 = 0.0f;
    r4 = rd32(r8);
    a = make_args(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8);
    tc_call(0x8c052568u, &a);
    fr3 = 1.0f;
    fr3 = fr3 + fr3;
    fr2 = rdf32(fp + 8u);
    fr2 = fr2 * fr3;
    wrf32(fp + 0x20u, fr2);
    r5 = rd32(r13 + 8u);
    r4 = rd32(r8);
    a = make_args(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8);
    tc_call(0x8c0286eeu, &a);

    /* 8c030bb2..8c030bd2: call 8c052c78 */
    fr4 = rdf32(fp);
    fr3 = k13;
    fr6 = rdf32(fp + 0x0cu);
    fr2 = rdf32(fp + 0x20u);
    fr5 = rdf32(fp + 4u);
    fr6 = fr6 + fr3;
    fr5 = fr5 + fr2;
    r6 = r9;
    r4 = rd32(fp + 0x10u);
    r5 = rd32(r13 + 0x1cu);
    fr4 = fr4 - fr2;
    a = make_args(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8);
    tc_call(0x8c052c78u, &a);

    /* 8c030bd4..8c030bee: call 8c0286ee, then 8c052c78 */
    r4 = rd32(r8);
    r5 = rd32(r13 + 4u);
    a = make_args(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8);
    tc_call(0x8c0286eeu, &a);
    fr6 = rdf32(fp + 0x0cu);
    fr5 = rdf32(fp + 4u);
    r6 = r9;
    r4 = rd32(fp + 0x10u);
    r5 = rd32(r13 + 0x1cu);
    fr4 = rdf32(fp);
    a = make_args(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8);
    tc_call(0x8c052c78u, &a);

L_bf0:
    /* 8c030bf0..8c030bf6 */
    r13 = r13 + 0x2cu;
    r2 = rd32(fp + 0x1cu) - 1u;
    wr32(fp + 0x1cu, r2);

L_bf8:
    /* 8c030bf8..8c030bfc */
    if ((s32)rd32(fp + 0x1cu) > 0) {
        goto L_a58;
    }

    /* 8c030c02..8c030c0e */
    r3 = 0x8c0a5a94u;
    wr32(fp + 0x10u, r12);
    r12 = rd32(r3);
    r11 = 0x8c0511a2u;
    r13 = 0x8c0c7e0cu;
    if ((s32)r12 <= 0) {
        goto L_c44;
    }

L_c10:
    /* 8c030c10..8c030c1e */
    r3 = rd32(r13 + 0x18u);
    if (r3 == 0u) {
        goto L_c20;
    }
    a = make_args(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8);
    tc_call(0x8c02855eu, &a);
    goto L_c26;

L_c20:
    /* 8c030c20..8c030c24 */
    a = make_args(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8);
    tc_call(0x8c028556u, &a);

L_c26:
    /* 8c030c26..8c030c3a: call 8c0511a2 */
    fr8 = rdf32(r13 + 0x10u);
    fr7 = rdf32(r13 + 0x0cu);
    fr6 = rdf32(r13 + 0x08u);
    fr5 = rdf32(r13 + 0x04u);
    r4 = rd32(r13 + 0x14u);
    fr4 = rdf32(r13);
    a = make_args(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8);
    tc_call(r11, &a);
    /* 8c030c3c..8c030c42 */
    r12 = r12 - 1u;
    r13 = r13 + 0x1cu;
    if ((s32)r12 > 0) {
        goto L_c10;
    }

L_c44:
    /* 8c030c44..8c030c56: epilogue (restores r8..r13 and PR; not modelled) */
    return;
}
