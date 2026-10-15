#include "tc_rt.h"

/* Fills a call's argument block: r4..r7, fr4..fr11 from the current register
 * values, and the stack words s[0..7] = @(0,r15)..@(28,r15) at the call. */
static void load_args(TcArgs *a, u32 sp, const f32 *fr, u32 r4, u32 r5, u32 r6, u32 r7)
{
    u32 i;

    a->r[0] = r4;
    a->r[1] = r5;
    a->r[2] = r6;
    a->r[3] = r7;
    for (i = 0; i < 8; i++) {
        a->fr[i] = fr[4 + i];
        a->s[i] = rd32(sp + 4 * i);
    }
}

void fn_8c02b238(void)
{
    TcArgs a;
    f32 fr[16];
    u32 i;
    u32 r0 = 0;
    u32 r1 = 0;
    u32 r2 = 0;
    u32 r3 = 0;
    u32 r4 = 0;
    u32 r5 = 0;
    u32 r6 = 0;
    u32 r7 = 0;
    u32 r8 = 0;
    u32 r9 = 0;
    u32 r10 = 0;
    u32 r11 = 0;
    u32 r12 = 0;
    u32 r13 = 0;
    u32 sp = 0x8cffe000u;
    u32 fpul = 0;
    u32 t = 0;

    for (i = 0; i < 16; i++) {
        fr[i] = 0.0f;
    }

    /* 0x8c02b238: mov.l r13..r8,@-r15; sts.l PR,@-r15; add #-0x4c,r15 */
    sp -= 4;
    wr32(sp, r13);
    sp -= 4;
    wr32(sp, r12);
    sp -= 4;
    wr32(sp, r11);
    sp -= 4;
    wr32(sp, r10);
    sp -= 4;
    wr32(sp, r9);
    sp -= 4;
    wr32(sp, r8);
    sp -= 4;
    wr32(sp, 0u);
    sp -= 0x4c;

    /* 0x8c02b248: copy global 8c09f998 (two words) to the frame at +0x24 */
    r0 = sp + 0x24;
    r4 = sp + 0x24;
    r1 = 0x8c09f998u;
    r3 = rd32(r1);
    r2 = rd32(r1 + 4);
    wr32(r0, r3);
    wr32(r0 + 4, r2);
    fr[5] = rdf32(0x8c02b33cu);
    r0 = 0x8c02b340u;
    fr[4] = rdf32(r0);
    r6 = 0xff1031c9u;
    r7 = 0xff04192eu;
    r5 = 0xffb9bcdcu;
    load_args(&a, sp, fr, r4, r5, r6, r7);
    tc_call(0x8c0292b0u, &a);

    /* 0x8c02b26c */
    r3 = 0x8c0a5ff8u;
    r1 = 0u;
    r2 = rd32(r3);
    wr32(sp + 0x1c, r2);
    r2 = r3;
    wr32(r2, r1);
    load_args(&a, sp, fr, r4, r5, r6, r7);
    tc_call(0x8c018f42u, &a);

    /* 0x8c02b27e */
    r4 = 0x2aaau;
    load_args(&a, sp, fr, r4, r5, r6, r7);
    tc_call(0x8c028e94u, &a);

    /* 0x8c02b286: push 4000 as the stack argument of 0x8c0299a4 */
    r2 = 0xfa0u;
    r5 = 0x3cu;
    r6 = 0x230u;
    r7 = 0x190u;
    sp -= 4;
    wr32(sp, r2);
    r4 = 0x14u;
    load_args(&a, sp, fr, r4, r5, r6, r7);
    tc_call(0x8c0299a4u, &a);
    sp += 4;

    /* 0x8c02b298 */
    r0 = 0x8c02b358u;
    r4 = 0x8c0cc8d4u;
    r5 = 0x2c77u;
    r6 = 0x3fffu;
    r7 = 0u;
    fr[4] = rdf32(r0);
    load_args(&a, sp, fr, r4, r5, r6, r7);
    tc_call(0x8c061180u, &a);

    /* 0x8c02b2a8: compare the two counters */
    r8 = 0x8c0a6014u;
    r12 = 0x8c0a6110u;
    r2 = rd32(r8);
    r3 = rd32(r12);
    r13 = 0x8c0a76c4u;
    r5 = 0x8c0d35d4u;
    t = (r2 == r3);
    r11 = 0x12cu;
    r7 = 0x5dcu;
    r6 = 0x8c0d35d0u;
    r4 = rd32(r13);
    if (t) {
        goto L390;
    }

    /* LAB_8c02b2c0 */
    fr[3] = 1.0f;
    r4 = r4 + r11;
    wr32(r6, r4);
    r3 = rd32(r13);
    r7 = r7 + r3;
    r3 = 0x8c0a610cu;
    wr32(r5, r7);
    wrf32(sp, fr[3]);
    wrf32(sp + 0x20, fr[3]);
    r0 = rd32(r3);
    t = ((r0 & 3) == 0);
    r4 = rd32(r8);
    if (t) {
        goto L314;
    }

    /* LAB_8c02b2dc */
    r5 = rd32(r12);
    r0 = r4 - r5;
    t = (r0 == 1);
    if (t) {
        goto L2f4;
    }
    t = (r4 == 0);
    if (!t) {
        goto L306;
    }
    r0 = r5;
    t = (r0 == 0xfu);
    if (!t) {
        goto L306;
    }

L2f4:
    r4 = 0x8c0cc8b0u;
    r5 = 0x8c0cc904u;
    r7 = rd32(r13);
    r3 = 0x8c0cc8fcu;
    r6 = rd32(r3);
    load_args(&a, sp, fr, r4, r5, r6, r7);
    tc_call(0x8c0286f8u, &a);
    goto L314;

L306:
    r4 = 0x8c0cc8b0u;
    r5 = 0x8c0cc904u;
    r7 = rd32(r13);
    r2 = 0x8c0cc900u;
    r6 = rd32(r2);
    load_args(&a, sp, fr, r4, r5, r6, r7);
    tc_call(0x8c0286f8u, &a);

L314:
    r2 = rd32(r8);
    wr32(r12, r2);
    goto L40c;

L390:
    r12 = rd32(r6);
    t = (r12 > r4);
    fr[4] = 0.0f;
    if (!t) {
        goto L3c2;
    }
    r12 = r12 - r4;
    t = (r12 > r11);
    if (!t) {
        goto L3a2;
    }
    r4 = r4 + r11;
    wr32(r6, r4);

L3a2:
    r2 = rd32(r6);
    r3 = rd32(r13);
    r2 = r2 - r3;
    fpul = r2;
    t = ((s32)r2 >= 0);
    fr[3] = (f32)(s32)fpul;
    if (t) {
        goto L3b8;
    }
    fpul = 0x4f800000u;
    fr[2] = rdf32(0x8c02b3fcu);
    fr[3] = fr[3] + fr[2];

L3b8:
    fr[2] = rdf32(0x8c02b400u);
    fr[3] = fr[3] * fr[2];
    wrf32(sp, fr[3]);
    goto L3c4;

L3c2:
    wrf32(sp, fr[4]);

L3c4:
    r3 = rd32(r13);
    r4 = rd32(r5);
    t = (r4 > r3);
    if (!t) {
        goto L408;
    }
    r1 = rd32(r13);
    r4 = r4 - r1;
    t = (r4 > r7);
    if (!t) {
        goto L3da;
    }
    r2 = rd32(r13);
    r7 = r7 + r2;
    wr32(r5, r7);

L3da:
    r2 = rd32(r5);
    r3 = rd32(r13);
    r2 = r2 - r3;
    fpul = r2;
    t = ((s32)r2 >= 0);
    fr[3] = (f32)(s32)fpul;
    if (t) {
        goto L3f0;
    }
    fpul = 0x4f800000u;
    fr[2] = rdf32(0x8c02b3fcu);
    fr[3] = fr[3] + fr[2];

L3f0:
    fr[2] = rdf32(0x8c02b404u);
    fr[3] = fr[3] * fr[2];
    wrf32(sp + 0x20, fr[3]);
    goto L40c;

L408:
    wrf32(sp + 0x20, fr[4]);

L40c:
    /* 0x8c02b40c: r0 = 0x8c05078c(G_8c0cc8b0, rd32(r13)); *0x8c0a610c = r0 */
    r4 = 0x8c0cc8b0u;
    r5 = rd32(r13);
    load_args(&a, sp, fr, r4, r5, r6, r7);
    r0 = tc_call(0x8c05078cu, &a);
    r2 = 0x8c0a610cu;
    r3 = 0x8c0cc948u;
    wr32(r2, r0);

    /* 0x8c02b41e: 0x8c028f6a(G_8c0cc8b0, *0x8c0cc948 + 8) */
    r4 = 0x8c0cc8b0u;
    r5 = rd32(r3) + 8u;
    load_args(&a, sp, fr, r4, r5, r6, r7);
    tc_call(0x8c028f6au, &a);

    /* 0x8c02b424: fr4 = pool, fr3 = frame[+0x20] */
    fr[4] = rdf32(0x8c02b5a4u);
    fr[3] = rdf32(sp + 0x20);
    r13 = 0u;
    fr[3] = fr[3] * fr[4];
    fr[4] = fr[4] - fr[3];
    fpul = (u32)sh4_ftrc(fr[4]);
    r0 = fpul << 24;
    r13 = r13 | r0;
    load_args(&a, sp, fr, r4, r5, r6, r7);
    tc_call(0x8c02855eu, &a);

    /* 0x8c02b440: first 0x8c0511a2 call */
    fr[2] = rdf32(sp);
    fr[8] = rdf32(0x8c02b5b0u);
    fr[7] = rdf32(0x8c02b5b4u);
    fr[6] = rdf32(0x8c02b5b8u);
    fr[5] = rdf32(0x8c02b5bcu);
    fr[3] = rdf32(0x8c02b5c0u);
    r4 = r13;
    fr[2] = fr[2] * fr[3];
    fr[1] = fr[2];
    fr[1] = -fr[1];
    fr[1] = fr[1] + fr[3];
    wrf32(sp + 0xc, fr[2]);
    wrf32(sp + 0x18, fr[1]);
    fr[4] = fr[1];
    load_args(&a, sp, fr, r4, r5, r6, r7);
    tc_call(0x8c0511a2u, &a);

    /* 0x8c02b46e: second 0x8c0511a2 call */
    fr[8] = rdf32(0x8c02b5b0u);
    fr[7] = rdf32(0x8c02b5c4u);
    fr[6] = rdf32(0x8c02b5c8u);
    fr[5] = rdf32(0x8c02b5ccu);
    r4 = r13;
    fr[4] = rdf32(sp + 0x18);
    load_args(&a, sp, fr, r4, r5, r6, r7);
    tc_call(0x8c0511a2u, &a);

    /* 0x8c02b486: third 0x8c0511a2 call */
    fr[2] = rdf32(sp);
    fr[8] = rdf32(0x8c02b5b0u);
    fr[7] = rdf32(0x8c02b5d0u);
    fr[6] = rdf32(0x8c02b5d4u);
    fr[3] = rdf32(0x8c02b5d8u);
    r4 = r13;
    fr[2] = fr[2] * fr[3];
    fr[5] = fr[3];
    fr[5] = fr[5] - fr[2];
    fr[4] = rdf32(0x8c02b5c8u);
    load_args(&a, sp, fr, r4, r5, r6, r7);
    tc_call(0x8c0511a2u, &a);

    /* 0x8c02b4a6: fourth 0x8c0511a2 call */
    fr[2] = rdf32(sp);
    fr[8] = rdf32(0x8c02b5b0u);
    fr[7] = rdf32(0x8c02b5d0u);
    fr[6] = rdf32(0x8c02b5dcu);
    fr[3] = rdf32(0x8c02b5e0u);
    r4 = r13;
    fr[2] = fr[2] * fr[3];
    fr[5] = fr[3];
    fr[5] = fr[5] - fr[2];
    fr[4] = rdf32(0x8c02b5e4u);
    load_args(&a, sp, fr, r4, r5, r6, r7);
    tc_call(0x8c0511a2u, &a);

    /* 0x8c02b4c6: fifth 0x8c0511a2 call, stores fr2 to frame +0x10 and fr0 to +8 */
    fr[2] = rdf32(sp);
    fr[8] = rdf32(0x8c02b5b0u);
    fr[7] = rdf32(0x8c02b5e8u);
    fr[3] = rdf32(0x8c02b5b8u);
    r4 = r13;
    fr[2] = fr[2] * fr[3];
    wrf32(sp + 0x10, fr[2]);
    fr[1] = rdf32(0x8c02b5ecu);
    fr[0] = fr[2];
    fr[0] = fr[0] + fr[1];
    wrf32(sp + 8, fr[0]);
    fr[5] = rdf32(0x8c02b5b4u);
    fr[6] = fr[0];
    fr[4] = rdf32(0x8c02b5f0u);
    load_args(&a, sp, fr, r4, r5, r6, r7);
    tc_call(0x8c0511a2u, &a);

    /* 0x8c02b4f4: sixth call */
    fr[8] = rdf32(0x8c02b5b0u);
    fr[7] = rdf32(0x8c02b5b8u);
    fr[6] = rdf32(sp + 8);
    fr[5] = rdf32(0x8c02b5f4u);
    r4 = r13;
    fr[4] = rdf32(0x8c02b5f8u);
    load_args(&a, sp, fr, r4, r5, r6, r7);
    tc_call(0x8c0511a2u, &a);

    /* 0x8c02b50c: seventh call */
    r4 = r13;
    fr[8] = rdf32(0x8c02b5b0u);
    fr[7] = rdf32(0x8c02b5fcu);
    fr[6] = rdf32(0x8c02b600u);
    fr[5] = rdf32(0x8c02b604u);
    fr[4] = rdf32(0x8c02b5dcu);
    load_args(&a, sp, fr, r4, r5, r6, r7);
    tc_call(0x8c0511a2u, &a);

    /* 0x8c02b524: eighth call */
    r4 = r13;
    fr[8] = rdf32(0x8c02b5b0u);
    fr[7] = rdf32(0x8c02b5fcu);
    fr[6] = rdf32(sp + 8);
    fr[5] = rdf32(0x8c02b608u);
    fr[4] = rdf32(0x8c02b600u);
    load_args(&a, sp, fr, r4, r5, r6, r7);
    tc_call(0x8c0511a2u, &a);

    /* 0x8c02b53c: ninth call */
    r4 = r13;
    fr[8] = rdf32(0x8c02b5b0u);
    fr[7] = rdf32(0x8c02b60cu);
    fr[6] = rdf32(0x8c02b610u);
    fr[5] = rdf32(0x8c02b614u);
    fr[4] = rdf32(0x8c02b618u);
    load_args(&a, sp, fr, r4, r5, r6, r7);
    tc_call(0x8c0511a2u, &a);

    /* 0x8c02b554: tenth call */
    r4 = r13;
    fr[8] = rdf32(0x8c02b5b0u);
    fr[7] = rdf32(0x8c02b60cu);
    fr[6] = rdf32(sp + 8);
    fr[5] = rdf32(0x8c02b61cu);
    fr[4] = rdf32(0x8c02b610u);
    load_args(&a, sp, fr, r4, r5, r6, r7);
    tc_call(0x8c0511a2u, &a);

    /* 0x8c02b56c: eleventh call */
    r4 = r13;
    fr[8] = rdf32(0x8c02b5b0u);
    fr[3] = rdf32(0x8c02b620u);
    fr[7] = rdf32(sp + 0xc);
    fr[6] = rdf32(0x8c02b624u);
    fr[7] = fr[7] + fr[3];
    fr[5] = rdf32(0x8c02b628u);
    fr[4] = rdf32(0x8c02b62cu);
    load_args(&a, sp, fr, r4, r5, r6, r7);
    tc_call(0x8c0511a2u, &a);

    /* 0x8c02b58a */
    r11 = 0xff11429eu;
    goto L634;

L634:
    /* 0x8c02b634: r9 = &G_8c0a5e78[24 * rd32(G_8c0a6014)]; r12 = (fr2 == 0) */
    fr[2] = rdf32(sp);
    fr[3] = 0.0f;
    r5 = 0u;
    r9 = rd32(r8);
    r6 = 4u;
    r2 = 0x8c0a5e78u;
    r3 = r9;
    r9 = r9 << 1;
    r9 = r9 + r3;
    r9 = r9 << 2;
    r9 = r9 << 1;
    r10 = 0xffffe700u;
    r13 = 0x8c0d35dcu;
    t = (fr[2] == fr[3]);
    r9 = r9 + r2;
    r7 = r10;
    r12 = t ? 1u : 0u;

    /* 0x8c02b658: push r12, r11; call 0x8c02872c(rd32(r13+672), 0, 4, r10) */
    sp -= 4;
    wr32(sp, r12);
    sp -= 4;
    wr32(sp, r11);
    fr[7] = rdf32(0x8c02b7c0u);
    fr[6] = rdf32(0x8c02b7c4u);
    fr[1] = fr[6];
    fr[2] = fr[2] * fr[1];
    fr[1] = rdf32(0x8c02b7c8u);
    fr[1] = fr[1] - fr[2];
    wrf32(sp + 0x1c, fr[1]);
    fr[5] = fr[1];
    r4 = rd32(r13 + 672u);
    r5 = 0u;
    r6 = 4u;
    fr[4] = rdf32(0x8c02b7ccu);
    load_args(&a, sp, fr, r4, r5, r6, r7);
    tc_call(0x8c02872cu, &a);

    /* 0x8c02b680: push r12, r11; call 0x8c02872c(rd32(r13+676), 0, 4, r10) */
    sp -= 4;
    wr32(sp, r12);
    sp -= 4;
    wr32(sp, r11);
    r7 = r10;
    fr[7] = rdf32(0x8c02b7c0u);
    fr[6] = rdf32(0x8c02b7d4u);
    fr[5] = rdf32(sp + 0x24);
    r5 = 0u;
    r6 = 4u;
    r4 = rd32(r13 + 676u);
    fr[4] = rdf32(0x8c02b7ccu);
    load_args(&a, sp, fr, r4, r5, r6, r7);
    tc_call(0x8c02872cu, &a);

    /* 0x8c02b6a2: push r12, r11; call 0x8c02872c(rd32(r13+696), 0, 1, r10) */
    sp -= 4;
    wr32(sp, r12);
    sp -= 4;
    wr32(sp, r11);
    r5 = 0u;
    fr[7] = rdf32(0x8c02b7c0u);
    fr[3] = rdf32(0x8c02b7d8u);
    fr[6] = rdf32(sp + 0x24);
    fr[5] = rdf32(0x8c02b7dcu);
    r7 = r10;
    fr[6] = fr[6] + fr[3];
    r6 = 1u;
    r4 = rd32(r13 + 696u);
    fr[4] = rdf32(0x8c02b7ccu);
    load_args(&a, sp, fr, r4, r5, r6, r7);
    tc_call(0x8c02872cu, &a);

    /* 0x8c02b6c8: push r12, r11; call 0x8c02872c(rd32(r13+4*rd32(r9)), 0, 1, r10) */
    sp -= 4;
    wr32(sp, r12);
    sp -= 4;
    wr32(sp, r11);
    r6 = 1u;
    fr[7] = rdf32(0x8c02b7c0u);
    fr[3] = rdf32(0x8c02b7e0u);
    fr[2] = rdf32(sp + 0x20);
    fr[6] = rdf32(0x8c02b7e4u);
    fr[2] = fr[2] * fr[3];
    fr[5] = rdf32(0x8c02b7e8u);
    r0 = rd32(r9);
    r5 = 0u;
    r7 = r10;
    r0 = r0 << 2;
    fr[6] = fr[6] - fr[2];
    r4 = rd32(r13 + r0);
    fr[4] = rdf32(0x8c02b7ccu);
    load_args(&a, sp, fr, r4, r5, r6, r7);
    tc_call(0x8c02872cu, &a);
    /* 0x8c02b6f8: push r12, r11; call 0x8c02872c(rd32(r13+4*rd32(r9+4)), 0, 1, r10) */
    sp -= 4;
    wr32(sp, r12);
    sp -= 4;
    wr32(sp, r11);
    r6 = 1u;
    fr[7] = rdf32(0x8c02b7c0u);
    fr[3] = rdf32(0x8c02b7ecu);
    fr[2] = rdf32(sp + 0x28);
    fr[6] = rdf32(0x8c02b7f0u);
    fr[2] = fr[2] * fr[3];
    fr[5] = rdf32(0x8c02b7f4u);
    r0 = rd32(r9 + 4);
    r5 = 0u;
    r7 = r10;
    r0 = r0 << 2;
    fr[6] = fr[6] - fr[2];
    r4 = rd32(r13 + r0);
    fr[4] = rdf32(0x8c02b7ccu);
    load_args(&a, sp, fr, r4, r5, r6, r7);
    tc_call(0x8c02872cu, &a);

    /* 0x8c02b728: push r12, r11; wrf32(sp+0x34) = fr2; call 0x8c02872c(rd32(r13+4*rd32(r9+8)), 0, 0, r10) */
    sp -= 4;
    wr32(sp, r12);
    sp -= 4;
    wr32(sp, r11);
    r6 = 0u;
    fr[7] = rdf32(0x8c02b7c0u);
    fr[6] = rdf32(0x8c02b7f8u);
    fr[3] = rdf32(0x8c02b7fcu);
    fr[2] = rdf32(sp + 0x40);
    fr[2] = fr[2] + fr[3];
    wrf32(sp + 0x34, fr[2]);
    r7 = r10;
    r5 = r6;
    fr[5] = fr[2];
    r0 = rd32(r9 + 8);
    r0 = r0 << 2;
    r4 = rd32(r13 + r0);
    fr[4] = rdf32(0x8c02b7ccu);
    load_args(&a, sp, fr, r4, r5, r6, r7);
    tc_call(0x8c02872cu, &a);

    /* 0x8c02b758: push r12, r11; call 0x8c02872c(rd32(r13+4*rd32(r9+12)), 0, 0, r10) */
    sp -= 4;
    wr32(sp, r12);
    sp -= 4;
    wr32(sp, r11);
    r6 = 0u;
    fr[7] = rdf32(0x8c02b7c0u);
    fr[6] = rdf32(0x8c02b800u);
    fr[5] = rdf32(sp + 0x3c);
    r5 = r6;
    r0 = rd32(r9 + 0xc);
    r7 = r10;
    r0 = r0 << 2;
    r4 = rd32(r13 + r0);
    fr[4] = rdf32(0x8c02b7ccu);
    load_args(&a, sp, fr, r4, r5, r6, r7);
    tc_call(0x8c02872cu, &a);

    /* 0x8c02b77c: push r12, r11; call 0x8c02872c(rd32(r13+4*rd32(r9+16)), 0, 0, r10) */
    sp -= 4;
    wr32(sp, r12);
    sp -= 4;
    wr32(sp, r11);
    r6 = 0u;
    fr[7] = rdf32(0x8c02b7c0u);
    fr[6] = rdf32(0x8c02b804u);
    fr[5] = rdf32(sp + 0x44);
    r5 = r6;
    r0 = rd32(r9 + 0x10);
    r7 = r10;
    r0 = r0 << 2;
    r4 = rd32(r13 + r0);
    fr[4] = rdf32(0x8c02b7ccu);
    load_args(&a, sp, fr, r4, r5, r6, r7);
    tc_call(0x8c02872cu, &a);

    /* 0x8c02b7a0: push r12, r11 (no call); r5 = r6 = 0; r7 = r10 */
    r6 = 0u;
    sp -= 4;
    wr32(sp, r12);
    r5 = r6;
    sp -= 4;
    wr32(sp, r11);
    r7 = r10;
    goto L808;
L808:
    /* 0x8c02b808: call 0x8c02872c(rd32(r13+4*rd32(r9+20)), 0, 0, r10) */
    fr[7] = rdf32(0x8c02b940u);
    fr[6] = rdf32(0x8c02b944u);
    fr[5] = rdf32(sp + 0x4c);
    r0 = rd32(r9 + 0x14);
    r0 = r0 << 2;
    r4 = rd32(r13 + r0);
    fr[4] = rdf32(0x8c02b948u);
    load_args(&a, sp, fr, r4, r5, r6, r7);
    tc_call(0x8c02872cu, &a);

    /* 0x8c02b824: call 0x8c029308(r12, rd32(r12+16), -1, 0) */
    r12 = 0x8c0cd33cu;
    fr[8] = rdf32(0x8c02b940u);
    fr[7] = rdf32(0x8c02b954u);
    fr[6] = rdf32(0x8c02b958u);
    fr[5] = rdf32(0x8c02b95cu);
    r5 = rd32(r12 + 0x10);
    r6 = 0xffffffffu;
    r7 = 0u;
    fr[4] = rdf32(0x8c02b960u);
    r4 = r12;
    load_args(&a, sp, fr, r4, r5, r6, r7);
    tc_call(0x8c029308u, &a);

    /* 0x8c02b844: call 0x8c029308(r12, rd32(r12+16), -1, 0) with the second constant set */
    fr[8] = rdf32(0x8c02b940u);
    r5 = rd32(r12 + 0x10);
    fr[7] = rdf32(0x8c02b954u);
    fr[6] = rdf32(0x8c02b968u);
    fr[5] = rdf32(0x8c02b95cu);
    fr[4] = rdf32(0x8c02b96cu);
    r6 = 0xffffffffu;
    r7 = 0u;
    r4 = r12;
    load_args(&a, sp, fr, r4, r5, r6, r7);
    tc_call(0x8c029308u, &a);

    /* 0x8c02b864: push 3 words, then call 0x8c06829c(sp+128) */
    r4 = 0x80u;
    r2 = rd32(r8);
    r2 = r2 + 1u;
    sp -= 4;
    wr32(sp, r2);
    r3 = rd32(r13 + 0x738u);
    r2 = 0x8c09f9a0u;
    sp -= 4;
    wr32(sp, r3);
    sp -= 4;
    wr32(sp, r2);
    r4 = r4 + sp;
    load_args(&a, sp, fr, r4, r5, r6, r7);
    tc_call(0x8c06829cu, &a);

    /* 0x8c02b87c: push 1 and r11; call 0x8c02872c(sp+136, 0, 0, 0xffff6600) */
    r4 = 0x88u;
    r2 = 1u;
    sp -= 4;
    wr32(sp, r2);
    r6 = 0u;
    sp -= 4;
    wr32(sp, r11);
    r5 = r6;
    fr[7] = rdf32(0x8c02b940u);
    fr[6] = rdf32(0x8c02b97cu);
    fr[5] = rdf32(0x8c02b980u);
    r7 = 0xffff6600u;
    r4 = r4 + sp;
    r3 = r11;
    fr[4] = rdf32(0x8c02b984u);
    load_args(&a, sp, fr, r4, r5, r6, r7);
    tc_call(0x8c02872cu, &a);

    /* 0x8c02b8a2: pop the pushed words, then call 0x8c018f42 after G_8c0a5ff8 = frame[+0x1c] */
    sp += 0x5c;
    r2 = 0x8c0a5ff8u;
    r3 = rd32(sp + 0x1c);
    wr32(r2, r3);
    load_args(&a, sp, fr, r4, r5, r6, r7);
    tc_call(0x8c018f42u, &a);

    /* 0x8c02b8ae onward: epilogue (register restores and rts; no memory writes) */
    return;
}
