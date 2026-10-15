#include "tc_rt.h"

/* Bit pattern of a float, as the original stores it with fmov. */
static u32 f32_bits(f32 x)
{
    union {
        f32 f;
        u32 u;
    } v;
    v.f = x;
    return v.u;
}

void fn_8c03ded8(s32 param_2, s32 param_3, s32 param_4, s32 param_5, s32 param_6)
{
    /* SH-4 registers used by the body. The frame's stack slots are kept in
       sp0 (@r15), sp4 (@(4,r15)), sp8 (@(8,r15)) and sp12 (@(0xc,r15)); frame is
       r15 after the prologue. The callees' pushes are not stored: their words
       are passed in args.s at each call. */
    u32 frame = 0x8cffe000u - 0x2cu;
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0;
    u32 r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0;
    u32 sp0 = 0, sp4 = 0, sp12 = 0, st_r2 = 0;
    f32 sp8 = 0.0f;
    s32 fpul = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f;
    f32 fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f;
    int t = 0;
    TcArgs args = {0};

    r4 = (u32)param_2;
    r5 = (u32)param_3;
    r6 = (u32)param_4;
    r7 = (u32)param_5;
    /* sp4 is stored only on the r5 != 1 path (8c03e09c); otherwise it keeps the frame word */
    sp4 = rd32(frame + 4u);

    /* 8c03dee8 .. 8c03df1e */
    r1 = 0x8c0fc430u;
    fr5 = rdf32(0x8c03dff8u);
    r0 = 0x8c03dffcu;
    fr3 = rdf32(r0);
    r0 = 8;
    sp8 = fr3;
    r2 = 0x2328u;   /* 8c03defc: #9000 */
    sp12 = r2;      /* 8c03df00: stored at @(0xc,r15) */
    r12 = 0;
    r11 = r12;
    r13 = 620u * r4;
    fr3 = rdf32(r1);
    r1 = 2;
    t = ((s32)r5 >= (s32)r1);
    fpul = sh4_ftrc(fr3);
    r2 = 0x8c0fc434u;
    r3 = 0x8c0d5904u;
    fr3 = rdf32(r2);
    r0 = 0x8c0a5e6cu;
    r8 = (u32)fpul;
    fpul = sh4_ftrc(fr3);
    r13 = r13 + r3;
    r3 = rd32(r0);
    sp0 = r3;
    r9 = (u32)fpul;
    if (!t) goto L_df44;

    /* 8c03df22 */
    r0 = r5;
    t = (r0 == 2);
    if (!t) goto L_df30;
    r3 = (u32)param_6;
    t = (r3 == 0);
    if (!t) goto L_df38;
L_df30:
    r2 = 2;
    r8 = (u32)((s32)r8 >> 1);
    t = ((s32)r5 > (s32)r2);
    if (!t) goto L_df44;
L_df38:
    r2 = sp0;
    r9 = (u32)((s32)r9 >> 1);
    t = ((s32)r2 > 0);
    r11 = r12;
    if (t) goto L_df44;
    sp0 = r12;
L_df44:
    wr32(r13 + 0x6c, r8);
    wr32(r13 + 0x70, r9);
    r0 = r5;
    t = (r0 == 2);
    if (!t) goto L_df66;
    t = (r6 == r4);
    if (!t) goto L_df5c;
    r4 = r12;
    goto L_df62;
L_df5c:
    t = (r7 == r4);
    if (!t) goto L_df62;
    r4 = 1;
L_df62:
    r3 = (u32)param_6;
    t = (r3 == 0);
L_df66:
    r2 = sp0;
    r10 = 0x8c0a5e74u;
    fpul = (s32)r2;
    r7 = 0x8c0a5e70u;
    r6 = 0x8c0a5e68u;
    fr3 = (f32)fpul;
    r0 = r5;
    t = (r0 == 1);
    fr6 = fr3;
    if (t) goto L_df80;
    goto L_e08c;

L_df80:
    /* 8c03df80: r5 == 1 */
    r2 = 0x8c0a72fcu;
    r0 = 0x64;
    wr32(r13 + r0, r12);
    r0 = 0x68;
    wr32(r13 + r0, r11);
    r3 = rd32(r2);
    t = ((s32)r3 > 0);
    if (!t) goto L_e02c;

    /* 8c03df90 */
    r0 = 0x64;
    r3 = rd32(r13 + r0);
    fr2 = rdf32(0x8c03e01cu);
    r0 = 0x74;
    fpul = (s32)r3;
    fr3 = (f32)fpul;
    fr3 = fr3 + fr2;
    wrf32(r13 + r0, fr3);
    r0 = 0x68;
    r3 = rd32(r13 + r0);
    fr1 = rdf32(0x8c03e020u);
    r0 = 0x78;
    fpul = (s32)r3;
    fr3 = (f32)fpul;
    fr3 = fr3 + fr1;
    wrf32(r13 + r0, fr3);
    r0 = 0x64;
    r3 = rd32(r13 + r0);
    r0 = 0x6c;
    r1 = rd32(r13 + r0);
    r0 = 0x8c03e024u;
    fpul = (s32)r3;
    fr3 = (f32)fpul;
    fpul = (s32)r1;
    fr0 = (f32)fpul;
    fr3 = fr3 + fr0;
    fr0 = rdf32(r0);
    r0 = 0x7c;
    fr3 = fr3 + fr0;
    wrf32(r13 + r0, fr3);
    r0 = 0x68;
    r3 = rd32(r13 + r0);
    r0 = 0x70;
    r1 = rd32(r13 + r0);
    r0 = 0x8c03e028u;
    fpul = (s32)r3;
    fr3 = (f32)fpul;
    fpul = (s32)r1;
    fr2 = (f32)fpul;
    fr3 = fr3 + fr2;
    fr2 = rdf32(r0);
    r0 = 0x80;
    fr3 = fr3 + fr2;
    wrf32(r13 + r0, fr3);
    goto L_e408;

L_e02c:
    /* 8c03e02c: r5 == 1, [0x8c0a72fc] <= 0 */
    r0 = 0x64;
    r3 = rd32(r6);
    r1 = rd32(r13 + r0);
    r0 = 0x74;
    fpul = (s32)r1;
    fr3 = (f32)fpul;
    fpul = (s32)r3;
    fr2 = (f32)fpul;
    fr3 = fr3 + fr2;
    wrf32(r13 + r0, fr3);
    r0 = 0x68;
    r3 = rd32(r13 + r0);
    r0 = 0x78;
    fpul = (s32)r3;
    fr3 = (f32)fpul;
    fr3 = fr3 + fr6;
    wrf32(r13 + r0, fr3);
    r0 = 0x64;
    r3 = rd32(r13 + r0);
    r0 = 0x6c;
    r1 = rd32(r13 + r0);
    r0 = 0x7c;
    fpul = (s32)r3;
    r3 = rd32(r7);
    fr3 = (f32)fpul;
    fpul = (s32)r1;
    fr2 = (f32)fpul;
    fpul = (s32)r3;
    fr3 = fr3 + fr2;
    fr2 = (f32)fpul;
    fr3 = fr3 - fr2;
    wrf32(r13 + r0, fr3);
    r0 = 0x68;
    r2 = rd32(r13 + r0);
    r0 = 0x70;
    r1 = rd32(r13 + r0);
    r0 = r0 + 0x10;
    fpul = (s32)r2;
    r3 = rd32(r10);
    fr3 = (f32)fpul;
    fpul = (s32)r1;
    fr2 = (f32)fpul;
    fpul = (s32)r3;
    fr3 = fr3 + fr2;
    fr2 = (f32)fpul;
    fr3 = fr3 - fr2;
    wrf32(r13 + r0, fr3);
    goto L_e408;

L_e08c:
    /* 8c03e08c: r5 != 1 */
    fr7 = rdf32(0x8c03e1f0u);
    r0 = 0x8c03e1f4u;
    r9 = r9 + r11;
    fr4 = rdf32(r0);
    r3 = 2;
    r8 = r8 + 1;
    t = ((s32)r5 > (s32)r3);
    sp4 = r8;
    r9 = r9 + 1;
    sp0 = r9;
    if (t) goto L_e0a8;
    goto L_e25e;

L_e0a8:
    /* 8c03e0a8 */
    r0 = 0x6c;
    r1 = rd32(r13 + r0);
    r1 = r1 - 1;
    wr32(r13 + r0, r1);
    r0 = 0x70;
    r2 = rd32(r13 + r0);
    r2 = r2 - 1;
    wr32(r13 + r0, r2);
    r0 = r4;
    t = (r0 == 0);
    if (t) goto L_e0d4;
    t = (r0 == 1);
    if (t) goto L_e130;
    t = (r0 == 2);
    if (t) goto L_e18e;
    t = (r0 == 3);
    if (!t) goto L_e408;
    goto L_e1f8;

L_e0d4:
    /* 8c03e0d4: r4 == 0 */
    r0 = 0x64;
    wr32(r13 + r0, r12);
    r0 = 0x68;
    wr32(r13 + r0, r11);
    r0 = 0x64;
    r2 = rd32(r13 + r0);
    r0 = 0x74;
    r1 = rd32(r6);
    fpul = (s32)r2;
    fr3 = (f32)fpul;
    fpul = (s32)r1;
    fr2 = (f32)fpul;
    fr3 = fr3 + fr2;
    wrf32(r13 + r0, fr3);
    r0 = 0x68;
    r2 = rd32(r13 + r0);
    r0 = 0x78;
    fpul = (s32)r2;
    fr3 = (f32)fpul;
    fr3 = fr3 + fr6;
    fr3 = fr3 + fr4;
    wrf32(r13 + r0, fr3);
    r0 = 0x64;
    r2 = rd32(r13 + r0);
    r0 = 0x6c;
    r1 = rd32(r13 + r0);
    fpul = (s32)r2;
    fr3 = (f32)fpul;
    fpul = (s32)r1;
    fr2 = (f32)fpul;
    fr3 = fr3 + fr2;
    fr3 = fr3 + fr7;
    r0 = 0x7c;
    wrf32(r13 + r0, fr3);
    r0 = 0x68;
    r2 = rd32(r13 + r0);
    r0 = 0x70;
    r1 = rd32(r13 + r0);
    fpul = (s32)r2;
    fr3 = (f32)fpul;
    fpul = (s32)r1;
    fr2 = (f32)fpul;
    fr3 = fr3 + fr2;
    fr3 = fr3 + fr7;
    r0 = r0 + 0x10;
    wrf32(r13 + r0, fr3);
    goto L_e408;

L_e130:
    /* 8c03e130: r4 == 1 */
    r1 = sp4;
    r0 = 0x64;
    wr32(r13 + r0, r1);
    r0 = 0x68;
    wr32(r13 + r0, r11);
    r0 = 0x64;
    r2 = rd32(r13 + r0);
    r0 = 0x74;
    fpul = (s32)r2;
    fr3 = (f32)fpul;
    fr3 = fr3 + fr4;
    wrf32(r13 + r0, fr3);
    r0 = 0x68;
    r2 = rd32(r13 + r0);
    r0 = 0x78;
    fpul = (s32)r2;
    fr3 = (f32)fpul;
    fr3 = fr3 + fr6;
    fr3 = fr3 + fr4;
    wrf32(r13 + r0, fr3);
    r0 = 0x64;
    r2 = rd32(r13 + r0);
    r0 = 0x6c;
    r1 = rd32(r13 + r0);
    fpul = (s32)r2;
    r2 = rd32(r7);
    fr3 = (f32)fpul;
    fpul = (s32)r1;
    fr2 = (f32)fpul;
    fpul = (s32)r2;
    fr3 = fr3 + fr2;
    fr2 = (f32)fpul;
    fr3 = fr3 - fr2;
    r0 = 0x7c;
    wrf32(r13 + r0, fr3);
    r0 = 0x68;
    r2 = rd32(r13 + r0);
    r0 = 0x70;
    r1 = rd32(r13 + r0);
    fpul = (s32)r2;
    fr3 = (f32)fpul;
    fpul = (s32)r1;
    fr2 = (f32)fpul;
    fr3 = fr3 + fr2;
    fr3 = fr3 + fr7;
    r0 = r0 + 0x10;
    wrf32(r13 + r0, fr3);
    goto L_e408;

L_e18e:
    /* 8c03e18e: r4 == 2 */
    r0 = 0x64;
    wr32(r13 + r0, r12);
    r0 = 0x68;
    r2 = sp0;
    wr32(r13 + r0, r2);
    r0 = 0x64;
    r1 = rd32(r13 + r0);
    r0 = 0x74;
    r2 = rd32(r6);
    fpul = (s32)r1;
    fr3 = (f32)fpul;
    fpul = (s32)r2;
    fr2 = (f32)fpul;
    fr3 = fr3 + fr2;
    wrf32(r13 + r0, fr3);
    r0 = 0x68;
    r2 = rd32(r13 + r0);
    r0 = 0x78;
    fpul = (s32)r2;
    fr3 = (f32)fpul;
    fr3 = fr3 + fr4;
    wrf32(r13 + r0, fr3);
    r0 = 0x64;
    r2 = rd32(r13 + r0);
    r0 = 0x6c;
    r1 = rd32(r13 + r0);
    fpul = (s32)r2;
    fr3 = (f32)fpul;
    fpul = (s32)r1;
    fr2 = (f32)fpul;
    fr3 = fr3 + fr2;
    fr3 = fr3 + fr7;
    r0 = 0x7c;
    wrf32(r13 + r0, fr3);
    r0 = 0x68;
    r2 = rd32(r13 + r0);
    r0 = 0x70;
    r1 = rd32(r13 + r0);
    fpul = (s32)r2;
    r2 = rd32(r10);
    fr3 = (f32)fpul;
    fpul = (s32)r1;
    fr2 = (f32)fpul;
    fpul = (s32)r2;
    fr3 = fr3 + fr2;
    fr2 = (f32)fpul;
    fr3 = fr3 - fr2;
    r0 = r0 + 0x10;
    wrf32(r13 + r0, fr3);
    goto L_e408;

L_e1f8:
    /* 8c03e1f8: r4 == 3 */
    r1 = sp4;
    r0 = 0x64;
    wr32(r13 + r0, r1);
    r0 = 0x68;
    r2 = sp0;
    wr32(r13 + r0, r2);
    r0 = 0x64;
    r1 = rd32(r13 + r0);
    r0 = 0x74;
    fpul = (s32)r1;
    fr3 = (f32)fpul;
    fr3 = fr3 + fr4;
    wrf32(r13 + r0, fr3);
    r0 = 0x68;
    r2 = rd32(r13 + r0);
    r0 = 0x78;
    fpul = (s32)r2;
    fr3 = (f32)fpul;
    fr3 = fr3 + fr4;
    wrf32(r13 + r0, fr3);
    r0 = 0x64;
    r2 = rd32(r13 + r0);
    r0 = 0x6c;
    r1 = rd32(r13 + r0);
    fpul = (s32)r2;
    r2 = rd32(r7);
    fr3 = (f32)fpul;
    fpul = (s32)r1;
    fr2 = (f32)fpul;
    fpul = (s32)r2;
    fr3 = fr3 + fr2;
    fr2 = (f32)fpul;
    fr3 = fr3 - fr2;
    r0 = 0x7c;
    wrf32(r13 + r0, fr3);
    r0 = 0x68;
    r2 = rd32(r13 + r0);
    r0 = 0x70;
    r1 = rd32(r13 + r0);
    fpul = (s32)r2;
    r2 = rd32(r10);
    fr3 = (f32)fpul;
    fpul = (s32)r1;
    fr2 = (f32)fpul;
    fpul = (s32)r2;
    fr3 = fr3 + fr2;
    fr2 = (f32)fpul;
    fr3 = fr3 - fr2;
    r0 = 0x80;
    wrf32(r13 + r0, fr3);
    goto L_e408;

L_e25e:
    /* 8c03e25e */
    r2 = (u32)param_6;
    t = (r2 == 0);
    if (t) goto L_e33c;
    r0 = 0x70;
    r2 = rd32(r13 + r0);
    t = (r4 == 0);
    r2 = r2 - 1;
    wr32(r13 + r0, r2);
    if (!t) goto L_e2d0;

    /* 8c03e270: r4 == 0 */
    r0 = 0x64;
    wr32(r13 + r0, r12);
    r0 = 0x68;
    wr32(r13 + r0, r11);
    r0 = 0x64;
    r2 = rd32(r13 + r0);
    r0 = 0x74;
    r1 = rd32(r6);
    fpul = (s32)r2;
    fr3 = (f32)fpul;
    fpul = (s32)r1;
    fr2 = (f32)fpul;
    fr3 = fr3 + fr2;
    wrf32(r13 + r0, fr3);
    r0 = 0x68;
    r2 = rd32(r13 + r0);
    r0 = 0x78;
    fpul = (s32)r2;
    fr3 = (f32)fpul;
    fr3 = fr3 + fr6;
    fr3 = fr3 + fr4;
    wrf32(r13 + r0, fr3);
    r0 = 0x64;
    r2 = rd32(r13 + r0);
    r0 = 0x6c;
    r1 = rd32(r13 + r0);
    fpul = (s32)r2;
    r2 = rd32(r7);
    fr3 = (f32)fpul;
    fpul = (s32)r1;
    fr2 = (f32)fpul;
    fr3 = fr3 + fr2;
    fpul = (s32)r2;
    r0 = 0x7c;
    fr2 = (f32)fpul;
    fr3 = fr3 - fr2;
    wrf32(r13 + r0, fr3);
    r0 = 0x68;
    r2 = rd32(r13 + r0);
    r0 = 0x70;
    r1 = rd32(r13 + r0);
    fpul = (s32)r2;
    fr3 = (f32)fpul;
    fpul = (s32)r1;
    fr2 = (f32)fpul;
    fr3 = fr3 + fr2;
    fr3 = fr3 + fr7;
    goto L_e334;

L_e2d0:
    /* 8c03e2d0: r4 != 0 */
    r0 = 0x64;
    wr32(r13 + r0, r12);
    r0 = 0x68;
    r2 = sp0;
    wr32(r13 + r0, r2);
    r0 = 0x64;
    r1 = rd32(r13 + r0);
    r0 = 0x74;
    r2 = rd32(r6);
    fpul = (s32)r1;
    fr3 = (f32)fpul;
    fpul = (s32)r2;
    fr2 = (f32)fpul;
    fr3 = fr3 + fr2;
    wrf32(r13 + r0, fr3);
    r0 = 0x68;
    r2 = rd32(r13 + r0);
    r0 = 0x78;
    fpul = (s32)r2;
    fr3 = (f32)fpul;
    fr3 = fr3 + fr4;
    wrf32(r13 + r0, fr3);
    r0 = 0x64;
    r2 = rd32(r13 + r0);
    r0 = 0x6c;
    r1 = rd32(r13 + r0);
    fpul = (s32)r2;
    r2 = rd32(r7);
    fr3 = (f32)fpul;
    fpul = (s32)r1;
    fr2 = (f32)fpul;
    fr3 = fr3 + fr2;
    fpul = (s32)r2;
    r0 = 0x7c;
    fr2 = (f32)fpul;
    fr3 = fr3 - fr2;
    wrf32(r13 + r0, fr3);
    r0 = 0x68;
    r2 = rd32(r13 + r0);
    r0 = 0x70;
    r1 = rd32(r13 + r0);
    fpul = (s32)r2;
    r2 = rd32(r10);
    fr3 = (f32)fpul;
    fpul = (s32)r1;
    fr2 = (f32)fpul;
    fpul = (s32)r2;
    fr3 = fr3 + fr2;
    fr2 = (f32)fpul;
    fr3 = fr3 - fr2;

L_e334:
    r0 = r0 + 0x10;
    wrf32(r13 + r0, fr3);
    goto L_e408;

L_e33c:
    /* 8c03e33c: p6 == 0 */
    r0 = 0x6c;
    r2 = rd32(r13 + r0);
    t = (r4 == 0);
    r2 = r2 - 1;
    wr32(r13 + r0, r2);
    if (!t) goto L_e3a4;

    /* 8c03e348: r4 == 0 */
    r0 = 0x64;
    wr32(r13 + r0, r12);
    r0 = 0x68;
    wr32(r13 + r0, r11);
    r0 = 0x64;
    r2 = rd32(r13 + r0);
    r0 = 0x74;
    r1 = rd32(r6);
    fpul = (s32)r2;
    fr3 = (f32)fpul;
    fpul = (s32)r1;
    fr2 = (f32)fpul;
    fr3 = fr3 + fr2;
    wrf32(r13 + r0, fr3);
    r0 = 0x68;
    r2 = rd32(r13 + r0);
    r0 = 0x78;
    fpul = (s32)r2;
    fr3 = (f32)fpul;
    fr3 = fr3 + fr6;
    fr3 = fr3 + fr4;
    wrf32(r13 + r0, fr3);
    r0 = 0x64;
    r2 = rd32(r13 + r0);
    r0 = 0x6c;
    r1 = rd32(r13 + r0);
    fpul = (s32)r2;
    fr3 = (f32)fpul;
    fpul = (s32)r1;
    fr2 = (f32)fpul;
    fr3 = fr3 + fr2;
    fr3 = fr3 + fr7;
    r0 = 0x7c;
    wrf32(r13 + r0, fr3);
    r0 = 0x68;
    r2 = rd32(r13 + r0);
    r0 = 0x70;
    r1 = rd32(r13 + r0);
    fpul = (s32)r2;
    r2 = rd32(r10);
    fr3 = (f32)fpul;
    fpul = (s32)r1;
    fr2 = (f32)fpul;
    fpul = (s32)r2;
    fr3 = fr3 + fr2;
    goto L_e400;

L_e3a4:
    /* 8c03e3a4: r4 != 0 */
    r1 = sp4;
    r0 = 0x64;
    wr32(r13 + r0, r1);
    r0 = 0x68;
    wr32(r13 + r0, r11);
    r0 = 0x64;
    r2 = rd32(r13 + r0);
    r0 = 0x74;
    fpul = (s32)r2;
    fr3 = (f32)fpul;
    fr3 = fr3 + fr4;
    wrf32(r13 + r0, fr3);
    r0 = 0x68;
    r2 = rd32(r13 + r0);
    r0 = 0x78;
    fpul = (s32)r2;
    fr3 = (f32)fpul;
    fr3 = fr3 + fr6;
    fr3 = fr3 + fr4;
    wrf32(r13 + r0, fr3);
    r0 = 0x64;
    r2 = rd32(r13 + r0);
    r0 = 0x6c;
    r1 = rd32(r13 + r0);
    fpul = (s32)r2;
    r2 = rd32(r7);
    fr3 = (f32)fpul;
    fpul = (s32)r1;
    fr2 = (f32)fpul;
    fpul = (s32)r2;
    fr3 = fr3 + fr2;
    fr2 = (f32)fpul;
    fr3 = fr3 - fr2;
    r0 = 0x7c;
    wrf32(r13 + r0, fr3);
    r0 = 0x68;
    r2 = rd32(r13 + r0);
    r0 = 0x70;
    r1 = rd32(r13 + r0);
    fpul = (s32)r2;
    r2 = rd32(r10);
    fr3 = (f32)fpul;
    fpul = (s32)r1;
    fr2 = (f32)fpul;
    fpul = (s32)r2;
    fr3 = fr3 + fr2;

L_e400:
    fr2 = (f32)fpul;
    r0 = r0 + 0x10;
    fr3 = fr3 - fr2;
    wrf32(r13 + r0, fr3);

L_e408:
    /* 8c03e408: first call, 8c061070(fr4, fr5, fr6, r4 = base+0xc, r5, r6, r7) */
    r0 = 0x6c;
    r7 = rd32(r13 + r0);
    r0 = 0x68;
    r6 = rd32(r13 + r0);
    r0 = 0x64;
    r5 = rd32(r13 + r0);
    fr4 = rdf32(0x8c0a4120u);
    fr6 = sp8;
    r4 = r13 + 0xc;
    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = r6;
    args.r[3] = r7;
    args.fr[0] = fr4;
    args.fr[1] = fr5;
    args.fr[2] = fr6;
    /* stack words (r15 = frame - 8 at the jsr): @(0x70,r13) pushed at 8c03e416, 9000 pushed at
       8c03e40e, then the frame words F+0..F+0xc. F+0x10 and F+0x14 are the saved PR and r8 slots of the
       prologue, which this function does not have, so the guest words there are passed. */
    r2 = rd32(r13 + 0x70);
    st_r2 = r2;
    args.s[0] = st_r2;
    args.s[1] = sp12;
    args.s[2] = sp0;
    args.s[3] = sp4;
    args.s[4] = f32_bits(sp8);
    args.s[5] = sp12;
    args.s[6] = rd32(frame + 0x10u);
    args.s[7] = rd32(frame + 0x14u);
    tc_call(0x8c061070u, &args);

    /* 8c03e42e: second call, 8c061070(fr4, fr5 = 1.0, fr6, r4 = base+0x38, r5, r6, r7 = 128) */
    r1 = 0;
    r0 = 0x18;
    r2 = 128;
    r4 = r13;
    r7 = r2;
    fr6 = sp8;
    r0 = 0x78;
    fr3 = rdf32(r13 + r0);
    r0 = 0x6c;
    r5 = rd32(r13 + r0);
    r0 = 0x64;
    fpul = sh4_ftrc(fr3);
    r3 = 0x8c0a4120u;
    t = ((s32)r1 > (s32)r5);
    fr5 = 1.0f;
    r5 = r5 + r1 + (u32)t;
    r1 = rd32(r13 + r0);
    r5 = (u32)((s32)r5 >> 1);
    fr4 = rdf32(r3);
    r6 = (u32)fpul;
    r5 = r5 + r1;
    r5 = r5 - 0x40;
    r4 = r13 + 0x38;
    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = r6;
    args.r[3] = r7;
    args.fr[0] = fr4;
    args.fr[1] = fr5;
    args.fr[2] = fr6;
    /* stack words (r15 = frame - 16 at the jsr): 9000 pushed at 8c03e436 and 128 pushed at
       8c03e43a, then call 1's pushes (@(0x70,r13) and 9000), then the frame words F+0..F+0xc. */
    args.s[0] = r2;
    args.s[1] = sp12;
    args.s[2] = st_r2;
    args.s[3] = sp12;
    args.s[4] = sp0;
    args.s[5] = sp4;
    args.s[6] = f32_bits(sp8);
    args.s[7] = sp12;
    tc_call(0x8c061070u, &args);
}
