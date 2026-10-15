#include "tc_rt.h"

/* mov.b @rN,rM: byte load, sign-extended. */
static u32 ld8s(u32 addr)
{
    return (u32)(s32)(s8)rd8(addr);
}

/* Builds the callee argument block. s[] are the words at @(0,r15)..@(28,r15) = sp..sp+28. */
static void init_args(TcArgs *a, u32 sp, u32 r4v, u32 r5v, u32 r6v, u32 r7v,
                      f32 f4v, f32 f5v, f32 f6v, f32 f7v, f32 f8v)
{
    u32 i;

    a->r[0] = r4v;
    a->r[1] = r5v;
    a->r[2] = r6v;
    a->r[3] = r7v;
    a->fr[0] = f4v;
    a->fr[1] = f5v;
    a->fr[2] = f6v;
    a->fr[3] = f7v;
    a->fr[4] = f8v;
    a->fr[5] = 0.0f;
    a->fr[6] = 0.0f;
    a->fr[7] = 0.0f;
    for (i = 0u; i < 8u; i++) {
        a->s[i] = rd32(sp + 4u * i);
    }
}

void fn_8c047f20(u32 param_r4, f32 param_fr4, f32 param_fr5, f32 param_fr6, f32 param_fr7, f32 param_fr8)
{
    /* r15 after the prologue: 0x8cffe000 - 28 (pushed r8-r13, PR) - 132 (locals).
     * The entry values of r8-r13 and PR are not inputs here, so those save slots are not written. */
    const u32 sp = 0x8cffdf60u;
    u32 r0 = 0u, r1 = 0u, r2 = 0u, r3 = 0u, r4 = 0u, r5 = 0u, r6 = 0u, r7 = 0u;
    u32 r8 = 0u, r9 = 0u, r10 = 0u, r11 = 0u, r12 = 0u, r13 = 0u;
    u32 fpul = 0u;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f;
    int t = 0;
    TcArgs a;

    /* 8c047f2e..8c047f58 */
    r4 = param_r4;
    fr4 = param_fr4;
    fr5 = param_fr5;
    fr6 = param_fr6;
    wrf32(sp + 0x08u, fr4);
    wrf32(sp + 0x34u, fr5);
    wrf32(sp + 0x10u, fr6);
    wrf32(sp + 0x24u, param_fr7);
    wrf32(sp + 0x00u, param_fr8);
    wr32(sp + 0x1cu, r4);
    r12 = 0u;
    r3 = 0x8c0a730cu;
    r2 = 1u;
    r1 = 0x8c0d8424u;
    wr32(r3, r12);
    wr32(r1, r2);
    r0 = rd32(sp + 0x1cu);
    t = (r0 == 0u);
    if (!t) goto L_8c047f5c;
    return;

    /* 8c047f5c..8c047f6a */
L_8c047f5c:
    r4 = rd32(sp + 0x1cu);
    init_args(&a, sp, r4, r5, r6, r7, fr4, fr5, fr6, param_fr7, param_fr8);
    r0 = tc_call(0x8c068320u, &a);
    r4 = 0xc17u;
    t = ((s32)r0 >= (s32)r4);
    wr32(sp + 0x20u, r0);
    if (!t) goto L_8c047f6c;
    wr32(sp + 0x20u, r4);

    /* 8c047f6c..8c047f9a */
L_8c047f6c:
    r3 = sp + 0x44u;
    r2 = sp + 0x45u;
    r1 = 0x8c0d64d4u;
    wr32(sp + 0x30u, r3);
    wr32(sp + 0x2cu, r2);
    fr0 = rdf32(sp + 0x08u);
    fr3 = rdf32(sp + 0x10u);
    r3 = 0x8c0d8428u;
    fr3 = fr3 - fr0;
    fr2 = fr3;
    fr3 = fr0;
    fr0 = rdf32(0x8c04803cu);
    fr3 = fr0 * fr2 + fr3;
    wrf32(sp + 0x28u, fr3);
    r2 = rd32(sp + 0x20u);
    r2 = r2 + r3;
    wr32(sp + 0x3cu, r2);
    wr32(sp + 0x38u, r1);

    /* 8c047f9c..8c047fe4: outer loop head */
L_8c047f9c:
    r8 = 0xffffe700u;
    r3 = 1u;
    wr32(sp + 0x40u, r3);
    r3 = 0x8c0a5a64u;
    fr4 = rdf32(sp + 0x00u);
    fr6 = 0.0f;
    fr5 = 0.0f;
    r4 = rd32(r3);
    init_args(&a, sp, r4, r5, r6, r7, fr4, fr5, fr6, param_fr7, param_fr8);
    tc_call(0x8c052568u, &a);
    r4 = 0x8c0d8428u;
    fr3 = rdf32(sp + 0x08u);
    wrf32(sp + 0x0cu, fr3);
    fr3 = rdf32(sp + 0x34u);
    wrf32(sp + 0x04u, fr3);
    r6 = rd32(sp + 0x20u);
    r5 = rd32(sp + 0x1cu);
    init_args(&a, sp, r4, r5, r6, r7, fr4, fr5, fr6, param_fr7, param_fr8);
    r0 = tc_call(0x8c04efa8u, &a);
    r13 = 0x8c0d8428u;
    r2 = rd32(sp + 0x3cu);
    r11 = r12;
    wr8(r2, (u8)r12);
    r3 = rd32(sp + 0x38u);
    fr3 = rdf32(sp + 0x08u);
    wrf32(r3, fr3);
    r3 = ld8s(r13);
    t = (r3 == 0u);
    r9 = r12;
    if (!t) goto L_8c047fe8;
    goto L_8c048284;

    /* 8c047fe8..8c048000 */
L_8c047fe8:
    r3 = r11 << 2;
    r2 = r11;
    r3 = r3 + r2;
    r6 = sp;
    r3 = r3 << 2;
    wr32(0x8c0d64dcu + r3, r13);
    r6 = r6 + 0x44u;
    r3 = ld8s(r13);
    t = (r3 == 0u);
    r4 = r12;
    if (t) goto L_8c04806c;

    /* 8c048002..8c04800e */
L_8c048002:
    r3 = rd8(r13);
    r2 = 0x20u;
    t = (r3 > r2);
    if (t) goto L_8c048058;
    goto L_8c048014;

    /* 8c048010..8c048012 */
L_8c048010:
    wr8(r13, (u8)r12);
    r13 = r13 + 1u;

    /* 8c048014..8c048024 */
L_8c048014:
    r5 = ld8s(r13);
    r2 = 0x20u;
    r3 = r5 & 0xffu;
    t = (r3 > r2);
    if (t) goto L_8c04806c;
    r1 = r5 & 0xffu;
    t = (r1 == 0u);
    if (!t) goto L_8c048010;
    goto L_8c04806c;

    /* 8c048058..8c048064 */
L_8c048058:
    r3 = ld8s(r13);
    r13 = r13 + 1u;
    r2 = 0x3fu;
    r4 = r4 + 1u;
    t = ((s32)r4 >= (s32)r2);
    wr8(r6, (u8)r3);
    r6 = r6 + 1u;
    if (t) goto L_8c04806c;
    /* 8c048066..8c048068 */
    r3 = ld8s(r13);
    t = (r3 == 0u);
    if (!t) goto L_8c048002;

    /* 8c04806c..8c048074 */
L_8c04806c:
    t = (r4 == 0u);
    wr8(r6, (u8)r12);
    if (!t) goto L_8c048076;
    goto L_8c04827a;

    /* 8c048076..8c0480a8 */
L_8c048076:
    fr2 = rdf32(sp + 0x00u);
    fr3 = rdf32(0x8c048124u);
    r4 = rd32(sp + 0x30u);
    fr2 = fr2 * fr3;
    r3 = 0xa7u;
    r4 = ld8s(r4);
    r10 = r4 & 0xffu;
    wrf32(sp + 0x14u, fr2);
    fr0 = rdf32(sp + 0x00u);
    fr1 = rdf32(0x8c048128u);
    fr0 = fr0 * fr1;
    t = (r10 == r3);
    wrf32(sp + 0x18u, fr0);
    if (t) goto L_8c0480ae;
    r1 = 0xb5u;
    t = (r10 == r1);
    if (t) goto L_8c0480ae;
    t = (r10 == 0x40u);
    if (t) goto L_8c0480ae;
    r2 = 0xa4u;
    t = (r10 == r2);
    if (!t) goto L_8c048130;

    /* 8c0480ae..8c0480bc */
L_8c0480ae:
    r3 = 0x8c0d8424u;
    r2 = 1u;
    r1 = 0xb5u;
    r8 = 0xffffe700u;
    t = (r10 == r1);
    wr32(r3, r2);
    if (!t) goto L_8c0480c0;
    r8 = 0xffffffffu;
    goto L_8c0480ca;

    /* 8c0480c0..8c0480c8 */
L_8c0480c0:
    t = (r10 == 0x40u);
    if (!t) goto L_8c0480ca;
    r8 = 0xffffc833u;

    /* 8c0480ca..8c0480d4 */
L_8c0480ca:
    r3 = rd32(sp + 0x2cu);
    r2 = ld8s(r3);
    t = (r2 == 0u);
    if (t) goto L_8c0480d6;
    goto L_8c04827a;

    /* 8c0480d6..8c0480f8 */
L_8c0480d6:
    r2 = 0xa4u;
    t = (r10 == r2);
    r9 = r11;
    if (!t) goto L_8c0480fa;
    r3 = 0x8c0d8424u;
    fr3 = rdf32(sp + 0x28u);
    wrf32(sp + 0x0cu, fr3);
    fr3 = rdf32(sp + 0x14u);
    fr2 = rdf32(sp + 0x04u);
    fr2 = fr2 + fr3;
    wrf32(sp + 0x04u, fr2);
    wr32(r3, r12);
    goto L_8c04827a;

    /* 8c0480fa..8c048108 */
L_8c0480fa:
    fr3 = rdf32(sp + 0x08u);
    t = (r11 == 0u);
    wrf32(sp + 0x0cu, fr3);
    if (!t) goto L_8c04810a;
    goto L_8c04827a;

    /* 8c04810a..8c048118 */
L_8c04810a:
    fr3 = rdf32(sp + 0x18u);
    fr2 = rdf32(sp + 0x04u);
    fr2 = fr2 + fr3;
    wrf32(sp + 0x04u, fr2);
    goto L_8c04827a;

    /* 8c048130..8c048146 */
L_8c048130:
    r4 = sp + 0x44u;
    init_args(&a, sp, r4, r5, r6, r7, fr4, fr5, fr6, param_fr7, param_fr8);
    fr0 = tc_callf(0x8c052e5a, &a);
    fr4 = fr0;
    fr3 = rdf32(sp + 0x0cu);
    fr2 = rdf32(sp + 0x10u);
    fr3 = fr3 + fr4;
    r6 = 0x8c0d64d4u;
    t = (fr3 > fr2);
    if (!t) goto L_8c04823e;

    /* 8c04814a..8c04815a */
    fr3 = rdf32(sp + 0x04u);
    fr1 = rdf32(sp + 0x18u);
    fr0 = rdf32(sp + 0x24u);
    fr1 = fr1 + fr3;
    t = (fr1 > fr0);
    if (t) goto L_8c048174;

    /* 8c04815c..8c048172 */
    r2 = r9 << 2;
    r3 = r9;
    r2 = r2 + r3;
    r2 = r2 << 2;
    fr3 = rdf32(0x8c0d64d4u + r2);
    fr2 = rdf32(sp + 0x10u);
    fr2 = fr2 - fr3;
    t = (fr4 > fr2);
    if (!t) goto L_8c048188;

    /* 8c048174..8c048186 */
L_8c048174:
    fr2 = rdf32(sp + 0x00u);
    fr3 = rdf32(0x8c0481e4u);
    fr1 = rdf32(sp + 0x00u);
    fr2 = fr2 * fr3;
    fr1 = fr1 - fr2;
    wrf32(sp + 0x00u, fr1);
    wr32(sp + 0x40u, r12);
    goto L_8c048284;

    /* 8c048188..8c04818e */
L_8c048188:
    r3 = 0x8c0d8424u;
    r2 = rd32(r3);
    t = (r2 == 0u);
    if (t) goto L_8c048226;

    /* 8c048190..8c0481a2 */
    r5 = r9;
    r2 = r9;
    r5 = r5 << 2;
    r4 = r9;
    r5 = r5 + r2;
    t = ((s32)r4 >= (s32)r11);
    r5 = r5 << 2;
    fr6 = 0.0f;
    r5 = r5 + r6;
    if (t) goto L_8c0481b2;

    /* 8c0481a4..8c0481b0 */
L_8c0481a4:
    fr3 = rdf32(r5 + 0x0cu);
    r4 = r4 + 1u;
    t = ((s32)r4 >= (s32)r11);
    fr6 = fr6 + fr3;
    r5 = r5 + 0x14u;
    if (!t) goto L_8c0481a4;

    /* 8c0481b2..8c0481b8 */
L_8c0481b2:
    r4 = r11;
    r4 = r4 - r9;
    r4 = r4 - 1u;
    t = (r4 == 0u);
    if (t) goto L_8c0481ec;

    /* 8c0481ba..8c0481d8 */
    r2 = r9 << 2;
    r3 = r9;
    r2 = r2 + r3;
    r2 = r2 << 2;
    fpul = r4;
    r2 = r2 + r6;
    fr2 = rdf32(sp + 0x10u);
    fr3 = rdf32(r2);
    fr2 = fr2 - fr3;
    fr3 = (f32)(s32)fpul;
    fr2 = fr2 - fr6;
    fr5 = fr2;
    fr5 = fr5 / fr3;
    goto L_8c0481ee;

    /* 8c0481ec */
L_8c0481ec:
    fr5 = 0.0f;

    /* 8c0481ee..8c048208 */
L_8c0481ee:
    r4 = r9 + 1u;
    r5 = r4 - 1u;
    r3 = r5;
    r5 = r5 << 2;
    r7 = r4;
    r5 = r5 + r3;
    r3 = r4;
    r7 = r7 << 2;
    r7 = r7 + r3;
    t = ((s32)r4 >= (s32)r11);
    r5 = r5 << 2;
    r7 = r7 << 2;
    r5 = r5 + r6;
    r7 = r7 + r6;
    if (t) goto L_8c048226;

    /* 8c048210..8c048224 */
L_8c048210:
    fr2 = rdf32(r5);
    fr3 = rdf32(r5 + 0x0cu);
    r4 = r4 + 1u;
    t = ((s32)r4 >= (s32)r11);
    r5 = r5 + 0x14u;
    fr2 = fr2 + fr3;
    fr2 = fr2 + fr5;
    wrf32(r7, fr2);
    r7 = r7 + 0x14u;
    if (!t) goto L_8c048210;

    /* 8c048226..8c04823c */
L_8c048226:
    r9 = r11;
    fr3 = rdf32(sp + 0x08u);
    wrf32(sp + 0x0cu, fr3);
    fr3 = rdf32(sp + 0x14u);
    fr2 = rdf32(sp + 0x04u);
    fr2 = fr2 + fr3;
    wrf32(sp + 0x04u, fr2);

    /* 8c04823e..8c048278 */
L_8c04823e:
    r4 = r11 << 2;
    r3 = r11;
    r2 = 0x8c0d64d4u;
    fr3 = rdf32(sp + 0x0cu);
    r4 = r4 + r3;
    r4 = r4 << 2;
    r4 = r4 + r2;
    wrf32(r4, fr3);
    fr3 = rdf32(sp + 0x04u);
    r11 = r11 + 1u;
    wrf32(r4 + 0x04u, fr3);
    wrf32(r4 + 0x0cu, fr4);
    wr32(r4 + 0x10u, r8);
    fr3 = rdf32(sp + 0x0cu);
    fr3 = fr3 + fr4;
    wrf32(sp + 0x0cu, fr3);
    fr0 = rdf32(0x8c0482b4u);
    fr2 = rdf32(sp + 0x00u);
    fr1 = fr3;
    fr1 = fr0 * fr2 + fr1;
    wrf32(sp + 0x0cu, fr1);

    /* 8c04827a..8c048282 */
L_8c04827a:
    r3 = ld8s(r13);
    t = (r3 == 0u);
    if (t) goto L_8c048284;
    goto L_8c047fe8;

    /* 8c048284..8c04828e */
L_8c048284:
    r3 = rd32(sp + 0x40u);
    t = (r3 == 0u);
    if (!t) goto L_8c048290;
    goto L_8c047f9c;

    /* 8c048290..8c0482ac */
L_8c048290:
    r2 = 0x8c0a7310u;
    r3 = 0x8c0a730cu;
    wr32(r3, r11);
    fr3 = rdf32(sp + 0x00u);
    wrf32(r2, fr3);
    return;
}
