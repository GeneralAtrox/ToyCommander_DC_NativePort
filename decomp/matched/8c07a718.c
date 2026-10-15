#include "tc_rt.h"

static void prep(TcArgs *a, u32 r4, u32 r5, u32 r6, u32 r7, f32 f4, f32 f5)
{
    a->r[0] = r4;
    a->r[1] = r5;
    a->r[2] = r6;
    a->r[3] = r7;
    a->fr[0] = f4;
    a->fr[1] = f5;
    a->s[0] = 0u;
    a->s[1] = 0u;
    a->s[2] = 0u;
    a->s[3] = 0u;
    a->s[4] = 0u;
    a->s[5] = 0u;
    a->s[6] = 0u;
    a->s[7] = 0u;
}

u32 fn_8c07a718(u32 param_1, s32 param_2, s32 param_3, u32 param_4, u32 param_5, u32 param_6, s32 param_7)
{
    u32 r0 = 0u;
    u32 r1 = 0u;
    u32 r2 = 0u;
    u32 r3 = 0u;
    u32 r4 = param_1;
    u32 r5 = (u32)param_2;
    u32 r6 = (u32)param_3;
    u32 r7 = param_4;
    u32 r8 = 0u;
    u32 r9 = 0u;
    u32 r10 = 0u;
    u32 r11 = 0u;
    u32 r12 = 0u;
    u32 r13 = 0u;
    u32 sp = 0u;
    u32 p5 = param_5;
    u32 p6 = param_6;
    u32 p7 = (u32)param_7;
    int t = 0;
    f32 fr2 = 0.0f;
    f32 fr3 = 0.0f;
    f32 fr4 = 0.0f;
    f32 fr5 = 0.0f;
    TcArgs a = {{0u, 0u, 0u, 0u},
                {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
                {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u},
                {0u, 0u, 0u, 0u}};

    /* prologue: frame at r15 = 0x8cffe000 - 60 */
    sp = 0x8cffe000u - 60u;
    r11 = 0u;
    r12 = 1u;
    r2 = 0x8c0fce00u;
    r1 = 0x8c1128ccu;
    r10 = r7;
    r8 = r5;
    wr32(sp + 0x14u, r6);
    r13 = r4;
    r3 = rd32(r2);
    r9 = p5;
    wr32(sp + 0x10u, r3);
    r3 = r2;
    r2 = 0x40u;
    wr32(sp + 0x18u, r11);
    t = ((r10 & r2) == 0u);
    wr32(r3, r12);
    wr32(r1, r12);
    if (t) goto L81e;

    /* 0x8c07a74c */
    r3 = r9;
    t = (r3 == 0u);
    wr32(sp + 0x8u, r9);
    if (t) goto L81a;
    r3 = rd32(sp + 0x8u);
    r2 = (u32)(s32)(s8)rd8(r3);
    t = (r2 == 0u);
    if (t) goto L81a;

    /* 0x8c07a75c */
    r3 = 0x8c068320u;
    r9 = r12;
    r4 = rd32(sp + 0x8u);
    prep(&a, r4, r5, r6, r7, fr4, fr5);
    r0 = tc_call(r3, &a);
    r2 = 0x8c1128b8u;
    wr32(sp + 0xcu, r0);
    r3 = rd32(r2);
    r1 = r3;
    t = (r1 == 0u);
    wr32(sp + 0x4u, r3);
    if (t) goto L7f2;

    /* 0x8c07a772 loop head */
L772:
    r3 = 0x8c0770deu;
    r5 = 0x70000001u;
    r4 = rd32(sp + 0x4u);
    prep(&a, r4, r5, r6, r7, fr4, fr5);
    r0 = tc_call(0x8c0770deu, &a);
    t = (r0 == 0u);
    wr32(sp + 0u, r0);
    if (t) goto L7e6;

    /* 0x8c07a780 */
    r4 = rd32(sp + 0u);
    r3 = 0x8c04f804u;
    r6 = rd32(sp + 0xcu);
    r5 = rd32(sp + 0x8u);
    r4 = rd32(r4 + 0x20u);
    prep(&a, r4, r5, r6, r7, fr4, fr5);
    r0 = tc_call(0x8c04f804u, &a);
    t = (r0 == 0u);
    if (!t) goto L7e6;

    /* 0x8c07a790 */
    r3 = rd32(sp + 0u);
    r2 = rd32(sp + 0xcu);
    r1 = rd32(r3 + 0x20u);
    r1 = r1 + r2;
    wr32(sp + 0u, r1);
    r0 = (u32)(s32)(s8)rd8(r1);
    t = (r0 == 0x20u);
    if (!t) goto L7dc;

    /* 0x8c07a7a0 */
    r0 = (u32)(s32)(s8)rd8(r1 + 1u);
    t = (r0 == 0x28u);
    if (!t) goto L7dc;

    /* 0x8c07a7a6 */
    r3 = 0x8c068030u;
    r4 = rd32(sp + 0u);
    r4 = r4 + 2u;
    prep(&a, r4, r5, r6, r7, fr4, fr5);
    r0 = tc_call(0x8c068030u, &a);
    r4 = r0;
    t = ((s32)r4 > (s32)r9);
    if (!t) goto L7b6;
    r9 = r4;
L7b6:
    r9 = r9 + 1u;
    goto L7e6;

    /* 0x8c07a7dc */
L7dc:
    r2 = rd32(sp + 0u);
    r3 = (u32)(s32)(s8)rd8(r2);
    t = (r3 == 0u);
    if (!t) goto L7e6;
    r9 = r9 + 1u;

    /* 0x8c07a7e6 */
L7e6:
    r3 = rd32(sp + 0x4u);
    r2 = rd32(r3);
    r3 = r2;
    t = (r3 == 0u);
    wr32(sp + 0x4u, r2);
    if (!t) goto L772;

    /* 0x8c07a7f2 */
L7f2:
    t = ((s32)r9 > (s32)r12);
    if (!t) goto L81a;

    /* 0x8c07a7f6 */
    r3 = 0x8c04f0ccu;
    r4 = rd32(sp + 0xcu);
    r4 = r4 + 8u;
    prep(&a, r4, r5, r6, r7, fr4, fr5);
    r0 = tc_call(0x8c04f0ccu, &a);
    t = (r0 == 0u);
    wr32(sp + 0u, r0);
    if (t) goto L81a;

    /* 0x8c07a804 */
    sp = sp - 4u;
    wr32(sp, r9);
    r2 = rd32(sp + 0xcu);
    r3 = 0x8c0a27b8u;
    sp = sp - 4u;
    wr32(sp, r2);
    r2 = 0x8c06829cu;
    sp = sp - 4u;
    wr32(sp, r3);
    r4 = rd32(sp + 0xcu);
    prep(&a, r4, r5, r6, r7, fr4, fr5);
    a.s[0] = rd32(sp + 0u);
    a.s[1] = rd32(sp + 4u);
    a.s[2] = rd32(sp + 8u);
    r0 = tc_call(0x8c06829cu, &a);
    sp = sp + 0xcu;
    r3 = rd32(sp);
    wr32(sp + 0x8u, r3);

    /* 0x8c07a81a */
L81a:
    r4 = rd32(sp + 0x8u);
    r9 = r4;

    /* 0x8c07a81e */
L81e:
    r0 = 0x64u;
    fr4 = 1.0f;
    r2 = 0xffffffffu;
    fr5 = 1.0f;
    wr32(r13 + 0x8u, r2);
    wr32(r13 + r0, r11);
    wr32(r13 + 0x4u, r11);
    wr32(r13 + 0x24u, r8);
    r3 = rd32(sp + 0x14u);
    wr32(r13 + 0x28u, r3);
    r4 = r13;
    prep(&a, r4, r5, r6, r7, fr4, fr5);
    (void)tc_call(0x8c07a5e4u, &a);

    /* 0x8c07a836 */
    r0 = 0x40u;
    r4 = 0xdc8u;
    r3 = 0x8c04f0ccu;
    r2 = p6;
    r0 = 0x68u;
    wr32(r13 + r0, r2);
    prep(&a, r4, r5, r6, r7, fr4, fr5);
    r0 = tc_call(0x8c04f0ccu, &a);
    r2 = r0;
    t = (r2 == 0u);
    wr32(r13 + 0x20u, r0);
    if (!t) goto L850;
    goto Laaa0;

    /* 0x8c07a850 */
L850:
    r2 = 0x8c1128b8u;
    r5 = 0x8c0ad6b4u;
    wr32(r13, r11);
    r3 = rd32(r2);
    t = (r3 == 0u);
    if (!t) goto L86a;

    /* 0x8c07a85c */
    r1 = 0x8c0ad6b0u;
    r0 = 0x54u;
    r3 = 0x8c1128b8u;
    wr32(r3, r13);
    fr3 = rdf32(r1);
    wrf32(r13 + r0, fr3);
    goto L888;

    /* 0x8c07a86a */
L86a:
    r4 = rd32(r2);
    r3 = rd32(r4);
    t = (r3 == 0u);
    if (t) goto L87a;
L872:
    r4 = rd32(r4);
    r3 = rd32(r4);
    t = (r3 == 0u);
    if (!t) goto L872;

    /* 0x8c07a87a */
L87a:
    r0 = 0x58u;
    wr32(r4, r13);
    fr2 = rdf32(r4 + r0);
    r0 = 0x54u;
    fr3 = rdf32(r5);
    fr2 = fr2 + fr3;
    wrf32(r13 + r0, fr2);

    /* 0x8c07a888 */
L888:
    r0 = 0x54u;
    fr3 = rdf32(r5);
    fr2 = rdf32(r13 + r0);
    r0 = 0x58u;
    r3 = 0x8c1128bcu;
    fr2 = fr2 + fr3;
    r2 = 0x400u;
    t = ((r10 & r2) == 0u);
    wrf32(r13 + r0, fr2);
    r0 = 0x5cu;
    wr32(r3, r13);
    wr32(r13 + r0, r11);
    if (t) goto L8c8;
    r0 = 0x60u;
    wr32(r13 + r0, r11);
    goto L8ce;

    /* 0x8c07a8c8 */
L8c8:
    r0 = 0x60u;
    r2 = 4u;
    wr32(r13 + r0, r2);

    /* 0x8c07a8ce */
L8ce:
    r3 = 0x8c04f0ccu;
    r0 = 0x6cu;
    wr32(r13 + r0, r11);
    r4 = 8u;
    prep(&a, r4, r5, r6, r7, fr4, fr5);
    r0 = tc_call(0x8c04f0ccu, &a);
    r1 = 0x70u;
    r1 = r1 + r13;
    wr32(r1, r0);
    r0 = 0x70u;
    r3 = rd32(r13 + r0);
    t = (r3 == 0u);
    if (!t) goto L8ea;
    goto Laaa0;

    /* 0x8c07a8ea */
L8ea:
    r0 = 0x74u;
    wr32(r13 + r0, r11);
    r0 = 0x78u;
    wr32(r13 + r0, r11);
    r0 = 0x7cu;
    wr32(r13 + r0, r11);
    r3 = 0xffffffffu;
    r0 = 0x80u;
    wr32(r13 + r0, r11);
    r0 = 0x84u;
    wr32(r13 + r0, r11);
    r0 = 0x88u;
    wr32(r13 + 0x10u, r3);
    r3 = 0x00020100u;
    t = ((r10 & r3) == 0u);
    wr32(r13 + r0, r11);
    if (t) goto L910;
    r1 = 0x200u;
    r10 = r10 | r1;

    /* 0x8c07a910 */
L910:
    r3 = 2u;
    r3 = r3 & r10;
    t = (r3 == 0u);
    wr32(sp + 0x8u, r3);
    if (t) goto L940;

    /* 0x8c07a91a */
    r0 = 0x40u;
    r5 = 0x70000000u;
    r1 = p6;
    r0 = 0x48u;
    r7 = 0u;
    r3 = 0x8c07989cu;
    sp = sp - 4u;
    wr32(sp, r1);
    r6 = r7;
    r2 = p7;
    r1 = 0x8c0a2798u;
    sp = sp - 4u;
    wr32(sp, r2);
    r2 = 0x10800000u;
    sp = sp - 4u;
    wr32(sp, r1);
    sp = sp - 4u;
    wr32(sp, r2);
    sp = sp - 4u;
    wr32(sp, r12);
    sp = sp - 4u;
    wr32(sp, r12);
    r4 = r13;
    prep(&a, r4, r5, r6, r7, fr4, fr5);
    a.s[0] = rd32(sp + 0u);
    a.s[1] = rd32(sp + 4u);
    a.s[2] = rd32(sp + 8u);
    a.s[3] = rd32(sp + 12u);
    a.s[4] = rd32(sp + 16u);
    a.s[5] = rd32(sp + 20u);
    (void)tc_call(0x8c07989cu, &a);
    sp = sp + 0x18u;

    /* 0x8c07a940 */
L940:
    r2 = 0x100u;
    t = ((r10 & r2) == 0u);
    if (t) goto L97c;

    /* 0x8c07a946 */
    r3 = 0x00061200u;
    r6 = r8;
    r1 = 0x8c0affb4u;
    r6 = r6 - 1u;
    r2 = 0xff7b7bdbu;
    wr32(sp + 0xcu, r1);
    wr32(sp + 0x1cu, r3);
    r3 = 0xffffff57u;
    wr32(sp + 0u, r12);
    wr32(sp + 0x4u, r12);
    r7 = rd32(sp + 0x14u);
    sp = sp - 4u;
    wr32(sp, r3);
    sp = sp - 4u;
    wr32(sp, r2);
    r7 = r7 - 1u;
    r1 = rd32(sp + 0x14u);
    r5 = 0x70000005u;
    sp = sp - 4u;
    wr32(sp, r1);
    r1 = rd32(sp + 0x28u);
    sp = sp - 4u;
    wr32(sp, r1);
    r1 = rd32(sp + 0x10u);
    sp = sp - 4u;
    wr32(sp, r1);
    r1 = rd32(sp + 0x18u);
    sp = sp - 4u;
    wr32(sp, r1);
    r4 = r13;
    prep(&a, r4, r5, r6, r7, fr4, fr5);
    a.s[0] = rd32(sp + 0u);
    a.s[1] = rd32(sp + 4u);
    a.s[2] = rd32(sp + 8u);
    a.s[3] = rd32(sp + 12u);
    a.s[4] = rd32(sp + 16u);
    a.s[5] = rd32(sp + 20u);
    (void)tc_call(0x8c07989cu, &a);
    sp = sp + 0x18u;

    /* 0x8c07a97c */
L97c:
    r3 = 0x200u;
    r3 = r3 & r10;
    t = (r3 == 0u);
    wr32(sp + 0x4u, r3);
    if (t) goto L988;
    r8 = r8 - 1u;

    /* 0x8c07a988 */
L988:
    r3 = 0x80u;
    r2 = 0x40u;
    t = ((r10 & r2) == 0u);
    r3 = r3 & r10;
    wr32(sp + 0u, r3);
    if (t) goto Laa18;

    /* 0x8c07a994 */
    r0 = 1u;
    t = ((s32)r8 > (s32)r0);
    if (!t) goto Laa18;

    /* 0x8c07a99a */
    r3 = rd32(sp + 0x8u);
    t = (r3 == 0u);
    if (t) goto L9a4;
    r8 = r8 - 1u;
    wr32(sp + 0x18u, r12);

    /* 0x8c07a9a4 */
L9a4:
    r3 = rd32(sp + 0u);
    t = (r3 == 0u);
    if (t) goto L9ac;
    r8 = r8 - 1u;

    /* 0x8c07a9ac */
L9ac:
    r0 = 0x44u;
    r3 = 0xffcfcf27u;
    r2 = p7;
    t = (r2 == r3);
    if (!t) goto L9f4;

    /* 0x8c07a9b6 */
    r2 = 0xff000000u;
    sp = sp - 4u;
    wr32(sp, r2);
    goto L9fa;

    /* 0x8c07a9f4 */
L9f4:
    r0 = 0x40u;
    r1 = p6;
    sp = sp - 4u;
    wr32(sp, r1);

    /* 0x8c07a9fa */
L9fa:
    r0 = 0x48u;
    r3 = 0x20020240u;
    r2 = p7;
    r7 = 0u;
    r5 = 0x70000001u;
    sp = sp - 4u;
    wr32(sp, r2);
    sp = sp - 4u;
    wr32(sp, r9);
    sp = sp - 4u;
    wr32(sp, r3);
    sp = sp - 4u;
    wr32(sp, r12);
    sp = sp - 4u;
    wr32(sp, r8);
    r6 = rd32(sp + 0x30u);
    r4 = r13;
    prep(&a, r4, r5, r6, r7, fr4, fr5);
    a.s[0] = rd32(sp + 0u);
    a.s[1] = rd32(sp + 4u);
    a.s[2] = rd32(sp + 8u);
    a.s[3] = rd32(sp + 12u);
    a.s[4] = rd32(sp + 16u);
    a.s[5] = rd32(sp + 20u);
    (void)tc_call(0x8c07989cu, &a);
    sp = sp + 0x18u;

    /* 0x8c07aa18 */
Laa18:
    r3 = rd32(sp + 0x4u);
    t = (r3 == 0u);
    if (t) goto Laa46;

    /* 0x8c07aa1e */
    r0 = 0x40u;
    r5 = 0x70000006u;
    r3 = p6;
    r0 = 0x48u;
    r1 = 0x8c07989cu;
    r7 = 0u;
    sp = sp - 4u;
    wr32(sp, r3);
    r2 = p7;
    r3 = 0x8c0a2798u;
    sp = sp - 4u;
    wr32(sp, r2);
    r2 = 0x04000010u;
    sp = sp - 4u;
    wr32(sp, r3);
    sp = sp - 4u;
    wr32(sp, r2);
    sp = sp - 4u;
    wr32(sp, r12);
    sp = sp - 4u;
    wr32(sp, r12);
    r6 = rd32(sp + 0x30u);
    r6 = r6 + r8;
    r4 = r13;
    prep(&a, r4, r5, r6, r7, fr4, fr5);
    a.s[0] = rd32(sp + 0u);
    a.s[1] = rd32(sp + 4u);
    a.s[2] = rd32(sp + 8u);
    a.s[3] = rd32(sp + 12u);
    a.s[4] = rd32(sp + 16u);
    a.s[5] = rd32(sp + 20u);
    (void)tc_call(0x8c07989cu, &a);
    sp = sp + 0x18u;

    /* 0x8c07aa46 */
Laa46:
    r3 = rd32(sp + 0u);
    t = (r3 == 0u);
    if (t) goto Laa74;

    /* 0x8c07aa4c */
    r0 = 0x40u;
    r5 = 0x70000003u;
    r3 = p6;
    r0 = 0x48u;
    r1 = 0x8c07989cu;
    r7 = 0u;
    sp = sp - 4u;
    wr32(sp, r3);
    r2 = p7;
    r3 = 0x8c0afda0u;
    sp = sp - 4u;
    wr32(sp, r2);
    r2 = 0x00040000u;
    sp = sp - 4u;
    wr32(sp, r3);
    sp = sp - 4u;
    wr32(sp, r2);
    sp = sp - 4u;
    wr32(sp, r12);
    sp = sp - 4u;
    wr32(sp, r12);
    r6 = rd32(r13 + 0x24u);
    r6 = r6 - 1u;
    r4 = r13;
    prep(&a, r4, r5, r6, r7, fr4, fr5);
    a.s[0] = rd32(sp + 0u);
    a.s[1] = rd32(sp + 4u);
    a.s[2] = rd32(sp + 8u);
    a.s[3] = rd32(sp + 12u);
    a.s[4] = rd32(sp + 16u);
    a.s[5] = rd32(sp + 20u);
    (void)tc_call(0x8c07989cu, &a);
    sp = sp + 0x18u;

    /* 0x8c07aa74 */
Laa74:
    r3 = 0xffffbfffu;
    r0 = 0x5cu;
    r3 = r3 & r10;
    wr32(r13 + r0, r3);
    wr32(r13 + 0x2cu, r12);
    wr32(r13 + 0x30u, r12);
    r3 = rd32(r13 + 0x24u);
    wr32(r13 + 0x34u, r3);
    r2 = rd32(r13 + 0x28u);
    wr32(r13 + 0x38u, r2);
    r13 = 0x8c1129e4u;
    r3 = rd32(r13);
    t = (r3 == 0u);
    if (!t) goto Laaaa;

    /* 0x8c07aa90 */
    r3 = 0x8c04f0ccu;
    r4 = 2000u;
    prep(&a, r4, r5, r6, r7, fr4, fr5);
    r0 = tc_call(0x8c04f0ccu, &a);
    r2 = r0;
    t = (r2 == 0u);
    wr32(r13, r0);
    if (!t) goto Laaaa;

    /* 0x8c07aaa0 */
Laaa0:
    r2 = 0x8c0fce00u;
    r3 = rd32(sp + 0x10u);
    wr32(r2, r3);
    r0 = 0u;
    goto Lab58;

    /* 0x8c07aaaa */
Laaaa:
    r3 = 0x00020000u;
    t = ((r10 & r3) == 0u);
    if (t) goto Lab3e;

    /* 0x8c07aab0 */
    r4 = 0x8c1128f8u;
    r13 = r11;
    r11 = 0u;
    r9 = r4;
    r10 = r4;
    r8 = 3u;
    goto Lab3a;

    /* 0x8c07aafc */
Lafc:
    r3 = 0x38u;
    r0 = 0x8c11291cu;
    r3 = r3 * r13;
    r2 = rd32(r0 + r3);
    t = (r2 == 0u);
    if (!t) goto Lab32;

    /* 0x8c07ab0a */
    r0 = 0x8c1129a0u;
    r2 = r13 << 2;
    r3 = rd32(r0 + r2);
    t = (r3 == 0u);
    if (!t) goto Lab32;

    /* 0x8c07ab16 */
    wr32(r0 + r11, r12);
    r5 = r9;
    r0 = 0x8c0ad6c4u;
    r3 = 0x8c054c50u;
    r4 = rd32(r0 + r11);
    prep(&a, r4, r5, r6, r7, fr4, fr5);
    r0 = tc_call(0x8c054c50u, &a);
    t = (r0 == 0u);
    if (t) goto Lab32;

    /* 0x8c07ab26 */
    r2 = 0x8c054d26u;
    r5 = 3u;
    fr4 = 0.0f;
    fr5 = 0.0f;
    r4 = r10;
    prep(&a, r4, r5, r6, r7, fr4, fr5);
    (void)tc_call(0x8c054d26u, &a);

    /* 0x8c07ab32 */
Lab32:
    r9 = r9 + 0x38u;
    r11 = r11 + 4u;
    r13 = r13 + 1u;
    r10 = r10 + 0x38u;

    /* 0x8c07ab3a */
Lab3a:
    t = ((s32)r13 >= (s32)r8);
    if (!t) goto Lafc;

    /* 0x8c07ab3e */
Lab3e:
    r3 = 0x8c1129d0u;
    r2 = rd32(r3);
    t = (r2 == 0u);
    if (!t) goto Lab50;

    /* 0x8c07ab46 */
    r2 = 0x8c054c50u;
    r4 = 0x8c0a89e8u;
    r5 = 0x8c1129acu;
    prep(&a, r4, r5, r6, r7, fr4, fr5);
    (void)tc_call(0x8c054c50u, &a);

    /* 0x8c07ab50 */
Lab50:
    r2 = 0x8c0fce00u;
    r0 = 1u;
    r3 = rd32(sp + 0x10u);
    wr32(r2, r3);

    /* 0x8c07ab58 */
Lab58:
    return r0;
}
