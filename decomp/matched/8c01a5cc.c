#include "tc_rt.h"

void fn_8c01a5cc(s32 param_r4)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0;
    u32 r10 = 0, r11 = 0, r12 = 0, r13 = 0;
    u32 sp = 0x8cffe000u;
    u32 p = (u32)param_r4;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f;
    f32 fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f, fr10 = 0.0f;
    int t = 0;

    /* 8c01a5cc: mov.l r13,@-r15; r12; r11; r10; sts.l PR,@-r15 */
    sp -= 4u;
    wr32(sp, r13);
    sp -= 4u;
    wr32(sp, r12);
    sp -= 4u;
    wr32(sp, r11);
    sp -= 4u;
    wr32(sp, r10);
    sp -= 4u;
    wr32(sp, 0u); /* PR (return address) is not known here */
    sp -= 176u;   /* 8c01a5d6: add -0xb0,r15 */

    r11 = rd32(p + 264u);
    r4 = rd32(p + 268u);

    /* 8c01a5e4..8c01a60a: r13 = number of set bits 0..3 of the flags word */
    r0 = rd32(r4 + 532u);
    r13 = 0u;
    if ((r0 & 1u) != 0u) {
        r13 += 1u;
    }
    if ((r0 & 2u) != 0u) {
        r13 += 1u;
    }
    if ((r0 & 4u) != 0u) {
        r13 += 1u;
    }
    r12 = r11;
    if ((r0 & 8u) != 0u) {
        r13 += 1u;
    }

    /* 8c01a612..8c01a628: fr2 = [r12+132] * [0x8c01a694]; [sp+4] = fr2; call 8c062e1e */
    fr3 = rdf32(0x8c01a694u);
    r12 += 0x54u;
    r0 = 132u;
    r10 = r11;
    r4 = 140u;
    r5 = r10;
    fr2 = rdf32(r12 + r0);
    r0 = 4u;
    fr2 = fr2 * fr3;
    wrf32(sp + r0, fr2);
    {
        TcArgs a = {{0}};
        a.r[0] = sp + 140u;
        a.r[1] = r5;
        (void)tc_call(0x8c062e1eu, &a);
    }

    /* 8c01a62a..8c01a650 */
    r4 = 164u;
    r6 = sp;
    r0 = 312u;
    r6 += 116u;
    r4 += sp;
    r5 = r6;
    fr6 = rdf32(r4);
    r4 += 4u;
    r5 += 8u;
    fr7 = rdf32(r11 + r0);
    r7 = 3u;
    fr5 = rdf32(r4);
    r4 += 4u;
    t = ((s32)r13 >= (s32)r7);
    fr6 = fr6 * fr7;
    fr4 = rdf32(r4);
    fr5 = fr5 * fr7;
    fr4 = fr4 * fr7;
    wrf32(r5, fr4);
    r5 -= 4u;
    wrf32(r5, fr5);
    wrf32(r6, fr6);
    if (!t) {
        goto L_65c;
    }

    /* 8c01a652..8c01a65a */
    r0 = 316u;
    fr3 = 0.0f;
    fr2 = rdf32(r11 + r0);
    t = (fr3 > fr2);
    if (!t) {
        goto L_69c;
    }

L_65c:
    /* 8c01a65c..8c01a67c */
    r4 = 152u;
    r6 = sp;
    r0 = 316u;
    r6 += 104u;
    r4 += sp;
    r5 = r6;
    fr6 = rdf32(r4);
    r4 += 4u;
    r5 += 8u;
    fr7 = rdf32(r11 + r0);
    fr5 = rdf32(r4);
    r4 += 4u;
    fr6 = fr6 * fr7;
    fr4 = rdf32(r4);
    fr5 = fr5 * fr7;
    fr4 = fr4 * fr7;
    wrf32(r5, fr4);
    r5 -= 4u;
    wrf32(r5, fr5);
    wrf32(r6, fr6);
    goto L_6c4;

L_69c:
    /* 8c01a69c..8c01a6c2 */
    fr3 = rdf32(0x8c01a7fcu);
    r4 = 152u;
    r6 = sp;
    r0 = 316u;
    r4 += sp;
    fr5 = rdf32(r4);
    r4 += 4u;
    r6 += 104u;
    fr7 = rdf32(r11 + r0);
    r5 = r6;
    fr6 = rdf32(r4);
    r4 += 4u;
    r5 += 8u;
    fr7 = fr7 * fr3;
    fr4 = rdf32(r4);
    fr4 = fr4 * fr7;
    fr5 = fr5 * fr7;
    fr6 = fr6 * fr7;
    wrf32(r5, fr4);
    r5 -= 4u;
    wrf32(r5, fr6);
    wrf32(r6, fr5);

L_6c4:
    /* 8c01a6c4..8c01a6da */
    t = ((s32)r13 >= (s32)r7);
    if (!t) {
        goto L_704;
    }
    {
        TcArgs a = {{0}};
        a.r[0] = r12 + 84u;
        a.r[1] = sp + 152u;
        fr0 = tc_callf(0x8c0612ccu, &a);
    }
    fr3 = 0.0f;
    fr4 = fr0;
    t = (fr3 > fr4);
    if (!t) {
        goto L_704;
    }

    /* 8c01a6dc..8c01a702 */
    r4 = 152u;
    r6 = r12 + 84u;
    fr10 = fr4;
    r5 = r6;
    r4 += sp;
    fr5 = rdf32(r5);
    r5 += 4u;
    fr9 = rdf32(r4);
    r4 += 4u;
    fr6 = rdf32(r5);
    r5 += 4u;
    fr8 = rdf32(r4);
    r4 += 4u;
    fr10 = -fr10;
    fr4 = rdf32(r4);
    fr7 = rdf32(r5);
    fr0 = fr10;
    fr6 = fr0 * fr8 + fr6;
    fr7 = fr0 * fr4 + fr7;
    fr5 = fr0 * fr9 + fr5;
    wrf32(r5, fr7);
    r5 -= 4u;
    wrf32(r5, fr6);
    wrf32(r6, fr5);

L_704:
    /* 8c01a704..8c01a77c */
    r4 = r12 + 84u;
    r0 = 284u;
    r6 = sp + 92u;
    fr5 = rdf32(r4);
    r4 += 4u;
    fr7 = rdf32(r11 + r0);
    r5 = r6;
    fr6 = rdf32(r4);
    r4 += 4u;
    r5 += 8u;
    fr5 = fr5 * fr7;
    r7 = sp;
    fr4 = rdf32(r4);
    fr6 = fr6 * fr7;
    r4 = sp + 116u;
    fr4 = fr4 * fr7;
    r7 = sp + 80u;
    wrf32(r5, fr4);
    r5 -= 4u;
    wrf32(r5, fr6);
    r5 = r7;
    wrf32(r6, fr5);
    r6 = sp;
    r6 += 104u;
    fr9 = rdf32(r4);
    r4 += 4u;
    fr7 = rdf32(r6);
    r6 += 4u;
    r5 += 8u;
    fr8 = rdf32(r4);
    r4 += 4u;
    fr9 = fr9 - fr7;
    fr6 = rdf32(r6);
    r6 += 4u;
    fr5 = rdf32(r4);
    fr4 = rdf32(r6);
    fr5 = fr5 - fr4;
    r6 = sp;
    fr8 = fr8 - fr6;
    r6 = sp + 80u;
    r4 = sp + 92u;
    r0 = 4u;
    wrf32(r5, fr5);
    r5 -= 4u;
    wrf32(r5, fr8);
    r5 = r6;
    wrf32(r7, fr9);

    /* 8c01a75a..8c01a7bc */
    fr8 = rdf32(r4);
    r4 += 4u;
    fr5 = rdf32(r5);
    r5 += 4u;
    fr9 = rdf32(r4);
    r4 += 4u;
    fr7 = rdf32(r5);
    r5 += 4u;
    fr5 = fr5 - fr8;
    fr4 = rdf32(r4);
    r4 = sp + 80u;
    fr6 = rdf32(r5);
    fr7 = fr7 - fr9;
    fr6 = fr6 - fr4;
    wrf32(r5, fr6);
    r5 -= 4u;
    wrf32(r5, fr7);
    fr7 = 1.0f;
    wrf32(r6, fr5);
    r6 = r12 + 72u;
    r5 = r6 + 8u;
    fr3 = rdf32(sp + r0);
    fr7 = fr7 / fr3;
    fr5 = rdf32(r4);
    r4 += 4u;
    fr3 = 0.0f;
    fr6 = rdf32(r4);
    r4 += 4u;
    fr5 = fr5 * fr7;
    fr4 = rdf32(r4);
    fr6 = fr6 * fr7;
    r4 = r12 + 120u;
    fr4 = fr4 * fr7;
    wrf32(r5, fr4);
    r5 -= 4u;
    wrf32(r5, fr6);
    wrf32(r6, fr5);
    r6 = sp;
    fr6 = rdf32(r4);
    r4 += 4u;
    r6 += 116u;
    fr7 = rdf32(0x8c01a804u);
    r5 = r6;
    fr5 = rdf32(r4);
    r4 += 4u;
    r5 += 8u;
    r0 = 312u;
    fr6 = fr6 * fr7;
    fr4 = rdf32(r4);
    fr5 = fr5 * fr7;
    fr4 = fr4 * fr7;
    wrf32(r5, fr4);
    r5 -= 4u;
    wrf32(r5, fr5);
    wrf32(r6, fr6);
    fr2 = rdf32(r11 + r0);
    t = (fr2 == fr3);
    if (t) {
        fr2 = rdf32(0x8c01a95cu);
    } else {
        fr2 = rdf32(0x8c01a808u);
    }

    /* 8c01a7c2 / 8c01a80c: shared tail */
    r4 = 152u;
    r6 = sp;
    r0 = 308u;
    r4 += sp;
    fr5 = rdf32(r4);
    r4 += 4u;
    r6 += 104u;
    fr1 = rdf32(r11 + r0);
    r5 = r6;
    fr6 = rdf32(r4);
    r4 += 4u;
    r5 += 8u;
    fr1 = fr1 * fr2;
    fr4 = rdf32(r4);
    fr7 = fr1;
    fr7 = -fr7;
    fr4 = fr4 * fr7;
    fr6 = fr6 * fr7;
    fr5 = fr5 * fr7;
    wrf32(r5, fr4);
    r5 -= 4u;
    wrf32(r5, fr6);
    wrf32(r6, fr5);

    /* 8c01a838..8c01a8b6: build the vectors and call 8c0612e4 */
    r4 = sp;
    r6 = sp;
    r4 += 104u;
    r7 = r12;
    r6 += 116u;
    fr9 = rdf32(r4);
    r4 += 4u;
    fr7 = rdf32(r6);
    r6 += 4u;
    r7 += 96u;
    fr8 = rdf32(r4);
    r4 += 4u;
    r5 = r7;
    fr6 = rdf32(r6);
    r6 += 4u;
    r5 += 8u;
    fr5 = rdf32(r4);
    fr9 = fr9 - fr7;
    fr4 = rdf32(r6);
    fr8 = fr8 - fr6;
    fr6 = 0.0f;
    fr5 = fr5 - fr4;
    fr4 = 1.0f;
    wrf32(r5, fr5);
    r5 -= 4u;
    wrf32(r5, fr8);
    r5 = sp + 116u;
    fr5 = 0.0f;
    r4 = r5 + 8u;
    wrf32(r7, fr9);
    wrf32(r4, fr6);
    r4 -= 4u;
    wrf32(r4, fr4);
    wrf32(r5, fr5);
    r5 = sp + 116u;
    r4 = sp + 152u;
    fr6 = rdf32(r5);
    r5 += 4u;
    fr10 = rdf32(r4);
    r4 += 4u;
    fr7 = rdf32(r5);
    r5 += 4u;
    r7 = sp + 128u;
    fr9 = rdf32(r4);
    r4 += 4u;
    r6 = r7 + 8u;
    fr4 = rdf32(r5);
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
    r6 -= 4u;
    wrf32(r6, fr5);
    wrf32(r7, fr8);
    {
        TcArgs a = {{0}};
        a.r[0] = sp + 128u;
        fr0 = tc_callf(0x8c0612e4u, &a);
    }

    /* 8c01a8ba..8c01a8d8 */
    fr3 = rdf32(0x8c01a964u);
    t = (fr0 > fr3);
    if (!t) {
        goto L_9ac;
    }
    r0 = 156u;
    fr5 = 1.0f;
    fr4 = rdf32(sp + r0);
    fr5 = -fr5;
    t = (fr5 > fr4);
    if (!t) {
        goto L_8d2;
    }
    fr4 = fr5;
    goto L_8da;

L_8d2:
    fr2 = 1.0f;
    t = (fr4 > fr2);
    if (!t) {
        goto L_8da;
    }
    fr4 = fr2;

L_8da:
    /* 8c01a8da..8c01a8ea */
    {
        TcArgs a = {{0}};
        a.fr[0] = fr4;
        fr0 = tc_callf(0x8c067f90u, &a);
    }
    wrf32(sp, fr0);
    {
        TcArgs a = {{0}};
        a.r[0] = sp + 128u;
        a.r[1] = sp + 128u;
        (void)tc_call(0x8c0612f4u, &a);
    }

    /* 8c01a8ee..8c01a8fc */
    fr2 = rdf32(sp);
    fr3 = 0.0f;
    t = (fr2 > fr3);
    if (!t) {
        goto L_9ac;
    }
    fr1 = rdf32(0x8c01a970u);
    t = (fr2 > fr1);
    if (!t) {
        goto L_980;
    }

    /* 8c01a8fe..8c01a950 */
    fr1 = rdf32(sp);
    fr2 = rdf32(0x8c01a974u);
    fr1 = fr1 * fr2;
    r6 = (u32)sh4_ftrc(fr1);
    r6 += 0xfffff000u;
    {
        TcArgs a = {{0}};
        a.r[0] = sp + 44u;
        a.r[1] = sp + 128u;
        a.r[2] = r6;
        (void)tc_call(0x8c0630aeu, &a);
    }
    r6 = r10;
    {
        TcArgs a = {{0}};
        a.r[0] = sp + 8u;
        a.r[1] = sp + 44u;
        a.r[2] = r6;
        (void)tc_call(0x8c06161cu, &a);
    }
    r2 = sp + 8u;
    r3 = rd32(r2);
    r1 = rd32(r2 + 4u);
    wr32(r10, r3);
    wr32(r10 + 4u, r1);
    r3 = rd32(r2 + 8u);
    r1 = rd32(r2 + 12u);
    wr32(r10 + 8u, r3);
    wr32(r10 + 12u, r1);
    r3 = rd32(r2 + 16u);
    r1 = rd32(r2 + 20u);
    wr32(r10 + 16u, r3);
    wr32(r10 + 20u, r1);
    r3 = rd32(r2 + 24u);
    r1 = rd32(r2 + 28u);
    wr32(r10 + 24u, r3);
    wr32(r10 + 28u, r1);
    r3 = rd32(r2 + 32u);
    wr32(r10 + 32u, r3);
    goto L_9ac;

L_980:
    /* 8c01a980..8c01a9aa */
    wrf32(sp + 168u, fr3);
    {
        TcArgs a = {{0}};
        a.r[0] = sp + 8u;
        a.r[1] = sp + 164u;
        (void)tc_call(0x8c062310u, &a);
    }
    {
        TcArgs a = {{0}};
        a.r[0] = sp + 8u;
        a.r[1] = sp + 8u;
        (void)tc_call(0x8c062e1eu, &a);
    }
    fr4 = rdf32(0x8c01aac8u);
    {
        TcArgs a = {{0}};
        a.r[0] = r10;
        a.r[1] = sp + 8u;
        a.r[2] = r10;
        a.fr[0] = fr4;
        (void)tc_call(0x8c063f34u, &a);
    }

L_9ac:
    /* 8c01a9ac..8c01a9be: clear the word at r11+0x110, unwind the frame, return */
    wr32(r11 + 272u, 0u);
    return;
}
