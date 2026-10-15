#include "tc_rt.h"

/* Argument block for a call: r4..r7 and fr4..fr11 as the original leaves them at the jsr/bsr. */
static TcArgs targs(u32 a0, u32 a1, u32 a2, u32 a3, f32 f4, f32 f5, f32 f6, f32 f7,
                    f32 f8, f32 f9, f32 f10, f32 f11)
{
    TcArgs a;
    int i;
    a.r[0] = a0;
    a.r[1] = a1;
    a.r[2] = a2;
    a.r[3] = a3;
    a.fr[0] = f4;
    a.fr[1] = f5;
    a.fr[2] = f6;
    a.fr[3] = f7;
    a.fr[4] = f8;
    a.fr[5] = f9;
    a.fr[6] = f10;
    a.fr[7] = f11;
    for (i = 0; i < 8; i++) {
        a.s[i] = 0;
    }
    return a;
}

static u32 call_i(u32 target, TcArgs a)
{
    return tc_call(target, &a);
}

static f32 call_f(u32 target, TcArgs a)
{
    return tc_callf(target, &a);
}

void fn_8c012a6e(u32 param_r4, s32 param_r5, f32 param_fr4)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = param_r4, r5 = (u32)param_r5;
    u32 r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0;
    u32 r15 = 0x8cffe000u;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = param_fr4;
    f32 fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f, fr10 = 0.0f, fr11 = 0.0f;
    s32 fpul = 0;
    int t = 0;
    int i = 0;
    TcArgs a;

    /* 8c012a6e..8c012a7c: prologue. sts.l PR is written as 0 (return address is not visible here). */
    r15 -= 4; wr32(r15, r13);
    r15 -= 4; wr32(r15, r12);
    r15 -= 4; wr32(r15, r11);
    r15 -= 4; wr32(r15, r10);
    r15 -= 4; wr32(r15, r9);
    r15 -= 4; wr32(r15, r8);
    r15 -= 4; wr32(r15, 0);
    r0 = 0xfffffedc;
    r15 += r0;

    /* 8c012a80..8c012ab4 */
    r3 = 0x26c;
    r2 = r5;
    r0 = 0x24;
    r1 = 0x8c0d5904;
    r3 = r2 * r3;
    wr32(r15 + 4, r4);
    wrf32(r15 + r0, fr4);
    r0 = 0x84;
    wr32(r15 + 0xc, r5);
    r3 += r1;
    wr32(r15, r3);
    r2 = rd32(r3 + r0);
    r0 = 0x108;
    r4 = r2;
    r3 = r2;
    wr32(r15 + 0x14, r2);
    r4 = rd32(r4 + r0);
    r0 += 4;
    r2 = rd32(r3 + r0);
    r13 = r4;
    r5 = r4;
    r4 = 0x100;
    wr32(r15 + 0x10, r2);
    r4 += r15;
    r0 = call_i(0x8c062e1e, targs(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11));

    /* 8c012ab6..8c012ac4 */
    r2 = rd32(r13 + 0x3c);
    r12 = 0xe8;
    r2 += 4;
    wr32(r15 + 8, r2);
    r3 = rd32(r13 + 0x34);
    t = (r3 == 0);
    r12 += r15;
    if (t) goto L_8c012b28;

    /* 8c012ac6..8c012ad0 */
    r0 = r13;
    r0 += 0x30;
    r0 = (u32)(s32)(s8)rd8(r0);
    t = ((r0 & 1) == 0);
    if (t) goto L_8c012b1c;

    /* 8c012ad2..8c012ae6 */
    r4 = r13;
    fr0 = call_f(0x8c061498, targs(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11));
    r4 = rd32(r13 + 0x34);
    r4 += 0xc;
    fr0 = call_f(0x8c061c58, targs(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11));
    r4 = r12;
    (void)call_i(0x8c061488, targs(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11));
    goto L_8c012b28;

    /* 8c012b1c..8c012b26 */
L_8c012b1c:
    r2 = rd32(r13 + 0x24);
    r3 = rd32(r13 + 0x28);
    wr32(r12, r2);
    wr32(r12 + 4, r3);
    r2 = rd32(r13 + 0x2c);
    wr32(r12 + 8, r2);

    /* 8c012b28..8c012b8a */
L_8c012b28:
    r6 = 0xe8;
    r2 = 0xe8;
    r4 = rd32(r15 + 8);
    r6 += r15;
    r2 += r15;
    r3 = 0xa0;
    r5 = r6;
    r4 += 0x10;
    fr9 = rdf32(r4);
    r4 += 4;
    r3 += r15;
    fr5 = rdf32(r5);
    r5 += 4;
    fr8 = rdf32(r4);
    r4 += 4;
    fr6 = rdf32(r5);
    r5 += 4;
    fr5 = fr5 + fr9;
    fr4 = rdf32(r4);
    fr7 = rdf32(r5);
    fr6 = fr6 + fr8;
    fr7 = fr7 + fr4;
    wrf32(r5, fr7);
    r5 -= 4;
    wrf32(r5, fr6);
    wrf32(r6, fr5);
    r1 = rd32(r2);
    r0 = rd32(r2 + 4);
    wr32(r3, r1);
    wr32(r3 + 4, r0);
    r1 = rd32(r2 + 8);
    r2 = 0x1a8;
    wr32(r3 + 8, r1);
    r3 = rd32(r15);
    r3 += r2;
    r2 = 0xd0;
    r2 += r15;
    r4 = 0xe8;
    r6 = 0xd0;
    r4 += r15;
    r7 = 0xdc;
    r6 += r15;
    r1 = rd32(r3);
    r7 += r15;
    r0 = rd32(r3 + 4);
    r5 = r7;
    wr32(r2, r1);
    r5 += 8;
    wr32(r2 + 4, r0);
    r1 = rd32(r3 + 8);
    wr32(r2 + 8, r1);
    fr6 = rdf32(r6);
    r6 += 4;
    fr9 = rdf32(r4);
    r4 += 4;
    fr7 = rdf32(r6);
    r6 += 4;
    fr8 = rdf32(r4);
    r4 += 4;
    fr9 = fr9 - fr6;
    fr4 = rdf32(r6);
    fr5 = rdf32(r4);
    fr8 = fr8 - fr7;
    r4 = 0xdc;
    fr5 = fr5 - fr4;
    wrf32(r5, fr5);
    r5 -= 4;
    wrf32(r5, fr8);
    r5 = 0x10c;
    wrf32(r7, fr9);
    r5 += r15;
    r4 += r15;
    fr0 = call_f(0x8c0612cc, targs(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11));

    /* 8c012ba8..8c012bde */
    r4 = 0xe8;
    r0 = 0x18;
    r7 = 0xdc;
    r4 += r15;
    r7 += r15;
    wrf32(r15 + r0, fr0);
    r6 = rd32(r15 + 4);
    r5 = r7;
    fr9 = rdf32(r4);
    r4 += 4;
    r5 += 8;
    r6 += 0x24;
    fr6 = rdf32(r6);
    r6 += 4;
    fr8 = rdf32(r4);
    r4 += 4;
    fr7 = rdf32(r6);
    r6 += 4;
    fr9 = fr9 - fr6;
    fr5 = rdf32(r4);
    fr4 = rdf32(r6);
    fr8 = fr8 - fr7;
    r4 = 0xdc;
    fr5 = fr5 - fr4;
    wrf32(r5, fr5);
    r5 -= 4;
    wrf32(r5, fr8);
    r5 = 0x10c;
    wrf32(r7, fr9);
    r5 += r15;
    r4 += r15;
    fr0 = call_f(0x8c0612cc, targs(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11));

    /* 8c012be0..8c012c62 */
    r5 = 0x10c;
    fr10 = fr0;
    fr3 = 0.0f;
    r5 += r15;
    t = (fr3 > fr10);
    fr11 = fr10;
    fr2 = 1.0f;
    fr11 = fr11 * fr2;
    r7 = 0xac;
    r0 = (u32)t;
    wr32(r15 + 0x2c, r0);
    r0 = 0x8c012c94;
    r4 = rd32(r15 + 4);
    r7 += r15;
    fr6 = rdf32(r5);
    r5 += 4;
    r6 = r7;
    r4 += 0x24;
    fr0 = fr11;
    fr9 = rdf32(r4);
    r4 += 4;
    r6 += 8;
    fr7 = rdf32(r5);
    r5 += 4;
    fr8 = rdf32(r4);
    r4 += 4;
    fr9 = fr0 * fr6 + fr9;
    fr4 = rdf32(r5);
    fr5 = rdf32(r4);
    fr8 = fr0 * fr7 + fr8;
    fr5 = fr0 * fr4 + fr5;
    wrf32(r6, fr5);
    r6 -= 4;
    wrf32(r6, fr8);
    wrf32(r7, fr9);
    fr3 = rdf32(r0);
    fr10 = fr10 * fr3;
    r4 = rd32(r15 + 4);
    r5 = 0x10c;
    r4 += 0x24;
    fr0 = fr10;
    r5 += r15;
    fr8 = rdf32(r4);
    r4 += 4;
    fr6 = rdf32(r5);
    r5 += 4;
    fr9 = rdf32(r4);
    r4 += 4;
    fr7 = rdf32(r5);
    r5 += 4;
    fr8 = fr0 * fr6 + fr8;
    fr5 = rdf32(r4);
    fr4 = rdf32(r5);
    fr9 = fr0 * fr7 + fr9;
    r7 = 0xb8;
    fr5 = fr0 * fr4 + fr5;
    r0 = 0x84;
    r7 += r15;
    r4 = 0xf4;
    r6 = r7;
    r6 += 8;
    wrf32(r6, fr5);
    r6 -= 4;
    wrf32(r6, fr9);
    wrf32(r7, fr8);
    r5 = rd32(r15);
    r7 = rd32(r15 + 4);
    r6 = 0xac;
    r5 = rd32(r5 + r0);
    r7 += 0x24;
    r6 += r15;
    r4 += r15;
    r0 = call_i(0x8c046ffa, targs(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11));
    t = (r0 == 0);
    if (t) goto L_8c012c9c;

    /* 8c012c64..8c012c76 (fall-through when the 8c046ffa result is non-zero) */
    r3 = 0xf4;
    r2 = 0xc4;
    r3 += r15;
    r1 = rd32(r3);
    r2 += r15;
    r0 = rd32(r3 + 4);
    wr32(r2, r1);
    wr32(r2 + 4, r0);
    r1 = rd32(r3 + 8);
    wr32(r2 + 8, r1);
    goto L_8c012cae;

    /* 8c012c9c..8c012cac */
L_8c012c9c:
    r2 = rd32(r15 + 4);
    r3 = 0xc4;
    r1 = rd32(r2 + 0x24);
    r3 += r15;
    r0 = rd32(r2 + 0x28);
    wr32(r3, r1);
    wr32(r3 + 4, r0);
    r1 = rd32(r2 + 0x2c);
    wr32(r3 + 8, r1);

    /* 8c012cae..8c012cc6 */
L_8c012cae:
    r5 = rd32(r15);
    r0 = 0x84;
    r7 = 0xb8;
    r6 = 0xac;
    r4 = 0xf4;
    r7 += r15;
    r6 += r15;
    r5 = rd32(r5 + r0);
    r4 += r15;
    r0 = call_i(0x8c046ffa, targs(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11));
    t = (r0 == 0);
    if (t) goto L_8c012cdc;

    /* 8c012cc8..8c012cda (fall-through when the 8c046ffa result is non-zero) */
    r3 = 0xf4;
    r2 = 0xb8;
    r3 += r15;
    r1 = rd32(r3);
    r2 += r15;
    r0 = rd32(r3 + 4);
    wr32(r2, r1);
    wr32(r2 + 4, r0);
    r1 = rd32(r3 + 8);
    wr32(r2 + 8, r1);

    /* 8c012cdc..8c012cf0 */
L_8c012cdc:
    r5 = rd32(r15 + 8);
    r4 = 0x10c;
    r5 += 0x28;
    r4 += r15;
    fr0 = call_f(0x8c0612cc, targs(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11));
    fr3 = 0.0f;
    t = (fr3 > fr0);
    if (!t) goto L_8c012da8;

    /* 8c012cee..8c012d7c (T set: 0 < result) */
    r2 = rd32(r15 + 8);
    r0 = 0x44;
    r6 = 0xe8;
    fr2 = rdf32(r2 + r0);
    r0 = 0x24;
    fr1 = rdf32(r15 + r0);
    r4 = r2;
    r6 += r15;
    r5 = r6;
    r4 += 0x28;
    fr1 = fr1 * fr2;
    fr7 = rdf32(r5);
    r5 += 4;
    fr9 = rdf32(r4);
    r4 += 4;
    r0 = 0x8c012d98;
    fr6 = rdf32(r5);
    r5 += 4;
    fr8 = rdf32(r4);
    r4 += 4;
    fr10 = fr1;
    fr10 = -fr10;
    fr4 = rdf32(r4);
    fr5 = rdf32(r5);
    fr0 = fr10;
    fr7 = fr0 * fr9 + fr7;
    fr5 = fr0 * fr4 + fr5;
    fr6 = fr0 * fr8 + fr6;
    wrf32(r5, fr5);
    r5 -= 4;
    wrf32(r5, fr6);
    wrf32(r6, fr7);
    r2 = rd32(r15 + 8);
    fr3 = rdf32(r0);
    r0 = 0x44;
    fr2 = rdf32(r2 + r0);
    fr2 = fr2 * fr3;
    r6 = 0xa0;
    r4 = r2;
    r4 += 0x28;
    fr10 = fr2;
    r6 += r15;
    fr8 = rdf32(r4);
    r4 += 4;
    r5 = r6;
    fr5 = rdf32(r5);
    r5 += 4;
    fr9 = rdf32(r4);
    r4 += 4;
    r0 = 0x1c;
    fr6 = rdf32(r5);
    r5 += 4;
    fr4 = rdf32(r4);
    fr10 = -fr10;
    fr7 = rdf32(r5);
    fr0 = fr10;
    fr6 = fr0 * fr9 + fr6;
    fr7 = fr0 * fr4 + fr7;
    r3 = 0x8c061394;
    fr5 = fr0 * fr8 + fr5;
    wrf32(r5, fr7);
    r5 -= 4;
    wrf32(r5, fr6);
    wrf32(r6, fr5);
    r13 = rd32(r15 + 4);
    r4 = rd32(r15 + 8);
    fr6 = rdf32(r13 + r0);
    r0 = 0x10;
    fr5 = rdf32(r13 + r0);
    r0 = 4;
    fr4 = rdf32(r13 + r0);
    r4 += 0x28;
    fr0 = call_f(0x8c061394, targs(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11));
    fr4 = fr0;
    fr4 = -fr4;
    fr0 = call_f(0x8c067f90, targs(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11));
    r0 = 0x8c012da4;
    fr3 = rdf32(r0);
    fr0 = fr0 * fr3;
    fpul = sh4_ftrc(fr0);
    r4 = (u32)fpul;
    goto L_8c012e2e;

    /* 8c012da8..8c012e2c (T clear: result <= 0) */
L_8c012da8:
    r2 = rd32(r15 + 8);
    r0 = 0x44;
    r6 = 0xe8;
    fr2 = rdf32(r2 + r0);
    r4 = r2;
    r6 += r15;
    r0 = 0x24;
    r5 = r6;
    fr10 = rdf32(r15 + r0);
    r4 += 0x28;
    fr9 = rdf32(r4);
    r4 += 4;
    r0 = 0x8c012f00;
    fr6 = rdf32(r5);
    r5 += 4;
    fr10 = fr10 * fr2;
    fr8 = rdf32(r4);
    r4 += 4;
    fr5 = rdf32(r5);
    r5 += 4;
    fr4 = rdf32(r4);
    fr7 = rdf32(r5);
    fr0 = fr10;
    fr6 = fr0 * fr9 + fr6;
    fr7 = fr0 * fr4 + fr7;
    fr5 = fr0 * fr8 + fr5;
    wrf32(r5, fr7);
    r5 -= 4;
    wrf32(r5, fr5);
    wrf32(r6, fr6);
    fr3 = rdf32(r0);
    r0 = 0x44;
    r2 = rd32(r15 + 8);
    fr10 = rdf32(r2 + r0);
    r4 = r2;
    r4 += 0x28;
    fr10 = fr10 * fr3;
    r6 = 0xa0;
    r6 += r15;
    r0 = 0x1c;
    fr9 = rdf32(r4);
    r4 += 4;
    r5 = r6;
    fr0 = fr10;
    fr5 = rdf32(r5);
    r5 += 4;
    fr8 = rdf32(r4);
    r4 += 4;
    fr6 = rdf32(r5);
    r5 += 4;
    fr5 = fr0 * fr9 + fr5;
    fr4 = rdf32(r4);
    fr7 = rdf32(r5);
    fr6 = fr0 * fr8 + fr6;
    r3 = 0x8c061394;
    fr7 = fr0 * fr4 + fr7;
    wrf32(r5, fr7);
    r5 -= 4;
    wrf32(r5, fr6);
    wrf32(r6, fr5);
    r13 = rd32(r15 + 4);
    r4 = rd32(r15 + 8);
    fr6 = rdf32(r13 + r0);
    r0 = 0x10;
    fr5 = rdf32(r13 + r0);
    r0 = 4;
    fr4 = rdf32(r13 + r0);
    r4 += 0x28;
    fr0 = call_f(0x8c061394, targs(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11));
    fr4 = fr0;
    fr0 = call_f(0x8c067f90, targs(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11));
    r0 = 0x8c012f0c;
    fr3 = rdf32(r0);
    fr0 = fr0 * fr3;
    fpul = sh4_ftrc(fr0);
    r4 = (u32)fpul;

    /* 8c012e2e..8c012e68 */
L_8c012e2e:
    r0 = 0x8c012f10;
    r6 = 0xe8;
    wr32(r15 + 0x1c, r4);
    r3 = rd32(r15 + 8);
    r6 += r15;
    fr3 = rdf32(r0);
    r0 = 0x48;
    r4 = r3;
    r5 = r6;
    fr10 = rdf32(r3 + r0);
    r4 += 0x34;
    fr9 = rdf32(r4);
    r4 += 4;
    fr6 = rdf32(r5);
    r5 += 4;
    fr10 = fr10 * fr3;
    fr8 = rdf32(r4);
    r4 += 4;
    fr7 = rdf32(r5);
    r5 += 4;
    fr4 = rdf32(r4);
    fr5 = rdf32(r5);
    fr0 = fr10;
    fr6 = fr0 * fr9 + fr6;
    fr5 = fr0 * fr4 + fr5;
    fr7 = fr0 * fr8 + fr7;
    r2 = 0xe8;
    r3 = 0xdc;
    r2 += r15;
    r3 += r15;
    wrf32(r5, fr5);
    r5 -= 4;
    wrf32(r5, fr7);
    wrf32(r6, fr6);
    r1 = rd32(r2);
    r0 = rd32(r2 + 4);
    wr32(r3, r1);
    wr32(r3 + 4, r0);
    r1 = rd32(r2 + 8);
    r0 = 0x84;
    r6 = 0xa0;
    wr32(r3 + 8, r1);
    r8 = rd32(r15);
    r6 += r15;
    r7 = rd32(r15 + 4);
    r4 = 0xf4;
    r7 += 0x24;
    r5 = rd32(r8 + r0);
    r4 += r15;
    r0 = call_i(0x8c046ffa, targs(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11));
    wr32(r15 + 0x20, r0);

    /* 8c012e8c..8c012ea8 */
    r0 = 0x84;
    r6 = 0xe8;
    r7 = rd32(r15 + 4);
    r5 = rd32(r8 + r0);
    r6 += r15;
    r7 += 0x24;
    r4 = 0xf4;
    r4 += r15;
    r0 = call_i(0x8c046ffa, targs(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11));
    r9 = rd32(r15 + 0x20);
    r10 = r0;
    r5 = rd32(r15 + 4);
    r9 |= r10;
    r4 = rd32(r15 + 0xc);
    (void)call_i(0x8c0349c6, targs(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11));

    /* 8c012eae..8c012ebc */
    r4 = 0x1c0;
    r4 += r8;
    r0 = call_i(0x8c047304, targs(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11));
    r4 = 0x8c0a76c4;
    t = (r10 == 0);
    r5 = r0;
    r11 = 0;
    if (t) goto L_8c012f24;

    /* 8c012ec0..8c012ec2 */
    t = (r5 == 0);
    if (!t) goto L_8c012f24;

    /* 8c012ec4..8c012ecc */
    r0 = 0x240;
    r3 = rd32(r15);
    r2 = rd32(r3 + r0);
    t = (r2 == 0);
    if (!t) goto L_8c012ed6;

    /* 8c012ece..8c012ed4 */
    r0 = 0x240;
    r3 = rd32(r4);
    r2 = rd32(r15);
    wr32(r2 + r0, r3);

    /* 8c012ed6..8c012ee0 */
L_8c012ed6:
    r1 = 0x240;
    r0 = rd32(r15);
    r0 = rd32(r0 + r1);
    t = (r0 == 0xffffffffu);
    if (!t) goto L_8c012f2a;

    /* 8c012ee0..8c012eee */
    r0 = rd32(r4);
    r1 = 0x240;
    r2 = rd32(r15);
    r3 = 0xfffffc17;
    r1 += r2;
    r0 += r3;
    wr32(r1, r0);
    goto L_8c012f2a;

    /* 8c012f24..8c012f28 */
L_8c012f24:
    r0 = 0x240;
    r2 = rd32(r15);
    wr32(r2 + r0, r11);

    /* 8c012f2a..8c012f34 */
L_8c012f2a:
    t = (r5 == 0);
    if (t) goto L_8c012f36;
    r0 = 0x244;
    r3 = rd32(r4);
    r2 = rd32(r15);
    wr32(r2 + r0, r3);

    /* 8c012f36..8c012f3e */
L_8c012f36:
    r0 = 0x23c;
    r2 = rd32(r15);
    r3 = rd32(r2 + r0);
    t = ((s32)r3 > 0);
    if (!t) goto L_8c012fcc;

    /* 8c012f40..8c012f46 */
    t = (r5 == 0);
    if (!t) goto L_8c012f48;
    t = (r9 == 0);
    if (t) goto L_8c012f50;

    /* 8c012f48..8c012f4e */
L_8c012f48:
    r0 = 0x248;
    r1 = rd32(r15);
    wr32(r1 + r0, r11);
    goto L_8c012f8e;

    /* 8c012f50..8c012f60 */
L_8c012f50:
    r0 = 0x248;
    r2 = rd32(r15);
    r3 = rd32(r2 + r0);
    t = (r3 == 0);
    if (!t) goto L_8c012f62;
    r0 = 0x248;
    r2 = rd32(r4);
    r3 = rd32(r15);
    wr32(r3 + r0, r2);

    /* 8c012f62..8c012f74 */
L_8c012f62:
    r2 = 0x1f4;
    r3 = rd32(r15);
    r0 = r2;
    r0 += 0x54;
    r1 = rd32(r3 + r0);
    r3 = rd32(r4);
    r1 += r2;
    t = (r3 > r1);
    if (!t) goto L_8c012f8e;

    /* 8c012f76..8c012f8c */
    r1 = 0x2b8;
    r0 = rd32(r15 + 0x10);
    r3 = 0x23c;
    r1 += r0;
    r4 = rd32(r15);
    r0 = 0x23c;
    r3 += r4;
    r3 = rd32(r3);
    wr32(r1, r3);
    wr32(r4 + r0, r11);
    r0 += 0xc;
    wr32(r4 + r0, r11);

    /* 8c012f8e..8c012fb0 */
L_8c012f8e:
    r0 = 0x2b8;
    r7 = rd32(r15 + 0x10);
    r6 = rd32(r15 + 0x10);
    r7 = rd32(r7 + r0);
    r0 = 0x2b4;
    r5 = rd32(r15 + 4);
    r6 = rd32(r6 + r0);
    r4 = rd32(r15 + 0x14);
    (void)call_i(0x8c03af80, targs(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11));
    r0 = 0x250;
    r2 = rd32(r15);
    fr3 = 0.0f;
    wr32(r2 + r0, r11);
    r0 = 0x254;
    r3 = rd32(r15);
    wrf32(r3 + r0, fr3);
    goto L_8c01335e;

    /* 8c012fcc..8c012fe2 */
L_8c012fcc:
    t = (r5 == 0);
    if (!t) goto L_8c012fd8;
    t = (r9 == 0);
    if (!t) goto L_8c012fd8;
    goto L_8c01335e;

    /* 8c012fd8..8c012fe2 */
L_8c012fd8:
    r2 = rd32(r15 + 0x2c);
    r8 = 1;
    t = (r2 == 0);
    r10 = r8;
    if (!t) goto L_8c012fe6;
    goto L_8c01320a;

    /* 8c012fe6..8c012ffc */
L_8c012fe6:
    r5 = 0xb8;
    r3 = 0x8c061378;
    r4 = 0xc4;
    r5 += r15;
    r10 = 0x8c0630ae;
    r9 = 0x8c06161c;
    r4 += r15;
    fr0 = call_f(0x8c061378, targs(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11));
    fr3 = 1.0f;
    t = (fr0 > fr3);
    if (t) goto L_8c013000;
    goto L_8c013106;

    /* 8c013000..8c01302a */
L_8c013000:
    r6 = 0xb8;
    r0 = 0x8c0130cc;
    r5 = 0xc4;
    r4 = 0x94;
    r6 += r15;
    fr4 = rdf32(r0);
    r5 += r15;
    r4 += r15;
    r0 = call_i(0x8c01282a, targs(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11));
    r5 = 0x94;
    r4 = r15;
    r6 = 0xd0;
    r5 += r15;
    r6 += r15;
    r4 += 0x58;
    r0 = call_i(0x8c0127e8, targs(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11));
    r5 = 0x10c;
    r4 = r15;
    r5 += r15;
    r4 += 0x58;
    fr0 = call_f(0x8c0612cc, targs(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11));

    /* 8c01302c..8c01305c */
    r0 = 0x18;
    fr3 = rdf32(r15 + r0);
    r0 = 0x28;
    r4 = r15;
    fr0 = fr0 / fr3;
    wrf32(r15 + r0, fr0);
    r5 = rd32(r15 + 4);
    r4 += 0x34;
    r0 = call_i(0x8c062e1e, targs(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11));
    r2 = rd32(r15 + 0x1c);
    r0 = 0x28;
    fr2 = rdf32(r15 + r0);
    r5 = r15;
    fpul = (s32)r2;
    r4 = r15;
    r5 += 0x34;
    fr3 = (f32)fpul;
    fr3 = fr3 * fr2;
    fr3 = -fr3;
    fpul = sh4_ftrc(fr3);
    r6 = (u32)fpul;
    r4 += 0x34;
    (void)call_i(0x8c0630ae, targs(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11));

    /* 8c01305c..8c013080 */
    r5 = r15;
    r6 = rd32(r15 + 4);
    r4 = r15;
    r5 += 0x34;
    r4 += 0x70;
    (void)call_i(0x8c06161c, targs(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11));
    r5 = r15;
    r5 += 0x70;
    r4 = rd32(r15 + 0xc);
    (void)call_i(0x8c0349c6, targs(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11));

    /* 8c013070..8c013078 */
    r3 = 0x1c0;
    r4 = rd32(r15);
    r4 += r3;
    r0 = call_i(0x8c047304, targs(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11));
    t = (r0 == 0);
    wr32(r15 + 0x20, r0);
    if (!t) goto L_8c0130dc;

    /* 8c01307e..8c013096 */
    r5 = rd32(r15);
    r4 = r15;
    r0 = 0x84;
    r7 = 0x94;
    r6 = 0xa0;
    r5 = rd32(r5 + r0);
    r7 += r15;
    r6 += r15;
    r4 += 0x64;
    r0 = call_i(0x8c046ffa, targs(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11));
    t = (r0 == 0);
    if (!t) goto L_8c0130dc;

    /* 8c013098..8c0130aa */
    r3 = 0x94;
    r2 = 0xb8;
    r3 += r15;
    r1 = rd32(r3);
    r2 += r15;
    r0 = rd32(r3 + 4);
    wr32(r2, r1);
    wr32(r2 + 4, r0);
    r1 = rd32(r3 + 8);
    wr32(r2 + 8, r1);
    goto L_8c0130f0;

    /* 8c0130dc..8c0130ee */
L_8c0130dc:
    r2 = 0x94;
    r3 = 0xc4;
    r2 += r15;
    r1 = rd32(r2);
    r3 += r15;
    r0 = rd32(r2 + 4);
    wr32(r3, r1);
    wr32(r3 + 4, r0);
    r1 = rd32(r2 + 8);
    wr32(r3 + 8, r1);

    /* 8c0130f0..8c013102 */
L_8c0130f0:
    r5 = 0xb8;
    r4 = 0xc4;
    r5 += r15;
    r4 += r15;
    fr0 = call_f(0x8c061378, targs(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11));
    fr3 = 1.0f;
    t = (fr0 > fr3);
    if (!t) goto L_8c013106;
    goto L_8c013000;

    /* 8c013106..8c01312c */
L_8c013106:
    r2 = 0xb8;
    r4 = r15;
    r3 = 0x94;
    r2 += r15;
    r6 = 0xd0;
    r1 = rd32(r2);
    r3 += r15;
    r5 = 0x94;
    r6 += r15;
    r0 = rd32(r2 + 4);
    wr32(r3, r1);
    r5 += r15;
    wr32(r3 + 4, r0);
    r1 = rd32(r2 + 8);
    wr32(r3 + 8, r1);
    r4 += 0x58;
    r0 = call_i(0x8c0127e8, targs(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11));

    /* 8c013128..8c013144 */
    r5 = 0x10c;
    r4 = r15;
    r5 += r15;
    r4 += 0x58;
    fr0 = call_f(0x8c0612cc, targs(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11));
    r0 = 0x18;
    r3 = 0x8c062e1e;
    fr3 = rdf32(r15 + r0);
    r0 = 0x30;
    r4 = r15;
    fr0 = fr0 / fr3;
    wrf32(r15 + r0, fr0);
    r5 = rd32(r15 + 4);
    r4 += 0x34;
    r0 = call_i(0x8c062e1e, targs(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11));

    /* 8c013148..8c01315e */
    r2 = rd32(r15 + 0x1c);
    r0 = 0x30;
    fr2 = rdf32(r15 + r0);
    r5 = r15;
    fpul = (s32)r2;
    r4 = r15;
    r5 += 0x34;
    fr3 = (f32)fpul;
    fr3 = fr3 * fr2;
    fr3 = -fr3;
    fpul = sh4_ftrc(fr3);
    r6 = (u32)fpul;
    r4 += 0x34;
    (void)call_i(0x8c0630ae, targs(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11));

    /* 8c013164..8c01316e */
    r5 = r15;
    r6 = rd32(r15 + 4);
    r4 = r15;
    r5 += 0x34;
    r4 += 0x70;
    (void)call_i(0x8c06161c, targs(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11));

    /* 8c013170..8c013184 */
    r5 = rd32(r15);
    r4 = r15;
    r0 = 0x84;
    r7 = 0x94;
    r6 = 0xa0;
    r5 = rd32(r5 + r0);
    r7 += r15;
    r6 += r15;
    r4 += 0x64;
    r0 = call_i(0x8c046ffa, targs(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11));

    /* 8c013186..8c013196 */
    r5 = r15;
    r5 += 0x70;
    wr32(r15 + 0x20, r0);
    r4 = rd32(r15 + 0xc);
    (void)call_i(0x8c0349c6, targs(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11));
    r3 = 0x1c0;
    r4 = rd32(r15);
    r4 += r3;
    r0 = call_i(0x8c047304, targs(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11));

    /* 8c013198..8c0131a2 */
    r2 = rd32(r15 + 0x20);
    r4 = r0;
    t = (r2 == 0);
    if (!t) goto L_8c0131a4;
    t = (r4 == 0);
    if (t) goto L_8c0131f0;

    /* 8c0131a4..8c0131ae */
L_8c0131a4:
    r0 = 0x254;
    r2 = rd32(r15);
    fr3 = 0.0f;
    fr2 = rdf32(r2 + r0);
    t = (fr2 == fr3);
    r10 = r8;
    if (t) goto L_8c01320a;

    /* 8c0131b2..8c0131c8 */
    r0 = 0x254;
    r2 = rd32(r15);
    r6 = 0x10c;
    r5 = 0xd0;
    fr4 = rdf32(r2 + r0);
    r6 += r15;
    r4 = rd32(r15 + 4);
    r5 += r15;
    fr4 = -fr4;
    r4 += 0x24;
    (void)call_i(0x8c012808, targs(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11));
    goto L_8c01320a;

    /* 8c0131f0..8c013208 */
L_8c0131f0:
    r2 = 0x94;
    r10 = r11;
    r3 = rd32(r15 + 4);
    r2 += r15;
    r1 = rd32(r2);
    r0 = rd32(r2 + 4);
    wr32(r3 + 0x24, r1);
    wr32(r3 + 0x28, r0);
    r1 = rd32(r2 + 8);
    r0 = 0x250;
    wr32(r3 + 0x2c, r1);
    r2 = rd32(r15);
    wr32(r2 + r0, r8);

    /* 8c01320a..8c013236 */
L_8c01320a:
    r5 = rd32(r15);
    r0 = 0x84;
    r7 = rd32(r15 + 4);
    r6 = 0xe8;
    r4 = 0xf4;
    r7 += 0x24;
    r6 += r15;
    r5 = rd32(r5 + r0);
    r4 += r15;
    r0 = call_i(0x8c046ffa, targs(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11));
    r5 = rd32(r15 + 4);
    r9 = r0;
    r4 = rd32(r15 + 0xc);
    (void)call_i(0x8c0349c6, targs(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11));
    r3 = 0x1c0;
    r4 = rd32(r15);
    r4 += r3;
    r0 = call_i(0x8c047304, targs(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11));
    t = (r10 == 0);
    r4 = r0;
    if (!t) goto L_8c01323a;
    goto L_8c01335e;

    /* 8c01323a..8c013268 */
L_8c01323a:
    t = (r4 == 0);
    if (!t) goto L_8c013268;
    t = (r9 == 0);
    if (!t) goto L_8c013246;
    goto L_8c01335e;

    /* 8c013246..8c013266 */
L_8c013246:
    r0 = 0x240;
    r3 = rd32(r15);
    r2 = 0x3e8;
    r1 = rd32(r3 + r0);
    r0 = 0x8c0a76c4;
    r1 += r2;
    r3 = rd32(r0);
    t = (r3 > r1);
    if (t) goto L_8c013268;
    r1 = 0x244;
    r3 = rd32(r15);
    r1 += r3;
    r3 = rd32(r1);
    r2 += r3;
    r3 = rd32(r0);
    t = (r3 >= r2);
    if (t) goto L_8c01335e;

    /* 8c013268..8c01329c */
L_8c013268:
    r0 = 0x250;
    r2 = r15;
    r1 = rd32(r15);
    r2 += 0x70;
    t = (r9 == 0);
    wr32(r1 + r0, r11);
    r3 = rd32(r15 + 4);
    r1 = rd32(r3);
    r0 = rd32(r3 + 4);
    wr32(r2, r1);
    wr32(r2 + 4, r0);
    r1 = rd32(r3 + 8);
    r0 = rd32(r3 + 0xc);
    wr32(r2 + 8, r1);
    wr32(r2 + 0xc, r0);
    r1 = rd32(r3 + 0x10);
    r0 = rd32(r3 + 0x14);
    wr32(r2 + 0x10, r1);
    wr32(r2 + 0x14, r0);
    r1 = rd32(r3 + 0x18);
    r0 = rd32(r3 + 0x1c);
    wr32(r2 + 0x18, r1);
    wr32(r2 + 0x1c, r0);
    r1 = rd32(r3 + 0x20);
    wr32(r2 + 0x20, r1);
    r10 = r11;
    if (t) goto L_8c0132d0;

    /* 8c01329e..8c0132b2 */
    r1 = 0xf4;
    r2 = r15;
    r2 += 0x64;
    r1 += r15;
    r3 = rd32(r1);
    r0 = rd32(r1 + 4);
    wr32(r2, r3);
    wr32(r2 + 4, r0);
    r3 = rd32(r1 + 8);
    wr32(r2 + 8, r3);
    goto L_8c0132e2;

    /* 8c0132d0..8c0132e0 */
L_8c0132d0:
    r2 = rd32(r15 + 4);
    r3 = r15;
    r3 += 0x64;
    r1 = rd32(r2 + 0x24);
    r0 = rd32(r2 + 0x28);
    wr32(r3, r1);
    wr32(r3 + 4, r0);
    r1 = rd32(r2 + 0x2c);
    wr32(r3 + 8, r1);

    /* 8c0132e2..8c013318 */
L_8c0132e2:
    r9 = 0xa;

L_8c0132e4:
    fpul = (s32)r10;
    r0 = 0x8c0133a0;
    fr2 = rdf32(r0);
    r5 = r15;
    r5 += 0x64;
    r6 = 0xe8;
    r6 += r15;
    fr3 = (f32)fpul;
    r4 = 0x94;
    fr4 = fr3;
    fr4 = fr4 * fr2;
    r4 += r15;
    r0 = call_i(0x8c01282a, targs(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11));
    r5 = r15;
    r5 += 0x70;
    r4 = rd32(r15 + 0xc);
    (void)call_i(0x8c0349c6, targs(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11));
    r3 = 0x1c0;
    r4 = rd32(r15);
    r4 += r3;
    r0 = call_i(0x8c047304, targs(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11));
    r4 = r0;
    t = (r4 == 0);
    if (t) goto L_8c01331a;
    r10 += 1;
    t = ((s32)r10 > (s32)r9);
    if (!t) goto L_8c0132e4;

    /* 8c01331a..8c01333e */
L_8c01331a:
    r2 = 0x94;
    r2 += r15;
    r3 = rd32(r15 + 4);
    r1 = rd32(r2);
    r0 = rd32(r2 + 4);
    wr32(r3 + 0x24, r1);
    wr32(r3 + 0x28, r0);
    r1 = rd32(r2 + 8);
    wr32(r3 + 0x2c, r1);
    r5 = rd32(r15 + 4);
    r4 = rd32(r15 + 0xc);
    (void)call_i(0x8c0349c6, targs(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11));
    r3 = 0x1c0;
    r4 = rd32(r15);
    r4 += r3;
    r0 = call_i(0x8c047304, targs(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11));
    r4 = r0;
    t = (r4 == 0);
    if (t) goto L_8c01335e;

    /* 8c013340..8c01335c */
    r0 = 0x2b8;
    r13 = rd32(r15 + 0x10);
    r3 = rd32(r15);
    r2 = rd32(r13 + r0);
    r0 -= 0x7c;
    wr32(r3 + r0, r2);
    r0 += 0x7c;
    wr32(r13 + r0, r11);
    r7 = rd32(r13 + r0);
    r0 -= 4;
    r5 = rd32(r15 + 4);
    r6 = rd32(r13 + r0);
    r4 = rd32(r15 + 0x14);
    (void)call_i(0x8c03af80, targs(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11));

    /* 8c01335e..8c013390: argument push, call 8c012852, epilogue */
L_8c01335e:
    r2 = rd32(r15 + 0x1c);
    r0 = 0x24;
    r7 = 0xe8;
    r15 -= 4;
    wr32(r15, r2);
    r3 = rd32(r15 + 0xc);
    r2 = 0x108;
    r15 -= 4;
    wr32(r15, r3);
    r2 += r15;
    r6 = 0xdc;
    r15 -= 4;
    wr32(r15, r2);
    fr4 = rdf32(r15 + r0);
    r6 += r15;
    r5 = rd32(r15 + 0xc);
    r7 += r15;
    r4 = rd32(r15 + 0x10);
    a = targs(r4, r5, r6, r7, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
    for (i = 0; i < 8; i++) {
        a.s[i] = rd32(r15 + 4 * (u32)i);
    }
    (void)call_i(0x8c012852, a);
    r1 = 0x130;
    r15 += r1;
    r15 += 4;
    r8 = rd32(r15);
    r15 += 4;
    r9 = rd32(r15);
    r15 += 4;
    r10 = rd32(r15);
    r15 += 4;
    r11 = rd32(r15);
    r15 += 4;
    r12 = rd32(r15);
    r15 += 4;
    r13 = rd32(r15);
    r15 += 4;
    return;
}
