#include "tc_rt.h"

void fn_8c01af38(s32 param_1, s32 param_2)
{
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
    u32 sp = 0u;
    u32 macl = 0u;
    f32 fr2 = 0.0f;
    f32 fr3 = 0.0f;
    f32 fr4 = 0.0f;
    f32 fr5 = 0.0f;
    f32 fr6 = 0.0f;
    f32 fr7 = 0.0f;
    f32 fr8 = 0.0f;
    f32 fr9 = 0.0f;
    TcArgs a = { {0u, 0u, 0u, 0u},
                 {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
                 {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u},
                 {0u, 0u, 0u, 0u} };

    /* prologue: push r13,r12,r11,r10,r9,r8,PR; add #-12,r15 */
    sp = 0x8cffe000u;
    sp -= 4u; wr32(sp, r13);
    sp -= 4u; wr32(sp, r12);
    sp -= 4u; wr32(sp, r11);
    sp -= 4u; wr32(sp, r10);
    sp -= 4u; wr32(sp, r9);
    sp -= 4u; wr32(sp, r8);
    sp -= 4u; wr32(sp, 0u);
    sp -= 12u;

    r4 = (u32)param_1;
    r5 = (u32)param_2;
    r11 = 0x26cu;
    r12 = r5;
    r0 = 0x10cu;
    r2 = 0x1cu;
    macl = r11 * r4;
    r4 = rd32(r12 + r0);
    r0 = 0x240u;
    r3 = 0x8c0d5904u;
    r1 = rd32(r4 + r0);
    r11 = macl;
    macl = r2 * r1;
    r11 = r11 + r3;
    r3 = 0x244u;
    r10 = macl;
    r3 = r3 + r4;
    r10 = r10 + r3;
    r1 = rd32(r10 + 0x18u);
    if (r1 == 0u) goto L_exit;

    r0 = rd32(r4 + 0x240u);
    if (r0 != 1u) goto L_afb4;
    r0 = 0x64u;
    r3 = 0x08000000u;
    r2 = rd32(r12 + r0);
    if ((r2 & r3) != 0u) goto L_afbe;
    r2 = rd32(r10 + 0x14u);
    if ((s32)r2 > 0) goto L_afbe;
    goto L_exit;

L_afb4:
    r1 = rd32(r10 + 0x14u);
    if ((s32)r1 <= 0) goto L_exit;

L_afbe:
    r2 = 0x8c0a5544u;
    r9 = 1u;
    r7 = rd32(r2);
    r3 = r7;
    r6 = 0u;
    if ((r3 & r9) == 0u) goto L_afdc;
    r0 = 0x220u;
    r3 = 0x40000u;
    r5 = rd32(r11 + r0);
    r1 = rd32(r5 + 0x0cu);
    if ((r1 & r3) != 0u) goto L_b00a;
    r5 = r6;
    goto L_b02c;

L_afdc:
    r3 = 2u;
    r0 = 0x210u;
    r5 = rd32(r11 + r0);
    if ((r7 & r3) == 0u) goto L_afee;
    r0 = 0x18u;
    fr4 = rdf32(r5 + r0);
    r5 = r9;
    goto L_aff4;

L_afee:
    r0 = 0x1cu;
    fr4 = rdf32(r5 + r0);
    r5 = r3;

L_aff4:
    fr3 = rdf32(0x8c01b068u);
    if (!(fr4 > fr3)) goto L_b012;
    r0 = 0x21cu;
    r2 = rd32(r11 + r0);
    if ((r2 & r5) != 0u) goto L_b00e;
    r2 = rd32(r11 + r0);
    r2 = r2 | r5;
    wr32(r11 + r0, r2);

L_b00a:
    r5 = r9;
    goto L_b02c;

L_b00e:
    r5 = r6;
    goto L_b02c;

L_b012:
    fr2 = rdf32(0x8c01b06cu);
    if (!(fr2 > fr4)) goto L_b02a;
    r0 = 0x21cu;
    r2 = rd32(r11 + r0);
    if ((r2 & r5) == 0u) goto L_b02a;
    r2 = rd32(r11 + r0);
    r5 = ~r5;
    r2 = r2 & r5;
    wr32(r11 + r0, r2);

L_b02a:
    r5 = r6;

L_b02c:
    if (r5 == 0u) goto L_exit;

    /* L_b034 */
    r0 = 0x238u;
    r3 = 0u;
    r2 = 0x8c0a76c4u;
    r7 = r6;
    r1 = rd32(r11 + r0);
    r13 = rd32(r2);
    if (!(r1 > r3)) goto L_b08a;
    r0 = rd32(r4 + 0x240u);
    if (r0 == 1u) {
        r5 = 150u;
    } else {
        r5 = 500u;
    }
    r0 = 0x238u;
    r3 = rd32(r11 + r0);
    r5 = r5 + r3;
    if (r13 < r5) goto L_exit;

L_b08a:
    r0 = 0x238u;
    wr32(r11 + r0, r13);
    r0 = 0x20cu;
    r3 = rd32(r4 + r0);
    if (r3 == 0u) goto L_b0a8;
    r0 = 0x20cu;
    r3 = 0x8000u;
    r5 = rd32(r4 + r0);
    r0 = 0x48u;
    r2 = rd32(r5 + r0);
    if ((r2 & r3) == 0u) goto L_b0a8;
    r0 = 0x88u;
    r7 = rd32(r5 + r0);

L_b0a8:
    r0 = rd32(r4 + 0x240u);
    if (r0 == 1u) goto L_b0bc;
    if (r0 == 2u) goto L_b0cc;
    if (r0 == 3u) goto L_b0ee;
    goto L_exit;

L_b0bc:
    /* call 0x8c03b820(r4=r12, r5=r10, r6=@(0x14c,r11)) */
    r0 = 0x14cu;
    r5 = r10;
    r6 = rd32(r11 + r0);
    a.r[0] = r12;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.s[0] = rd32(sp);
    tc_call(0x8c03b820u, &a);
    goto L_exit;

L_b0cc:
    if (r7 == 0u) goto L_b0d4;
    r5 = rd32(r7);
    goto L_b0d6;

L_b0d4:
    r5 = r6;

L_b0d6:
    /* call 0x8c016980(r4=r12, r5, r6=r10, r7=@(0x14c,r11), s0=r9) */
    r0 = 0x14cu;
    r6 = r10;
    sp -= 4u;
    wr32(sp, r9);
    r7 = rd32(r11 + r0);
    a.r[0] = r12;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.s[0] = rd32(sp);
    tc_call(0x8c016980u, &a);
    sp += 4u;
    r2 = rd32(r10 + 0x14u);
    r2 = r2 - 1u;
    wr32(r10 + 0x14u, r2);
    goto L_exit;

L_b0ee:
    if (r7 == 0u) goto L_b0f6;
    r13 = rd32(r7 + 4u);
    goto L_b0f8;

L_b0f6:
    r13 = r6;

L_b0f8:
    r0 = 0x108u;
    r5 = r13;
    r8 = rd32(r12 + r0);
    r0 = 0x40u;
    r7 = r8;
    r3 = rd32(r7 + 0x34u);
    r2 = rd32(r3 + r0);
    if (r5 >= r2) {
        r4 = r6;
    } else {
        r4 = r5 << 1;
        r3 = r5;
        r4 = r4 + r3;
        r2 = rd32(r7 + 0x44u);
        r4 = r4 << 4;
        r4 = r4 + r2;
    }
    if (r4 == 0u) goto L_exit;

    r6 = r4;
    r4 = r8 + 0x24u;
    r7 = sp;
    r6 = r6 + 0x24u;
    fr8 = rdf32(r4);
    r4 = r4 + 4u;
    fr7 = rdf32(r6);
    r6 = r6 + 4u;
    r5 = r7;
    fr9 = rdf32(r4);
    r4 = r4 + 4u;
    r5 = r5 + 8u;
    fr6 = rdf32(r6);
    r6 = r6 + 4u;
    fr8 = fr8 + fr7;
    fr5 = rdf32(r4);
    fr4 = rdf32(r6);
    fr9 = fr9 + fr6;
    fr5 = fr5 + fr4;
    wrf32(r5, fr5);
    r5 = r5 - 4u;
    wrf32(r5, fr9);
    r5 = sp;
    wrf32(r7, fr8);

    /* call 0x8c0470e8(r4=r12, r5=sp) */
    a.r[0] = r12;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.s[0] = rd32(sp);
    r0 = tc_call(0x8c0470e8u, &a);
    if (r0 == 0u) goto L_b18c;

    /* call 0x8c041cfe(r4=r12, r5=0x40000006, r6=r8+0x24) */
    r5 = 0x40000006u;
    r6 = r8 + 0x24u;
    a.r[0] = r12;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.s[0] = rd32(sp);
    tc_call(0x8c041cfeu, &a);
    goto L_exit;

L_b18c:
    /* call 0x8c016980(r4=r12, r5=r13, r6=r10, r7=@(0x14c,r11), s0=r9) */
    r0 = 0x14cu;
    r5 = r13;
    r6 = r10;
    sp -= 4u;
    wr32(sp, r9);
    r7 = rd32(r11 + r0);
    a.r[0] = r12;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.s[0] = rd32(sp);
    tc_call(0x8c016980u, &a);
    sp += 4u;
    r2 = rd32(r10 + 0x14u);
    r2 = r2 - 1u;
    wr32(r10 + 0x14u, r2);

L_exit:
    /* epilogue: add #12,r15; pop PR and r8..r13 (no memory writes) */
    return;
}
