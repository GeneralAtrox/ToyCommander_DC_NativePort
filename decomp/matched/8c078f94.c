#include "tc_rt.h"

static void clr_args(TcArgs *a)
{
    u32 i;
    for (i = 0u; i < 4u; i++) {
        a->r[i] = 0u;
        a->rlo[i] = 0u;
    }
    for (i = 0u; i < 8u; i++) {
        a->fr[i] = 0.0f;
        a->s[i] = 0u;
    }
}

void fn_8c078f94(u32 param_3, u32 param_4)
{
    const u32 sp0 = 0x8cffe000u;
    const u32 F = sp0 - 176u;
    const u32 P = param_3;
    const f32 KA = 0.5f;
    const f32 KB = 0.5f;
    const f32 KC = -6.0f;
    u32 r2 = 0u;
    u32 r3 = 0u;
    u32 r4 = 0u;
    u32 r5 = 0u;
    u32 r6 = 0u;
    u32 r7 = 0u;
    u32 r9 = 0u;
    u32 r10 = 0u;
    u32 r11 = 0u;
    u32 r12 = 0u;
    u32 rv = 0u;
    u32 t = 0u;
    s32 fpul = 0;
    f32 fr0 = 0.0f;
    f32 fr1 = 0.0f;
    f32 fr2 = 0.0f;
    f32 fr3 = 0.0f;
    f32 fr4 = 0.0f;
    f32 fr5 = 0.0f;
    f32 fr6 = 0.0f;
    f32 fr7 = 0.0f;
    f32 fr8 = 0.0f;
    f32 fr9 = 0.0f;
    f32 fr10 = 0.0f;
    f32 fr11 = 0.0f;
    TcArgs a;

    clr_args(&a);

    /* prologue: push r13, r12, r11, r10, r9, r8, PR */
    wr32(sp0 - 4u, sh4_r(13));
    wr32(sp0 - 8u, sh4_r(12));
    wr32(sp0 - 12u, sh4_r(11));
    wr32(sp0 - 16u, sh4_r(10));
    wr32(sp0 - 20u, sh4_r(9));
    wr32(sp0 - 24u, sh4_r(8));
    wr32(sp0 - 28u, 0u);

    r12 = rd32(P + 0x14u);
    if ((r12 & 0x02000000u) != 0u) {
        if (rd32(0x8c0a76d8u) == 0u) {
            goto L_94d4;
        }
    }
    if (rd32(P + 0x1cu) != 0xffffffffu) {
        r12 = r12 | param_4;
    }

    /* bsr 8c079768 with stack argument s0 = F+144 */
    wr32(F - 4u, F + 144u);
    clr_args(&a);
    a.r[0] = P;
    a.r[1] = F + 132u;
    a.r[2] = F + 136u;
    a.r[3] = F + 140u;
    a.s[0] = rd32(F - 4u);
    (void)tc_call(0x8c079768u, &a);

    fr4 = rdf32(F + 144u);
    fr3 = fr4;
    fpul = sh4_ftrc(fr3);
    r7 = (u32)fpul;
    fr5 = rdf32(F + 140u);
    fr6 = rdf32(F + 136u);
    fr7 = rdf32(F + 132u);
    wrf32(0x8c110dfcu, fr7);
    wrf32(0x8c110e00u, fr6);
    wrf32(0x8c110e04u, fr5);
    wrf32(0x8c110e08u, fr4);
    fr3 = rdf32(0x8c110e04u);
    fpul = sh4_ftrc(fr3);
    r2 = rd32(0x8c110df8u);
    fr3 = rdf32(0x8c110e00u);
    r6 = (u32)fpul;
    fpul = sh4_ftrc(fr3);
    fr3 = rdf32(0x8c110dfcu);
    r5 = (u32)fpul;
    fpul = sh4_ftrc(fr3);
    r4 = (u32)fpul;
    clr_args(&a);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    (void)tc_call(r2, &a);

    if ((r12 & 0x00100000u) != 0u) {
        clr_args(&a);
        a.r[0] = 0x8c0fc51cu;
        (void)tc_call(0x8c0553fcu, &a);
        clr_args(&a);
        a.r[0] = P;
        a.r[1] = F + 132u;
        (void)tc_call(0x8c0788fcu, &a);
    }

    fr4 = rdf32(F + 140u);
    r3 = r12 & 1u;
    fr3 = rdf32(F + 132u);
    wrf32(F + 44u, fr3);
    wr32(F + 52u, r3);
    if ((r12 & 0x40000u) != 0u) {
        goto L_9052;
    }
    goto L_9252;

L_9052:
    r3 = rd32(P + 0x24u);
    if (r3 == 0u) {
        goto L_94c4;
    }
    fr3 = rdf32(rd32(P + 0x24u) + 0x28u);
    wrf32(F + 4u, fr3);
    fr3 = rdf32(rd32(P + 0x24u) + 0x2cu);
    wrf32(F + 0u, fr3);
    if ((r12 & 0x100u) != 0u) {
        goto L_913e;
    }
    fr2 = fr4;
    fr3 = rdf32(F + 44u);
    fr1 = 1.0f;
    fr2 = fr2 - fr3;
    fr0 = rdf32(F + 4u);
    fr2 = fr2 + fr1;
    if (!(fr2 > fr0)) {
        goto L_90fe;
    }
    if ((r12 & 0x40u) == 0u) {
        goto L_90f0;
    }
    fr0 = rdf32(F + 44u);
    fr4 = fr4 - fr0;
    fr0 = KA;
    fr3 = rdf32(F + 44u);
    fr2 = rdf32(F + 4u);
    fr3 = fr3 + fr0 * fr4;
    fr2 = fr2 * fr0;
    fr3 = fr3 - fr2;
    wrf32(F + 132u, fr3);

L_90f0:
    fr3 = rdf32(F + 4u);
    fr2 = rdf32(F + 132u);
    fr2 = fr2 + fr3;
    wrf32(F + 140u, fr2);

L_90fe:
    fr1 = rdf32(F + 0u);
    fr3 = rdf32(F + 136u);
    fr2 = rdf32(F + 144u);
    fr2 = fr2 - fr3;
    fr3 = 1.0f;
    fr2 = fr2 + fr3;
    if (!(fr2 > fr1)) {
        goto L_913e;
    }
    if ((r12 & 0x20000000u) == 0u) {
        goto L_9132;
    }
    fr4 = rdf32(F + 136u);
    fr3 = fr4;
    fr2 = rdf32(F + 144u);
    fr0 = KA;
    fr2 = fr2 - fr4;
    fr1 = fr1 * fr0;
    fr3 = fr3 + fr0 * fr2;
    fr3 = fr3 - fr1;
    wrf32(F + 136u, fr3);

L_9132:
    fr3 = rdf32(F + 0u);
    fr2 = rdf32(F + 136u);
    fr2 = fr2 + fr3;
    wrf32(F + 144u, fr2);

L_913e:
    r3 = rd32(F + 52u);
    if (r3 == 0u) {
        goto L_916e;
    }
    fr3 = 1.0f;
    fr2 = rdf32(F + 132u);
    fr2 = fr2 + fr3;
    wrf32(F + 132u, fr2);
    fr2 = rdf32(F + 136u);
    fr2 = fr2 + fr3;
    wrf32(F + 136u, fr2);
    fr2 = rdf32(F + 140u);
    fr2 = fr2 + fr3;
    wrf32(F + 140u, fr2);
    fr2 = rdf32(F + 144u);
    fr2 = fr2 + fr3;
    wrf32(F + 144u, fr2);

L_916e:
    fr4 = rdf32(F + 4u);
    fr5 = rdf32(F + 0u);
    clr_args(&a);
    a.r[0] = F + 0x6cu;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    (void)tc_call(0x8c056268u, &a);

    fr3 = rdf32(F + 108u);
    wrf32(F + 40u, fr3);
    fr3 = rdf32(F + 112u);
    wrf32(F + 36u, fr3);
    fr3 = rdf32(F + 116u);
    wrf32(F + 32u, fr3);
    fr3 = rdf32(F + 112u);
    wrf32(F + 28u, fr3);
    fr3 = rdf32(F + 116u);
    wrf32(F + 24u, fr3);
    fr3 = rdf32(F + 120u);
    wrf32(F + 20u, fr3);
    fr3 = rdf32(F + 108u);
    wrf32(F + 16u, fr3);
    fr3 = rdf32(F + 120u);
    wrf32(F + 12u, fr3);
    if ((r12 & 0x10u) != 0u) {
        clr_args(&a);
        a.r[0] = F + 36u;
        a.r[1] = F + 12u;
        (void)tc_call(0x8c04f6fau, &a);
        clr_args(&a);
        a.r[0] = F + 28u;
        a.r[1] = F + 20u;
        (void)tc_call(0x8c04f6fau, &a);
    }
    if ((r12 & 8u) != 0u) {
        clr_args(&a);
        a.r[0] = F + 40u;
        a.r[1] = F + 32u;
        (void)tc_call(0x8c04f6fau, &a);
        clr_args(&a);
        a.r[0] = F + 24u;
        a.r[1] = F + 16u;
        (void)tc_call(0x8c04f6fau, &a);
    }

    /* four pushes: sp goes F-4, F-8, F-12, F-16 */
    fr3 = rdf32(F + 12u);
    wrf32(F - 4u, fr3);
    fr3 = rdf32(F + 16u);
    wrf32(F - 8u, fr3);
    fr3 = rdf32(F + 20u);
    wrf32(F - 12u, fr3);
    fr3 = rdf32(F + 24u);
    wrf32(F - 16u, fr3);

    fr11 = rdf32(F + 28u);
    fr10 = rdf32(F + 32u);
    fr9 = rdf32(F + 36u);
    fr8 = rdf32(F + 40u);
    r4 = rd32(P + 0x24u);
    fr7 = rdf32(F + 144u);
    fr6 = rdf32(F + 140u);
    fr5 = rdf32(F + 136u);
    fr4 = rdf32(F + 132u);
    clr_args(&a);
    a.r[0] = r4;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    a.fr[3] = fr7;
    a.fr[4] = fr8;
    a.fr[5] = fr9;
    a.fr[6] = fr10;
    a.fr[7] = fr11;
    a.s[0] = rd32(F - 16u);
    a.s[1] = rd32(F - 12u);
    a.s[2] = rd32(F - 8u);
    a.s[3] = rd32(F - 4u);
    (void)tc_call(0x8c051b14u, &a);
    goto L_94c4;

L_9252:
    if ((r12 & 0x800000u) != 0u) {
        goto L_94c4;
    }
    wr32(F + 48u, 0u);
    fr2 = rdf32(P + 8u);
    fr3 = rdf32(P + 0u);
    fr2 = fr2 - fr3;
    fr3 = KC;
    fr1 = rdf32(0x8c0fc5dcu + 0x81cu);
    fr2 = fr2 + fr3;
    fr2 = fr2 / fr1;
    fpul = sh4_ftrc(fr2);
    r10 = (u32)fpul;
    if ((s32)r10 <= 0) {
        goto L_94d4;
    }

    r3 = rd32(P + 0x20u);
    r11 = rd32(0x8c1129e4u);
    if (r3 == 0u) {
        goto L_9298;
    }
    clr_args(&a);
    a.rlo[0] = r11;
    a.rlo[1] = rd32(P + 0x20u);
    (void)tc_call(0x8c067e88u, &a);
    goto L_929c;

L_9298:
    wr8(r11, (u8)0u);

L_929c:
    r3 = rd32(P + 0x10u);
    if (r3 == 0x10u) {
        goto L_92b8;
    }
    if (r3 == 0x2000u) {
        goto L_92b8;
    }
    if (r3 == 0x100u) {
        goto L_92cc;
    }
    if (r3 == 0x4000u) {
        goto L_92cc;
    }
    goto L_92ea;

L_92b8:
    r4 = rd32(P + 0x28u);
    r4 = rd32(r4);
    clr_args(&a);
    a.r[0] = r4;
    rv = tc_call(0x8c04ea84u, &a);
    clr_args(&a);
    a.r[0] = r11;
    a.r[1] = rv;
    (void)tc_call(0x8c0682e4u, &a);
    goto L_92ea;

L_92cc:
    r3 = rd32(P + 0x30u);
    fr3 = rdf32(r3);
    wrf32(F - 4u, fr3);
    wr32(F - 8u, 0x8c0a27a8u);
    clr_args(&a);
    a.r[0] = F - 8u + 0x4cu;
    a.s[0] = rd32(F - 8u);
    (void)tc_call(0x8c06829cu, &a);
    clr_args(&a);
    a.r[0] = r11;
    a.r[1] = F + 0x44u;
    (void)tc_call(0x8c0682e4u, &a);

L_92ea:
    clr_args(&a);
    a.r[0] = r11;
    rv = tc_call(0x8c068320u, &a);
    r9 = rv;
    r3 = r10 + r11;
    wr32(F + 64u, r9);
    wr32(F + 56u, r3);
    if (!((s32)r9 > (s32)r10)) {
        goto L_937a;
    }
    if (r9 == 1u) {
        goto L_937a;
    }
    r2 = rd32(P + 0x14u);
    if ((r2 & 0x100u) == 0u) {
        goto L_936c;
    }
    r9 = r9 - r10;
    clr_args(&a);
    a.r[0] = r11 + 1u;
    a.r[1] = r9 + r11 + 1u;
    a.r[2] = r10;
    wr8(r11, (u8)0xabu);
    (void)tc_call(0x8c0681c4u, &a);
    goto L_9372;

L_936c:
    wr8(rd32(F + 56u), (u8)0u);

L_9372:
    clr_args(&a);
    a.r[0] = r11;
    rv = tc_call(0x8c068320u, &a);
    r9 = rv;

L_937a:
    fr4 = rdf32(F + 132u);
    r2 = rd32(P + 0x14u);
    if ((r2 & 0x40u) == 0u) {
        goto L_93aa;
    }
    fr3 = rdf32(0x8c0fc5dcu + 0x81cu);
    fpul = sh4_ftrc(fr3);
    fr3 = rdf32(F + 140u);
    fr4 = fr4 + fr3;
    fr3 = KB;
    r4 = (u32)fpul;
    t = r4 * r9;
    fr4 = fr4 * fr3;
    r4 = t;
    if ((s32)r4 < 0) {
        t = 1u;
    } else {
        t = 0u;
    }
    r4 = r4 + t;
    r4 = (u32)(((s32)r4) >> 1);
    fpul = (s32)r4;
    fr2 = (f32)fpul;
    fr4 = fr4 - fr2;

L_93aa:
    wrf32(F + 60u, fr4);
    r2 = rd32(P + 0x14u);
    fr4 = rdf32(F + 136u);
    if ((r2 & 0x20000000u) != 0u) {
        goto L_93d2;
    }
    fr3 = rdf32(F + 136u);
    fr1 = rdf32(0x8c0fcdfcu);
    fr2 = rdf32(F + 144u);
    fr2 = fr2 - fr3;
    fr3 = 1.0f;
    fr3 = fr3 + fr3;
    fr1 = fr1 * fr3;
    if (!(fr2 == fr1)) {
        goto L_93e6;
    }

L_93d2:
    fr3 = rdf32(F + 144u);
    fr4 = fr4 + fr3;
    fr3 = KB;
    fr2 = rdf32(0x8c0fc5dcu + 0x820u);
    fr4 = fr4 * fr3;
    fr2 = fr2 * fr3;
    fr4 = fr4 - fr2;

L_93e6:
    wrf32(F + 8u, fr4);
    if ((r12 & 0x40000000u) == 0u) {
        goto L_93fe;
    }
    fr3 = 1.0f;
    fr2 = rdf32(F + 8u);
    fr2 = fr2 + fr3;
    wrf32(F + 8u, fr2);
    goto L_941a;

L_93fe:
    r2 = rd32(F + 52u);
    if (r2 == 0u) {
        goto L_941a;
    }
    fr3 = 1.0f;
    fr2 = rdf32(F + 60u);
    fr2 = fr2 + fr3;
    wrf32(F + 60u, fr2);
    fr1 = rdf32(F + 8u);
    fr1 = fr1 + fr3;
    wrf32(F + 8u, fr1);

L_941a:
    if ((rd32(P + 0x14u) & 0x80u) == 0u) {
        goto L_942e;
    }
    wr32(0x8c0a7844u, rd32(P + 0x3cu));
    r3 = 0xff000000u;
    goto L_9434;

L_942e:
    r5 = rd32(P + 0x3cu);
    r3 = 0xffffffffu;
    wr32(0x8c0a7844u, r5);

L_9434:
    wr32(0x8c0a7848u, r3);
    clr_args(&a);
    a.r[0] = r11;
    a.fr[0] = rdf32(F + 60u);
    a.fr[1] = rdf32(F + 8u);
    (void)tc_call(0x8c055e9au, &a);
    if ((r12 & 0x20000040u) != 0u) {
        goto L_94c4;
    }
    wr32(F + 48u, rd32(F + 48u) + r10);
    fr4 = rdf32(0x8c0fc5dcu + 0x820u);
    fr3 = rdf32(F + 8u);
    fr3 = fr3 + fr4;
    wrf32(F + 8u, fr3);
    r3 = rd32(F + 64u);
    r2 = rd32(F + 48u);
    if ((s32)r2 >= (s32)r3) {
        goto L_94c4;
    }
    fr2 = rdf32(F + 144u);
    fr2 = fr2 - fr4;
    if (!(fr2 > fr3)) {
        goto L_94c4;
    }
    clr_args(&a);
    a.r[0] = r11;
    a.r[1] = rd32(P + 0x20u) + rd32(F + 48u);
    a.r[2] = r10;
    rv = tc_call(0x8c068370u, &a);
    wr8(rd32(F + 56u), (u8)0u);
    goto L_941a;

L_94c4:
    if (rd32(P + 0x10u) != 0x1000u) {
        goto L_94d4;
    }
    clr_args(&a);
    a.r[0] = P;
    a.r[1] = F + 132u;
    (void)tc_call(0x8c078d5cu, &a);

L_94d4:
    return;
}
