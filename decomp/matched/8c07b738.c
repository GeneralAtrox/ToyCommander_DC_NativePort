#include "tc_rt.h"

static f32 u2f(u32 v)
{
    union {
        u32 u;
        f32 f;
    } x;
    x.u = v;
    return x.f;
}

static TcArgs targs(u32 sp, u32 a4, u32 a5, u32 a6, u32 a7, u32 a0, u32 a1)
{
    TcArgs a;
    u32 i;
    for (i = 0; i < 8; i++) {
        a.s[i] = rd32(sp + 4 * i);
        a.fr[i] = 0.0f;
    }
    a.r[0] = a4;
    a.r[1] = a5;
    a.r[2] = a6;
    a.r[3] = a7;
    a.rlo[0] = a0;
    a.rlo[1] = a1;
    a.rlo[2] = 0;
    a.rlo[3] = 0;
    return a;
}

s32 fn_8c07b738(s32 param_3)
{
    const u32 sp = 0x8cffdf98u;
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0;
    u32 r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0;
    s32 fpul = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f;
    f32 fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f;
    TcArgs a;

    /* prologue: saved registers */
    wr32(0x8cffdffcu, r13);
    wr32(0x8cffdff8u, r12);
    wr32(0x8cffdff4u, r11);
    wr32(0x8cffdff0u, r10);
    wr32(0x8cffdfecu, r9);
    wr32(0x8cffdfe8u, r8);
    wr32(0x8cffdfe4u, 0);

    r4 = (u32)param_3;
    r12 = r4;
    r0 = 0x60;
    r3 = 0xffffffffu;
    wr32(sp + 0x20, r3);
    r0 = rd32(r12 + 0x60);
    r9 = 0;
    if ((r0 & 2) == 0) goto L760;
    r2 = 0x8c0ad6a4u;
    wr32(r12 + 0x18, r9);
    wr32(r2, r9);
    goto L84a;

L760:
    r3 = 0x8c0ad6b8u;
    r0 = rd32(r3);
    r4 = r0;
    if (r0 != 0xffffffffu) goto L772;
    r4 = r12;
    a = targs(sp, r4, r5, r6, r7, r0, r1);
    r0 = tc_call(0x8c07b614u, &a);
    r10 = r0;
    goto L780;

L772:
    r1 = 0x8c1128c8u;
    r2 = rd32(r1);
    if (r2 == r12) goto L77e;
    r0 = 0xfffffffeu;
    goto L194;

L77e:
    r10 = r4;

L780:
    r0 = r10;
    if (r0 != 0xfffffffeu) goto L792;
    r2 = 0x8c1128c4u;
    r3 = 0xfffffffeu;
    wr32(r2, r9);
    wr32(r12 + 0x18, r9);
    wr32(sp + 0x20, r3);

L792:
    r4 = 0x54;
    r3 = 0x8c0fc48cu;
    r2 = r10 * r4;
    r6 = rd32(r3);
    r7 = 3 & r6;
    r8 = 0x8c0a7804u;
    r11 = 0x8c0ad6bcu;
    wr32(sp + 0, r2);
    if (r7 != 0) goto L7ae;
    goto Lc0ac;

L7ae:
    r0 = 0xffffffffu;
    if ((s32)r10 > (s32)r0) goto L7b8;
    goto Lc16a;

L7b8:
    r1 = rd32(r11);
    if (r1 == 0) goto L80c;
    r3 = rd32(r12 + 8);
    if ((s32)r3 < 0) goto L7c4;
    r5 = rd32(r12 + 8);
    r3 = rd32(r12 + 0x20);
    r4 = r4 * r5;
    r4 = r4 + r3;
    r3 = 0x200u;
    r2 = rd32(r4 + 0x14);
    if ((r2 & r3) == 0) goto L7de;
    if (r5 == r10) goto L80c;
    goto L7de;

L7c4:
    wr32(r12 + 0x18, r9);
    goto L84a;

L7de:
    wr32(r12 + 0x18, r9);
    goto L84a;

L80c:
    r13 = rd32(r12 + 0x20);
    r4 = 2;
    r3 = rd32(sp + 0);
    r5 = 0x8c0a76c4u;
    r13 = r13 + r3;
    r3 = rd32(r12 + 8);
    r4 = r4 & r7;
    if (r3 != r10) goto L864;

    r0 = 0x64;
    r1 = rd32(r12 + 0x64);
    if (r1 != 0) goto L852;
    if (r4 == 0) goto L832;
    r2 = rd32(r13 + 0x14);
    r3 = 0x200u;
    if ((r2 & r3) != 0) goto L84e;

L832:
    r0 = 1;
    if ((r7 & r0) == 0) goto L840;
    r2 = rd32(r13 + 0x14);
    r3 = 0x20000u;
    if ((r2 & r3) != 0) goto L84e;

L840:
    r2 = 0x8c0fc48cu;
    wr32(r12 + 0xc, r10);
    r3 = rd32(r2);
    wr32(r12 + 0x18, r3);
    wr32(r12 + 0x1c, r9);
    goto L84a;

L84e:
    r0 = 0x64;
    wr32(r12 + 0x64, r9);

L852:
    r2 = rd32(r12 + 0x18);
    r3 = 0xffffdd8fu;
    r2 = r2 & r3;
    wr32(r12 + 0x18, r2);
    r1 = rd32(r5);
    r2 = 0x1f4u;
    r1 = r1 + r2;
    wr32(r12 + 0x14, r1);
    goto L8be;

L84a:
    r0 = 0xffffffffu;
    goto L194;

L864:
    r3 = rd32(r12 + 0xc);
    if (r3 != r10) goto L8a8;
    r2 = rd32(r5);
    r1 = rd32(r12 + 0x14);
    if (r2 > r1) goto L880;
    r0 = rd32(r12 + 0x1c);
    if ((r0 & 0x70u) != 0) goto L880;
    r6 = r6 << 4;
    wr32(r12 + 0x18, r6);
    goto L88a;

L880:
    r3 = 0x1f4u;
    wr32(r12 + 0x18, r6);
    r2 = rd32(r5);
    r2 = r2 + r3;
    wr32(r12 + 0x14, r2);

L88a:
    r3 = rd32(r12 + 0x18);
    if (r3 == 0) goto L8be;
    r3 = rd32(r12 + 0x18);
    wr32(r12 + 0x1c, r3);
    goto L8be;

L8a8:
    r3 = 0x1f4u;
    wr32(r12 + 0x18, r6);
    wr32(r12 + 0xc, r10);
    r2 = rd32(r5);
    r2 = r2 + r3;
    wr32(r12 + 0x14, r2);
    r1 = rd32(r12 + 0x18);
    if (r1 == 0) goto L8be;
    r1 = rd32(r12 + 0x18);
    wr32(r12 + 0x1c, r1);

L8be:
    r3 = 1;
    wr32(r11, r3);
    r3 = 0x200u;
    r2 = rd32(r13 + 0x1c);
    wr32(sp + 0x20, r2);
    r1 = rd32(r13 + 0x14);
    r7 = 4;
    if ((r1 & r3) == 0) goto L8d8;
    r2 = 0x8c1128c8u;
    r0 = 0x8c0ad6b8u;
    wr32(r0, r10);
    wr32(r2, r12);

L8d8:
    fr5 = rdf32(0x8c07b98cu);
    r11 = 0x8c0a7814u;
    r0 = rd32(r13 + 0x10);
    r6 = 0xa8u;
    r5 = 0x400000u;
    if (r0 == 8) goto L946;
    if (r0 == 0x10) goto L9a0;
    if (r0 == 0x20) goto Lba5c;
    if (r0 == 0x40) goto Lbaac;
    if (r0 == 0x100) goto Lbae2;
    if (r0 == 0x200) goto Lbb7c;
    if (r0 == 0x400) goto Lbb9c;
    if (r0 == 0x800) goto Lbbdc;
    if (r0 == 0x8000) goto Lbdac;
    if (r0 == 0x80) goto Lbf0a;
    if (r0 == 0x1000) goto Lbf1c;
    goto Lc090;

L946:
    r0 = rd32(r13 + 0x14);
    if ((r0 & 2) != 0) goto Lc0a8;
    r0 = 0x50;
    r2 = rd32(r13 + 0x50);
    if (r2 == 0) goto L964;
    r3 = 0x8c07a28eu;
    r4 = r12;
    r5 = r13;
    a = targs(sp, r4, r5, r6, r7, r0, r1);
    tc_call(0x8c07a28eu, &a);
    goto Lc090;

L964:
    r3 = rd32(r13 + 0x28);
    r2 = rd32(r13 + 0x2c);
    r1 = rd32(r3);
    r1 = r1 ^ r2;
    wr32(r3, r1);
    goto Lc090;

L9a0:
    r0 = rd32(r12 + 0x20);
    r3 = rd32(sp + 0);
    r2 = 0x80u;
    r0 = r0 + r3;
    wr32(sp + 4, r0);
    r3 = rd32(r0 + r2);
    wr32(sp + 0, r3);
    r1 = rd32(sp + 4);
    r6 = r6 + r1;
    r3 = rd32(r6 + 0x2c);
    wr32(sp + 4, r3);
    r6 = rd32(r13 + 0x28);
    r6 = rd32(r6);
    if (r4 == 0) goto La4a;

    r1 = rd32(r12 + 8);
    if (r1 == r10) goto L9c8;
    fr3 = 0.0f;
    wrf32(r11, fr3);

L9c8:
    r2 = 0x8c1128c8u;
    r3 = 0x8c0ad6b8u;
    wr32(r3, r10);
    wr32(r2, r12);
    r1 = rd32(r13 + 0x14);
    if ((r1 & r5) == 0) goto La1c;

    fr3 = rdf32(r13);
    wrf32(sp + 0x28, fr3);
    r0 = 0x28;
    fr2 = rdf32(r8);
    fr2 = fr2 - fr3;
    fpul = sh4_ftrc(fr2);
    fr2 = rdf32(sp + 0x28);
    r0 = 8;
    fr1 = rdf32(r13 + 8);
    r0 = rd32(sp + 4);
    r1 = (u32)fpul;
    fr1 = fr1 - fr2;
    fpul = (s32)r1;
    fr3 = (f32)fpul;
    fpul = sh4_ftrc(fr1);
    r1 = (u32)fpul;
    fr7 = fr3;
    fpul = (s32)r1;
    r1 = rd32(r13 + 0x2c);
    r0 = r0 + r1;
    fr1 = (f32)fpul;
    fpul = (s32)r0;
    r1 = rd32(sp + 0);
    fr2 = (f32)fpul;
    fpul = (s32)r1;
    fr6 = fr1;
    fr0 = (f32)fpul;
    fr5 = fr2;
    fr4 = fr0;
    {
        TcArgs fa;
        u32 i;
        for (i = 0; i < 8; i++) {
            fa.s[i] = rd32(sp + 4 * i);
            fa.fr[i] = 0.0f;
        }
        fa.r[0] = r4;
        fa.r[1] = r5;
        fa.r[2] = r6;
        fa.r[3] = r7;
        fa.rlo[0] = r0;
        fa.rlo[1] = r1;
        fa.rlo[2] = 0;
        fa.rlo[3] = 0;
        fa.fr[0] = fr4;
        fa.fr[1] = fr5;
        fa.fr[2] = fr6;
        fa.fr[3] = fr7;
        fr0 = tc_callf(0x8c04f16cu, &fa);
    }
    fpul = sh4_ftrc(fr0);
    r6 = (u32)fpul;
    goto Lba30;

La1c:
    fr3 = rdf32(r11);
    fpul = sh4_ftrc(fr3);
    r1 = (u32)fpul;
    r0 = r7;
    a = targs(sp, r4, r5, r6, r7, r0, r1);
    r0 = tc_call(0x8c067c64u, &a);
    r1 = rd32(r13 + 0x2c);
    r0 = r0 * r1;
    r6 = r6 + r0;

Lba30:
    fr3 = 0.0f;
    wrf32(r11, fr3);
    r3 = rd32(sp + 0);
    if ((s32)r6 >= (s32)r3) goto Lba3c;
    r6 = rd32(sp + 0);

Lba3c:
    r3 = rd32(sp + 4);
    if (!((s32)r6 > (s32)r3)) goto Lba46;
    r6 = rd32(sp + 4);
    r3 = rd32(r13 + 0x28);
    wr32(r3, r6);
    goto Lc090;

Lba46:
    r3 = rd32(r13 + 0x28);
    wr32(r3, r6);
    goto Lc090;

La4a:
    r1 = 0x8c0ad6c0u;
    r3 = rd32(r1);
    if (r3 != 0) goto La56;
    goto Lc090;

La56:
    r3 = 0xffffffffu;
    wr32(sp + 0x20, r3);
    goto Lc090;

Lba5c:
    r3 = 0x4f000000u;
    r0 = 0x34;
    fr3 = rdf32(r13 + 0x34);
    fpul = (s32)r3;
    fr2 = u2f((u32)fpul);
    if (fr2 > fr3) goto Lba6e;
    fr2 = fr2 + fr2;
    fr3 = fr3 - fr2;

Lba6e:
    fpul = sh4_ftrc(fr3);
    r3 = 0x8c0770b8u;
    r5 = rd32(r13 + 0x1c);
    r6 = (u32)fpul;
    r4 = r12;
    a = targs(sp, r4, r5, r6, r7, r0, r1);
    r0 = tc_call(0x8c0770b8u, &a);
    r4 = rd32(r13 + 0x28);
    r5 = r0;
    r2 = rd32(r5 + 0x2c);
    r4 = rd32(r4);
    r3 = rd32(r13 + 0x2c);
    r4 = r4 - r2;
    if ((s32)r4 >= (s32)r3) goto Lbadc;
    r4 = rd32(r13 + 0x2c);

Lbadc:
    r3 = rd32(r13 + 0x28);
    wr32(r3, r4);
    goto Lc090;

Lbaac:
    r3 = 0x4f000000u;
    r0 = 0x34;
    fr3 = rdf32(r13 + 0x34);
    fpul = (s32)r3;
    fr2 = u2f((u32)fpul);
    if (fr2 > fr3) goto Lbabe;
    fr2 = fr2 + fr2;
    fr3 = fr3 - fr2;

Lbabe:
    fpul = sh4_ftrc(fr3);
    r3 = 0x8c0770b8u;
    r5 = rd32(r13 + 0x1c);
    r6 = (u32)fpul;
    r4 = r12;
    a = targs(sp, r4, r5, r6, r7, r0, r1);
    r0 = tc_call(0x8c0770b8u, &a);
    r4 = rd32(r13 + 0x28);
    r5 = r0;
    r2 = rd32(r5 + 0x2c);
    r4 = rd32(r4);
    r3 = rd32(r13 + 0x2c);
    r4 = r4 + r2;
    if (!((s32)r4 > (s32)r3)) goto Lbadc2;
    r4 = rd32(r13 + 0x2c);

Lbadc2:
    r3 = rd32(r13 + 0x28);
    wr32(r3, r4);
    goto Lc090;

Lbae2:
    r7 = rd32(r12 + 0x20);
    r3 = rd32(sp + 0);
    r0 = 0x88u;
    r7 = r7 + r3;
    fr3 = rdf32(r7 + 0x88);
    wrf32(sp + 0x1c, fr3);
    r7 = r7 + r6;
    fr3 = rdf32(r7 + 0x34);
    wrf32(sp + 0x18, fr3);
    r3 = rd32(r13 + 0x30);
    fr4 = rdf32(r3);
    if (r4 == 0) goto Lbb6a;
    r1 = rd32(r12 + 8);
    if (r1 == r10) goto Lbb0c;
    fr3 = 0.0f;
    wrf32(r11, fr3);

Lbb0c:
    r2 = 0x8c1128c8u;
    r3 = 0x8c0ad6b8u;
    wr32(r3, r10);
    wr32(r2, r12);
    r1 = rd32(r13 + 0x14);
    if ((r1 & r5) == 0) goto Lbb40;
    fr3 = rdf32(r13);
    wrf32(sp + 0x30, fr3);
    r1 = 0x8c04f16cu;
    r0 = 8;
    fr6 = rdf32(r13 + 8);
    r0 = 0x34;
    fr7 = rdf32(r8);
    fr6 = fr6 - fr3;
    fr7 = fr7 - fr3;
    fr3 = rdf32(r13 + 0x34);
    r0 = 0x18;
    fr5 = rdf32(sp + 0x18);
    r0 = 0x1c;
    fr5 = fr5 + fr3;
    fr4 = rdf32(sp + 0x1c);
    {
        TcArgs fa;
        u32 i;
        for (i = 0; i < 8; i++) {
            fa.s[i] = rd32(sp + 4 * i);
            fa.fr[i] = 0.0f;
        }
        fa.r[0] = r4;
        fa.r[1] = r5;
        fa.r[2] = r6;
        fa.r[3] = r7;
        fa.rlo[0] = r0;
        fa.rlo[1] = r1;
        fa.rlo[2] = 0;
        fa.rlo[3] = 0;
        fa.fr[0] = fr4;
        fa.fr[1] = fr5;
        fa.fr[2] = fr6;
        fa.fr[3] = fr7;
        fr0 = tc_callf(0x8c04f16cu, &fa);
    }
    fr4 = fr0;
    goto Lbb4c;

Lbb40:
    r0 = 0x34;
    fr3 = rdf32(r11);
    fr0 = rdf32(r13 + 0x34);
    fr3 = fr3 * fr0;
    fr0 = fr5;
    fr4 = fr0 * fr3 + fr4;

Lbb4c:
    r0 = 0x1c;
    fr3 = 0.0f;
    wrf32(r11, fr3);
    fr2 = rdf32(sp + 0x1c);
    if (!(fr2 > fr4)) goto Lbb5a;
    fr4 = fr2;

Lbb5a:
    r0 = 0x18;
    fr3 = rdf32(sp + 0x18);
    r2 = rd32(r13 + 0x30);
    if (!(fr4 > fr3)) goto Lbb66;
    fr4 = fr3;

Lbb66:
    wrf32(r2, fr4);
    goto Lc090;

Lbb6a:
    r3 = 0x8c0ad6c0u;
    r2 = rd32(r3);
    if (r2 != 0) goto Lbb76;
    goto Lc090;

Lbb76:
    r2 = 0xffffffffu;
    wr32(sp + 0x20, r2);
    goto Lc090;

Lbb7c:
    r2 = 0x8c0770b8u;
    r5 = rd32(r13 + 0x1c);
    r6 = rd32(r13 + 0x2c);
    r4 = r12;
    a = targs(sp, r4, r5, r6, r7, r0, r1);
    r0 = tc_call(0x8c0770b8u, &a);
    r3 = rd32(r13 + 0x30);
    r4 = r0;
    r0 = 0x34;
    fr3 = rdf32(r4 + 0x34);
    fr4 = rdf32(r3);
    fr4 = fr4 - fr3;
    fr3 = rdf32(r13 + 0x34);
    if (!(fr3 > fr4)) goto Lbbba;
    fr4 = rdf32(r13 + 0x34);
    goto Lbbba;

Lbb9c:
    r3 = 0x8c0770b8u;
    r5 = rd32(r13 + 0x1c);
    r6 = rd32(r13 + 0x2c);
    r4 = r12;
    a = targs(sp, r4, r5, r6, r7, r0, r1);
    r0 = tc_call(0x8c0770b8u, &a);
    r2 = rd32(r13 + 0x30);
    r4 = r0;
    r0 = 0x34;
    fr3 = rdf32(r4 + 0x34);
    fr4 = rdf32(r2);
    fr4 = fr4 + fr3;
    fr3 = rdf32(r13 + 0x34);
    if (!(fr4 > fr3)) goto Lbbba;
    fr4 = rdf32(r13 + 0x34);

Lbbba:
    r3 = rd32(r13 + 0x30);
    wrf32(r3, fr4);
    goto Lc090;

Lbbdc:
    r4 = rd32(r12 + 0x20);
    r3 = rd32(sp + 0);
    r0 = 0x80u;
    r4 = r4 + r3;
    r2 = rd32(r4 + 0x80);
    r4 = r4 + r6;
    wr32(sp + 4, r2);
    r2 = rd32(r4 + 0x2c);
    r3 = rd32(r13 + 0x2c);
    r2 = r2 + r3;
    wr32(sp + 0, r2);
    r3 = rd32(r12 + 8);
    r4 = rd32(r13 + 0x28);
    r4 = rd32(r4);
    if (r3 == r10) goto Lbc06;
    fr2 = 0.0f;
    fr3 = 0.0f;
    wrf32(r11, fr3);
    wrf32(r11 + 4, fr2);

Lbc06:
    r0 = 0x14;
    r3 = 0x8c0ad6b8u;
    r2 = 0x8c1128c8u;
    wr32(r3, r10);
    wr32(r2, r12);
    r1 = rd32(sp + 4);
    fpul = (s32)r1;
    fr3 = (f32)fpul;
    wrf32(sp + 0x14, fr3);
    r0 = 0x10;
    r1 = rd32(sp + 0);
    fpul = (s32)r1;
    fr2 = (f32)fpul;
    wrf32(sp + 0x10, fr2);
    r0 = 4;
    fr3 = rdf32(r11 + 4);
    fpul = sh4_ftrc(fr3);
    r1 = (u32)fpul;
    r0 = r7;
    a = targs(sp, r4, r5, r6, r7, r0, r1);
    r6 = tc_call(0x8c067c64u, &a);
    r0 = rd32(r13 + 0x14);
    if ((r0 & 0x20u) == 0) goto Lbc82;
    r3 = rd32(r13 + 0x14);
    if ((r3 & r5) == 0) goto Lbc78;
    fr3 = rdf32(r13 + 4);
    wrf32(sp + 0x48, fr3);
    r0 = 4;
    fr2 = rdf32(r8 + 4);
    fr2 = fr2 - fr3;
    fpul = sh4_ftrc(fr2);
    fr2 = rdf32(sp + 0x48);
    fr1 = rdf32(r13 + 0xc);
    fr5 = rdf32(sp + 0x14);
    r3 = (u32)fpul;
    fr1 = fr1 - fr2;
    fpul = (s32)r3;
    fr3 = (f32)fpul;
    fpul = sh4_ftrc(fr1);
    r3 = (u32)fpul;
    fr7 = fr3;
    fpul = (s32)r3;
    fr1 = (f32)fpul;
    fr6 = fr1;
    fr4 = rdf32(sp + 0x10);
    goto Lbd70;

Lbc78:
    r3 = rd32(r13 + 0x2c);
    r6 = r3 * r6;
    r4 = r4 - r6;
    goto Lbd84;

Lbc82:
    if ((r0 & 0x10u) == 0) goto Lbcce;
    r1 = rd32(r13 + 0x14);
    if ((r1 & r5) == 0) goto Lbcc4;
    fr3 = rdf32(r13 + 4);
    wrf32(sp + 0x3c, fr3);
    r0 = 4;
    fr2 = rdf32(r8 + 4);
    fr2 = fr2 - fr3;
    fpul = sh4_ftrc(fr2);
    fr2 = rdf32(sp + 0x3c);
    fr1 = rdf32(r13 + 0xc);
    fr5 = rdf32(sp + 0x10);
    r3 = (u32)fpul;
    fr1 = fr1 - fr2;
    fr4 = rdf32(sp + 0x14);
    fpul = (s32)r3;
    fr3 = (f32)fpul;
    fpul = sh4_ftrc(fr1);
    r3 = (u32)fpul;
    fr7 = fr3;
    fpul = (s32)r3;
    fr1 = (f32)fpul;
    fr6 = fr1;
    goto Lbd70;

Lbcc4:
    r3 = rd32(r13 + 0x2c);
    r6 = r3 * r6;
    r4 = r4 + r6;
    goto Lbd84;

Lbcce:
    fr3 = rdf32(r11);
    fpul = sh4_ftrc(fr3);
    r1 = (u32)fpul;
    r0 = r7;
    a = targs(sp, r4, r5, r6, r7, r0, r1);
    r6 = tc_call(0x8c067c64u, &a);
    r0 = rd32(r13 + 0x14);
    if ((r0 & 8u) == 0) goto Lbd3a;
    r3 = rd32(r13 + 0x14);
    if ((r3 & r5) == 0) goto Lbd30;
    fr3 = rdf32(r13);
    wrf32(sp + 0x40, fr3);
    r0 = 0x40;
    fr2 = rdf32(r8);
    fr2 = fr2 - fr3;
    fpul = sh4_ftrc(fr2);
    fr2 = rdf32(sp + 0x40);
    fr1 = rdf32(r13 + 8);
    fr5 = rdf32(sp + 0x14);
    r3 = (u32)fpul;
    fr1 = fr1 - fr2;
    fr4 = rdf32(sp + 0x10);
    fpul = (s32)r3;
    fr3 = (f32)fpul;
    fpul = sh4_ftrc(fr1);
    r3 = (u32)fpul;
    fr7 = fr3;
    fpul = (s32)r3;
    fr1 = (f32)fpul;
    fr6 = fr1;
    goto Lbd70;

Lbd30:
    r3 = rd32(r13 + 0x2c);
    r6 = r3 * r6;
    r4 = r4 - r6;
    goto Lbd84;

Lbd3a:
    r3 = rd32(r13 + 0x14);
    if ((r3 & r5) == 0) goto Lbd7c;
    fr3 = rdf32(r13);
    wrf32(sp + 0x44, fr3);
    r0 = 0x44;
    fr2 = rdf32(r8);
    fr2 = fr2 - fr3;
    fpul = sh4_ftrc(fr2);
    fr2 = rdf32(sp + 0x44);
    fr1 = rdf32(r13 + 8);
    fr5 = rdf32(sp + 0x10);
    r3 = (u32)fpul;
    fr1 = fr1 - fr2;
    fr4 = rdf32(sp + 0x14);
    fpul = (s32)r3;
    fr3 = (f32)fpul;
    fpul = sh4_ftrc(fr1);
    r3 = (u32)fpul;
    fr7 = fr3;
    fpul = (s32)r3;
    fr1 = (f32)fpul;
    fr6 = fr1;

Lbd70:
    {
        TcArgs fa;
        u32 i;
        for (i = 0; i < 8; i++) {
            fa.s[i] = rd32(sp + 4 * i);
            fa.fr[i] = 0.0f;
        }
        fa.r[0] = r4;
        fa.r[1] = r5;
        fa.r[2] = r6;
        fa.r[3] = r7;
        fa.rlo[0] = 0;
        fa.rlo[1] = 0;
        fa.rlo[2] = 0;
        fa.rlo[3] = 0;
        fa.fr[0] = fr4;
        fa.fr[1] = fr5;
        fa.fr[2] = fr6;
        fa.fr[3] = fr7;
        fr0 = tc_callf(0x8c04f16cu, &fa);
    }
    fpul = sh4_ftrc(fr0);
    r4 = (u32)fpul;
    goto Lbd84;

Lbd7c:
    r3 = rd32(r13 + 0x2c);
    r6 = r3 * r6;
    r4 = r4 + r6;

Lbd84:
    fr2 = 0.0f;
    fr3 = 0.0f;
    wrf32(r11, fr3);
    wrf32(r11 + 4, fr2);
    r3 = rd32(sp + 4);
    if ((s32)r4 >= (s32)r3) goto Lbd98;
    r4 = rd32(sp + 4);
    r3 = rd32(r13 + 0x2c);
    goto Lbd98b;

Lbd98:
    r3 = rd32(r13 + 0x2c);

Lbd98b:
    r2 = rd32(sp + 0);
    r2 = r2 - r3;
    wr32(sp + 0, r2);
    if (!((s32)r4 > (s32)r2)) goto Lbda4;
    r4 = r2;

Lbda4:
    r1 = rd32(r13 + 0x28);
    wr32(r1, r4);
    goto Lbf00;

Lbdac:
    r4 = rd32(r12 + 0x20);
    r3 = rd32(sp + 0);
    r0 = 0x88u;
    r4 = r4 + r3;
    fr3 = rdf32(r4 + 0x88);
    r4 = r4 + r6;
    wrf32(sp + 0xc, fr3);
    r0 = 0x34u;
    fr2 = rdf32(r4 + 0x34);
    fr3 = rdf32(r13 + 0x34);
    fr2 = fr2 + fr3;
    wrf32(sp + 8, fr2);
    r3 = rd32(r13 + 0x30);
    r2 = rd32(r12 + 8);
    fr4 = rdf32(r3);
    if (r10 == r2) goto Lbddc;
    fr2 = 0.0f;
    fr3 = 0.0f;
    wrf32(r11, fr3);
    wrf32(r11 + 4, fr2);

Lbddc:
    r2 = 0x8c1128c8u;
    r3 = 0x8c0ad6b8u;
    wr32(r3, r10);
    wr32(r2, r12);
    r0 = rd32(r13 + 0x14);
    if ((r0 & 0x20u) == 0) goto Lbe1e;
    r1 = rd32(r13 + 0x14);
    if ((r1 & r5) == 0) goto Lbe0e;
    fr3 = rdf32(r13 + 4);
    wrf32(sp + 0x2c, fr3);
    fr7 = rdf32(r8 + 4);
    fr6 = rdf32(r13 + 0xc);
    fr7 = fr7 - fr3;
    fr5 = rdf32(sp + 0xc);
    fr6 = fr6 - fr3;
    fr4 = rdf32(sp + 8);
    goto Lbebc;

Lbe0e:
    fr3 = rdf32(r13 + 0x34);
    fr2 = rdf32(r11 + 4);
    fr2 = fr2 * fr3;
    fr2 = fr2 * fr5;
    fr4 = fr4 - fr2;
    goto Lbed2;

Lbe1e:
    if ((r0 & 0x10u) == 0) goto Lbe68;
    r1 = rd32(r13 + 0x14);
    if ((r1 & r5) == 0) goto Lbe48;
    fr3 = rdf32(r13 + 4);
    wrf32(sp + 0x24, fr3);
    fr7 = rdf32(r8 + 4);
    fr6 = rdf32(r13 + 0xc);
    fr5 = rdf32(sp + 8);
    fr7 = fr7 - fr3;
    fr6 = fr6 - fr3;
    fr4 = rdf32(sp + 0xc);
    goto Lbebc;

Lbe48:
    fr0 = rdf32(r13 + 0x34);
    fr3 = rdf32(r11 + 4);
    fr3 = fr3 * fr0;
    fr0 = fr5;
    fr4 = fr0 * fr3 + fr4;
    goto Lbed2;

Lbe68:
    r0 = rd32(r13 + 0x14);
    if ((r0 & 8u) == 0) goto Lbe9e;
    r1 = rd32(r13 + 0x14);
    if ((r1 & r5) == 0) goto Lbe90;
    fr3 = rdf32(r13);
    wrf32(sp + 0x34, fr3);
    fr6 = rdf32(r13 + 8);
    fr7 = rdf32(r8);
    fr5 = rdf32(sp + 0xc);
    fr6 = fr6 - fr3;
    fr7 = fr7 - fr3;
    fr4 = rdf32(sp + 8);
    goto Lbebc;

Lbe90:
    fr2 = rdf32(r11);
    fr3 = rdf32(r13 + 0x34);
    fr2 = fr2 * fr3;
    fr2 = fr2 * fr5;
    fr4 = fr4 - fr2;
    goto Lbed2;

Lbe9e:
    r1 = rd32(r13 + 0x14);
    if ((r1 & r5) == 0) goto Lbec6;
    fr3 = rdf32(r13);
    wrf32(sp + 0x38, fr3);
    fr6 = rdf32(r13 + 8);
    fr7 = rdf32(r8);
    fr5 = rdf32(sp + 8);
    fr6 = fr6 - fr3;
    fr7 = fr7 - fr3;
    fr4 = rdf32(sp + 0xc);
    goto Lbebc;

Lbec6:
    fr0 = rdf32(r13 + 0x34);
    fr3 = rdf32(r11);
    fr3 = fr3 * fr0;
    fr0 = fr5;
    fr4 = fr0 * fr3 + fr4;
    goto Lbed2;

Lbebc:
    {
        TcArgs fa;
        u32 i;
        for (i = 0; i < 8; i++) {
            fa.s[i] = rd32(sp + 4 * i);
            fa.fr[i] = 0.0f;
        }
        fa.r[0] = r4;
        fa.r[1] = r5;
        fa.r[2] = r6;
        fa.r[3] = r7;
        fa.rlo[0] = 0;
        fa.rlo[1] = 0;
        fa.rlo[2] = 0;
        fa.rlo[3] = 0;
        fa.fr[0] = fr4;
        fa.fr[1] = fr5;
        fa.fr[2] = fr6;
        fa.fr[3] = fr7;
        fr0 = tc_callf(0x8c04f16cu, &fa);
    }
    fr4 = fr0;

Lbed2:
    fr2 = 0.0f;
    r0 = 4;
    fr3 = 0.0f;
    wrf32(r11, fr3);
    wrf32(r11 + 4, fr2);
    fr3 = rdf32(sp + 0xc);
    if (!(fr3 > fr4)) goto Lbee8;
    fr4 = fr3;

Lbee8:
    fr3 = rdf32(r13 + 0x34);
    fr2 = rdf32(sp + 8);
    fr2 = fr2 - fr3;
    wrf32(sp + 8, fr2);
    if (!(fr4 > fr2)) goto Lbefc;
    fr4 = rdf32(sp + 8);

Lbefc:
    r3 = rd32(r13 + 0x30);
    wrf32(r3, fr4);

Lbf00:
    r2 = rd32(r12 + 0x18);
    r2 = r2 | 0x400u;
    wr32(r12 + 0x18, r2);
    goto Lc090;

Lbf0a:
    r1 = 0x8c0ad6c0u;
    r0 = rd32(r1);
    if (r0 != 0) goto Lbf16;
    goto Lc090;

Lbf16:
    r0 = 0xffffffffu;
    wr32(sp + 0x20, r0);
    goto Lc090;

Lbf1c:
    r11 = rd32(r13 + 0x20);
    if (r11 != 0) goto Lbf26;
    goto Lc090;

Lbf26:
    r3 = rd32(r11 + 0x18);
    r0 = 4;
    wr32(sp + 0, r3);
    r2 = rd32(r11 + 0x10);
    wr32(sp + 4, r2);
    fr4 = rdf32(r8);
    fr5 = rdf32(r8 + 4);
    {
        TcArgs fa;
        u32 i;
        for (i = 0; i < 8; i++) {
            fa.s[i] = rd32(sp + 4 * i);
            fa.fr[i] = 0.0f;
        }
        fa.r[0] = r13;
        fa.r[1] = r5;
        fa.r[2] = r6;
        fa.r[3] = r7;
        fa.rlo[0] = 0;
        fa.rlo[1] = 0;
        fa.rlo[2] = 0;
        fa.rlo[3] = 0;
        fa.fr[0] = fr4;
        fa.fr[1] = fr5;
        r5 = tc_call(0x8c076f04u, &fa);
    }
    if ((s32)r5 >= 0) {
        wr32(r11 + 0x10, r5);
        goto Lc01a;
    }
    r2 = rd32(r11 + 0x20);
    r0 = r5;
    if ((s32)r2 > 0) {
        r4 = rd32(r11 + 0x24);
    } else {
        r4 = rd32(r11 + 0x1c);
        r4 = r4 - 1;
    }
    if (r0 == 0xfffffffeu) goto Lbf7c;
    if (r0 == 0xfffffffdu) goto Lbfa8;
    if (r0 == 0xfffffffcu) goto Lbfec;
    if (r0 == 0xfffffffbu) goto Lbffe;
    if (r0 == 0xffffffffu) goto Lbffe;
    goto Lc01a;

Lbf7c:
    r3 = rd32(r11 + 0x10);
    if (!((s32)r3 > 0)) goto Lc01a;
    r1 = rd32(r11 + 0x10);
    r1 = r1 - r4;
    wr32(r11 + 0x10, r1);
    if ((s32)r1 < 0) wr32(r11 + 0x10, r9);
    r2 = rd32(r11 + 0x10);
    r3 = rd32(r11 + 0x18);
    if ((s32)r2 >= (s32)r3) goto Lc01a;
    r0 = rd32(r11 + 0x18);
    r0 = r0 - r4;
    wr32(r11 + 0x18, r0);
    if ((s32)r0 < 0) wr32(r11 + 0x18, r9);
    goto Lc01a;

Lbfa8:
    r2 = rd32(r11 + 0xc);
    r2 = r2 - 1;
    r3 = rd32(r11 + 0x10);
    if ((s32)r3 >= (s32)r2) goto Lc01a;
    r1 = rd32(r11 + 0x10);
    r1 = r1 + r4;
    r2 = r1;
    wr32(r11 + 0x10, r1);
    r3 = rd32(r11 + 0xc);
    if ((s32)r2 >= (s32)r3) {
        r0 = rd32(r11 + 0xc);
        r0 = r0 - 1;
        wr32(r11 + 0x10, r0);
    }
    r2 = rd32(r11 + 0x18);
    r3 = rd32(r11 + 0x1c);
    r1 = rd32(r11 + 0x10);
    r2 = r2 + r3;
    if (!((s32)r1 >= (s32)r2)) goto Lc01a;
    r2 = rd32(r11 + 0x18);
    r2 = r2 + r4;
    wr32(r11 + 0x18, r2);
    r3 = rd32(r11 + 0x1c);
    r1 = rd32(r11 + 0xc);
    r1 = r1 - r3;
    if (!((s32)r2 > (s32)r1)) goto Lc01a;
    r1 = rd32(r11 + 0xc);
    r3 = rd32(r11 + 0x1c);
    r1 = r1 - r3;
    wr32(r11 + 0x18, r1);
    goto Lc01a;

Lbfec:
    r2 = rd32(r11 + 0x18);
    if (!((s32)r2 > 0)) goto Lbff8;
    r1 = rd32(r11 + 0x18);
    r1 = r1 - 1;
    wr32(r11 + 0x18, r1);

Lbff8:
    r3 = rd32(r11 + 0x18);
    wr32(r11 + 0x10, r3);
    goto Lc01a;

Lbffe:
    r2 = rd32(r11 + 0xc);
    r3 = rd32(r11 + 0x1c);
    r1 = rd32(r11 + 0x18);
    r2 = r2 - r3;
    if ((s32)r1 >= (s32)r2) goto Lc010;
    r2 = rd32(r11 + 0x18);
    r2 = r2 + 1;
    wr32(r11 + 0x18, r2);

Lc010:
    r1 = rd32(r11 + 0x18);
    r3 = rd32(r11 + 0x1c);
    wr32(r11 + 0x10, r1 + r3 - 1);

Lc01a:
    r2 = rd32(r13 + 0x14);
    if ((r2 & 0x80000000u) == 0) goto Lc026;
    r0 = rd32(r13 + 0x1c);
    wr32(r12 + 0x10, r0);

Lc026:
    r2 = rd32(r11 + 0x10);
    r3 = rd32(sp + 4);
    r4 = 0xfffffdffu;
    if (r2 == r3) goto Lc058;
    r3 = rd32(r12 + 0x18);
    r1 = 0x8c0ad6b8u;
    r3 = r3 & r4;
    wr32(r12 + 0x18, r3);
    r2 = rd32(r12 + 0x18);
    r3 = 0x100u;
    r2 = r2 | r3;
    wr32(r12 + 0x18, r2);
    r2 = 0x8c1128c8u;
    wr32(r1, r10);
    wr32(r2, r12);
    goto Lc080;

Lc058:
    r0 = rd32(r12 + 0x18);
    if ((r0 & 0x70u) == 0) goto Lc074;
    r4 = rd32(r11 + 0x10);
    if ((s32)r4 < 0) goto Lc080;
    r2 = rd32(r11 + 0xc);
    if ((s32)r4 >= (s32)r2) goto Lc080;
    r1 = rd32(r12 + 0x18);
    r1 = r1 | 0x200u;
    wr32(r12 + 0x18, r1);
    goto Lc080;

Lc074:
    r3 = 0x8c0ad6b8u;
    r0 = r0 & r4;
    r2 = 0x8c1128c8u;
    wr32(r12 + 0x18, r0);
    wr32(r3, r10);
    wr32(r2, r12);

Lc080:
    r1 = rd32(sp + 0);
    r3 = rd32(r11 + 0x18);
    if (r1 == r3) goto Lc090;
    r2 = rd32(r12 + 0x18);
    r2 = r2 | 0x400u;
    wr32(r12 + 0x18, r2);

Lc090:
    r0 = rd32(r13 + 0x14);
    if ((r0 & 2u) != 0) goto Lc0a8;
    r0 = rd32(r13 + 0x14);
    if ((r0 & 1u) != 0) goto Lc0a8;
    r4 = r13;
    a = targs(sp, r4, r5, r6, r7, r0, r1);
    tc_call(0x8c077db6u, &a);
    r0 = rd32(r13 + 0x14);
    r0 = r0 | 1u;
    wr32(r13 + 0x14, r0);

Lc0a8:
    wr32(r12 + 8, r10);
    goto Lc16a;

Lc0ac:
    r0 = 0x8c1128c8u;
    r1 = 0xffffffffu;
    r2 = 0x8c0ad6b8u;
    wr32(r11, r9);
    wr32(r2, r1);
    wr32(r0, r9);
    wr32(r12 + 0x18, r9);
    r0 = rd32(r12 + 8);
    if (r0 == 0xffffffffu) goto Lc154;
    r13 = rd32(r12 + 8);
    r3 = rd32(r12 + 0x20);
    r13 = r4 * r13;
    r13 = r13 + r3;
    r0 = rd32(r13 + 0x14);
    if ((r0 & 2u) != 0) goto Lc0e4;
    r0 = rd32(r13 + 0x14);
    if ((r0 & 1u) == 0) goto Lc0e4;
    r4 = r13;
    a = targs(sp, r4, r5, r6, r7, r0, r1);
    tc_call(0x8c077db6u, &a);
    r2 = rd32(r13 + 0x14);
    r2 = r2 & 0xfffffffeu;
    wr32(r13 + 0x14, r2);

Lc0e4:
    r0 = rd32(r13 + 0x10);
    if (r0 != 0x1000u) goto Lc150;
    r2 = rd32(r13 + 0x14);
    r3 = 0x8000u;
    if ((r2 & r3) == 0) goto Lc14c;
    r11 = rd32(r13 + 0x20);
    if (r11 == 0) goto Lc150;
    r0 = rd32(r11 + 0x10);
    wr32(sp + 4, r0);
    r0 = 4;
    fr4 = rdf32(r8);
    fr5 = rdf32(r8 + 4);
    {
        TcArgs fa;
        u32 i;
        for (i = 0; i < 8; i++) {
            fa.s[i] = rd32(sp + 4 * i);
            fa.fr[i] = 0.0f;
        }
        fa.r[0] = r13;
        fa.r[1] = r5;
        fa.r[2] = r6;
        fa.r[3] = r7;
        fa.rlo[0] = 0;
        fa.rlo[1] = 0;
        fa.rlo[2] = 0;
        fa.rlo[3] = 0;
        fa.fr[0] = fr4;
        fa.fr[1] = fr5;
        r4 = tc_call(0x8c076f04u, &fa);
    }
    if ((s32)r4 >= 0) {
        wr32(r11 + 0x10, r4);
        r2 = r4;
        wr32(r11 + 0x14, r4);
        r3 = rd32(r13 + 0x1c);
        wr32(sp + 0x20, r3);
    } else {
        r1 = rd32(r11 + 0x14);
        wr32(r11 + 0x10, r1);
    }
    r2 = rd32(r11 + 0x10);
    r3 = rd32(sp + 4);
    if (r2 == r3) goto Lc150;
    wr32(r12 + 0x18, 0x100u);
    goto Lc150;

Lc14c:
    r0 = rd32(r13 + 0x1c);
    wr32(sp + 0x20, r0);

Lc150:
    wr32(r12 + 8, 0xffffffffu);

Lc154:
    r4 = 0x8c0ad6a8u;
    if ((s32)r10 >= 0) {
        r13 = rd32(r12 + 0x20);
        r3 = rd32(sp + 0);
        r13 = r13 + r3;
        r2 = rd32(r13 + 0x1c);
        wr32(r4, r2);
        goto Lc16a;
    }
    wr32(r4, 0xffffffffu);

Lc16a:
    r0 = rd32(sp + 0x20);
    if (r0 != 0xffffffffu) goto Lc176;
    wr32(0x8c0ad6a4u, r9);
    goto Lc17a;

Lc176:
    wr32(0x8c0ad6a4u, r13);

Lc17a:
    r3 = rd32(0x8c0ad6c0u);
    if (r3 != 0) goto Lc192;
    r0 = 0x7c;
    r3 = rd32(r12 + 0x7c);
    if (r3 == 0) goto Lc192;
    r5 = rd32(sp + 0x20);
    r4 = r12;
    a = targs(sp, r4, r5, r6, r7, r0, r1);
    tc_call(rd32(r12 + 0x7c), &a);

Lc192:
    r0 = rd32(sp + 0x20);

    return (s32)r0;

L194:
    return (s32)r0;
}
