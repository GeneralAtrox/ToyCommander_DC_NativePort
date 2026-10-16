#include "tc_rt.h"

/* Calls a guest function: r4..r7 and fr4 as the original sets them.
 * The stack words at sp (@(0,r15)..@(28,r15)) are the callee's stack arguments. */
static u32 call_u(u32 target, u32 a4, u32 a5, u32 a6, u32 a7, f32 f4, u32 sp)
{
    TcArgs a;
    u32 i;
    a.r[0] = a4;
    a.r[1] = a5;
    a.r[2] = a6;
    a.r[3] = a7;
    a.fr[0] = f4;
    for (i = 1; i < 8; i++) {
        a.fr[i] = 0.0f;
    }
    for (i = 0; i < 8; i++) {
        a.s[i] = rd32(sp + 4 * i);
    }
    return tc_call(target, &a);
}

/* Same as call_u, and also sets r0/r1 at the call (compared by callees that take them, e.g. 0x8c067e88). */
static u32 call_rr(u32 target, u32 a4, u32 a5, u32 a6, u32 a7, f32 f4, u32 sp, u32 r0v, u32 r1v)
{
    TcArgs a;
    u32 i;
    a.r[0] = a4;
    a.r[1] = a5;
    a.r[2] = a6;
    a.r[3] = a7;
    a.fr[0] = f4;
    for (i = 1; i < 8; i++) {
        a.fr[i] = 0.0f;
    }
    for (i = 0; i < 8; i++) {
        a.s[i] = rd32(sp + 4 * i);
    }
    a.rlo[0] = r0v;
    a.rlo[1] = r1v;
    a.rlo[2] = 0;
    a.rlo[3] = 0;
    return tc_call(target, &a);
}

void fn_8c031de0(void)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0;
    u32 r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0;
    u32 r15 = 0x8cffe000;
    f32 fr2 = 1.0f, fr3 = 0.0f, fr4 = 0.0f;

    /* 8c031de0: entry frame */
    r15 -= 4; wr32(r15, r13);
    r15 -= 4; wr32(r15, r12);
    r15 -= 4; wr32(r15, r11);
    r15 -= 4; wr32(r15, r10);
    r15 -= 4; wr32(r15, r9);
    r15 -= 4; wr32(r15, r8);
    r15 -= 4; wr32(r15, 0); /* sts.l PR: the return address is not modelled */
    r15 -= 4;

    r0 = 0x8c0a72d4;
    r3 = 0x8c0c763c;
    r2 = 0x8c0c78a0;
    wr32(r2, r3);
    r1 = rd32(r0);
    if (r1 == 0) goto L_8c0325b8;

    /* 8c031e02 */
    r1 = 0x8c0fc0c4;
    r0 = rd32(r1);
    if ((r0 & 1) != 0) goto L_8c0325b8;

    /* 8c031e0e */
    r2 = 0x8c0a5b58;
    r4 = rd32(r2);
    r10 = 0;
    if (r4 == 0) goto L_8c031e2e;
    r5 = 0x8c0a5b5c;
    r1 = rd32(r5);
    if (r1 == 0) goto L_8c031e2a;
    call_u(0x8c03119e, r4, r5, r6, r7, fr4, r15);
    r2 = 0x8c0a5b58;
    wr32(r2, r10);
    goto L_8c031e2e;

L_8c031e2a:
    r1 = 1;
    wr32(r5, r1);

L_8c031e2e:
    r2 = 0x8c0a72e0;
    r3 = rd32(r2);
    if (r3 != 0) goto L_8c0325b8;

    /* 8c031e3a */
    r0 = 0x8c0a5b50;
    r3 = rd32(r0);
    if (r3 != 0) goto L_8c0325b8;

    /* 8c031e46 */
    r3 = 0x8c0a72d4;
    r0 = 0x220;
    r12 = rd32(r3);
    r13 = 0x8c0a5a6c;
    r12 = rd32(r12 + r0);
    r0 = rd32(r13);
    if ((r0 & 2) == 0) goto L_8c031e6a;
    r1 = rd32(r12 + 0xc);
    if (r1 == 0) goto L_8c031e6a;
    r0 = 0x8c0a76c4;
    r1 = 0x8c0a5a74;
    r2 = rd32(r0);
    r3 = rd32(r1);
    r0 = 0x8c0a5a70;
    r2 = r2 + r3;
    wr32(r0, r2);

L_8c031e6a:
    r3 = 0x00800000;
    r4 = rd32(r13);
    r11 = 0x8c0a6194;
    r9 = 0xffffffff;
    if ((r4 & r3) == 0) goto L_8c031e94;
    r1 = 0x01000000;
    if ((r4 & r1) == 0) goto L_8c031e90;
    r0 = rd32(r12 + 0xc);
    if ((r0 & 0x12) == 0) goto L_8c031e86;
    wr32(r11, r10);
    goto L_8c0325b8;

L_8c031e86:
    if ((r0 & 0x20) == 0) goto L_8c031e90;
    r3 = 0xfffffffe;
    wr32(r11, r3);
    goto L_8c0325b8;

L_8c031e90:
    wr32(r11, r9);
    goto L_8c0325b8;

L_8c031e94:
    r3 = 0x8c0a5b40;
    r2 = rd32(r3);
    if (r2 != 0) goto L_8c0325b8;

    /* 8c031ea0 */
    r2 = 0x80;
    if ((r4 & r2) == 0) goto L_8c031f00;
    r4 = r12;
    r15 += 4;
    r15 += 4;
    r8 = rd32(r15); r15 += 4;
    r9 = rd32(r15); r15 += 4;
    r10 = rd32(r15); r15 += 4;
    r11 = rd32(r15); r15 += 4;
    r12 = rd32(r15); r15 += 4;
    r13 = rd32(r15); r15 += 4;
    goto L_8c0314a4;

L_8c031f00:
    r2 = 0x4000;
    if ((r4 & r2) == 0) goto L_8c031f1a;
    r4 = r12;
    r15 += 4;
    r15 += 4;
    r8 = rd32(r15); r15 += 4;
    r9 = rd32(r15); r15 += 4;
    r10 = rd32(r15); r15 += 4;
    r11 = rd32(r15); r15 += 4;
    r12 = rd32(r15); r15 += 4;
    r13 = rd32(r15); r15 += 4;
    goto L_8c0311be;

L_8c031f1a:
    r2 = 0x00400000;
    if ((r4 & r2) == 0) goto L_8c031f34;
    r4 = r12;
    r15 += 4;
    r15 += 4;
    r8 = rd32(r15); r15 += 4;
    r9 = rd32(r15); r15 += 4;
    r10 = rd32(r15); r15 += 4;
    r11 = rd32(r15); r15 += 4;
    r12 = rd32(r15); r15 += 4;
    r13 = rd32(r15); r15 += 4;
    goto L_8c031adc;

L_8c031f34:
    r2 = 0x00200000;
    if ((r4 & r2) == 0) goto L_8c031f4e;
    r4 = r12;
    r15 += 4;
    r15 += 4;
    r8 = rd32(r15); r15 += 4;
    r9 = rd32(r15); r15 += 4;
    r10 = rd32(r15); r15 += 4;
    r11 = rd32(r15); r15 += 4;
    r12 = rd32(r15); r15 += 4;
    r13 = rd32(r15); r15 += 4;
    goto L_8c0317c8;

L_8c031f4e:
    r2 = 0x40000000;
    if ((r4 & r2) == 0) goto L_8c031f68;
    r4 = r12;
    r15 += 4;
    r15 += 4;
    r8 = rd32(r15); r15 += 4;
    r9 = rd32(r15); r15 += 4;
    r10 = rd32(r15); r15 += 4;
    r11 = rd32(r15); r15 += 4;
    r12 = rd32(r15); r15 += 4;
    r13 = rd32(r15); r15 += 4;
    goto L_8c031cd0;

L_8c031f68:
    r3 = 0x00100000;
    r8 = 0x8c0a6014;
    if ((r4 & r3) != 0) goto L_8c03219a;

    /* 8c031f74 */
    r2 = 0x8c0a5a90;
    r7 = 0x2200;
    r3 = rd32(r2);
    if ((s32)r3 <= 0) goto L_8c032144;

    /* 8c031f82 */
    r5 = 0x8c0d221c;
    r1 = 0x00008400;
    r3 = rd32(r5);
    r6 = 0x8c0d2220;
    wr32(r15, r3);
    if ((r4 & r1) == 0) goto L_8c032066;

    /* 8c031f90 */
    r0 = rd32(r12 + 0xc);
    r3 = 0x1100;
    if ((r0 & r3) == 0) goto L_8c031fb4;
    r1 = rd32(r15);
    r0 = rd32(r1);
    r0 = r0 - 1;
    wr32(r1, r0);
    r1 = rd32(r5);
    r0 = rd32(r1);
    if ((s32)r0 >= 0) goto L_8c031fce;
    r0 = rd32(r6);
    r1 = rd32(r5);
    r0 = r0 - 1;
    wr32(r1, r0);
    goto L_8c031fce;

L_8c031fb4:
    if ((r0 & r7) == 0) goto L_8c032004;
    r1 = rd32(r15);
    r0 = rd32(r1);
    r0 = r0 + 1;
    wr32(r1, r0);
    r1 = rd32(r5);
    r0 = rd32(r6);
    r1 = rd32(r1);
    if ((s32)r1 < (s32)r0) goto L_8c031fce;
    r1 = rd32(r5);
    wr32(r1, r10);

L_8c031fce:
    r4 = 0;
    call_u(0x8c03119e, r4, r5, r6, r7, fr4, r15);
    wr32(r11, r9);
    wr32(r12 + 0xc, r10);
    goto L_8c032060;

L_8c032004:
    r0 = 0x8000;
    if ((r4 & r0) == 0) goto L_8c0320bc;
    r0 = rd32(r12 + 0xc);
    if ((r0 & 0x12) == 0) goto L_8c0320bc;
    r0 = 0x8c0a6134;
    r3 = 0x8c0a6118;
    r1 = rd32(r6);
    r2 = rd32(r0);
    r5 = rd32(r3);
    if (r1 != r2) goto L_8c03202e;
    r6 = r5;
    r3 = 0x8c0a611c;
    r6 = r6 << 3;
    r6 = r6 + r3;
    r4 = rd32(r6);
    r5 = rd32(r6 + 4);
    goto L_8c032048;

L_8c03202e:
    r0 = call_rr(0x8c067c64, r4, r5, r6, r7, fr4, r15, 7, r5);
    r1 = r0 << 3;
    r1 = r1 - r0;
    r4 = r0;
    r5 = r5 - r1;
    r4 = r4 + 1;
    r5 = r5 + 1;

L_8c032048:
    r3 = 0x8c0a61b4;
    r1 = 0x8c0a5ac0;
    r2 = 0x8c0a5abc;
    wr32(r2, r4);
    wr32(r3, r4);
    r3 = 0x8c0a61b8;
    wr32(r1, r5);
    wr32(r3, r5);
    r4 = 1;
    call_u(0x8c03119e, r4, r5, r6, r7, fr4, r15);
    r3 = 1;
    wr32(r11, r3);

L_8c032060:
    r3 = 0xfffffbff;
    goto L_8c0325b2;

L_8c032066:
    r0 = 0x2000;
    if ((r4 & r0) == 0) goto L_8c0320bc;
    r1 = rd32(r12 + 0x8);
    r3 = 0x1100;
    if ((r1 & r3) == 0) goto L_8c032092;
    r1 = rd32(r5);
    r4 = rd32(r1);
    r4 = r4 - 1;
    if ((s32)r4 > 0) r0 = r4;
    else r0 = 0;
    r3 = 0xffffdfff;
    r2 = 0xffffffff;
    wr32(r1, r0);
    wr32(r11, r2);
    wr32(r12 + 0xc, r10);
    goto L_8c0325b2;

L_8c032092:
    r0 = rd32(r12 + 0x8);
    if ((r0 & r7) == 0) goto L_8c0320bc;
    r1 = rd32(r5);
    r7 = rd32(r6);
    r4 = rd32(r1);
    r7 = r7 - 1;
    r4 = r4 + 1;
    if ((s32)r4 >= (s32)r7) r0 = r7;
    else r0 = r4;
    r3 = 0xffffdfff;
    r2 = 0xffffffff;
    wr32(r1, r0);
    wr32(r11, r2);
    wr32(r12 + 0xc, r10);
    goto L_8c0325b2;

L_8c0320bc:
    r1 = 0x50;
    if ((r4 & r1) == 0) goto L_8c0320f4;
    r4 = 0x1100;
    r5 = r7;
    goto L_8c0320f8;

L_8c0320f4:
    r5 = 0x0880;
    r4 = 0x0440;

L_8c0320f8:
    r3 = rd32(r12 + 0xc);
    if ((r3 & r4) == 0) goto L_8c03211e;
    r4 = 0;
    call_u(0x8c03119e, r4, r5, r6, r7, fr4, r15);
    r3 = 0x8c0a5a78;
    r2 = rd32(r3);
    if ((s32)r2 > 0) goto L_8c03210a;
    r2 = 0x8c0a5a90;
    r0 = 0x8c0a5a78;
    r1 = rd32(r2);
    r1 = r1 - 1;
    wr32(r0, r1);
    goto L_8c03219a;

L_8c03210a:
    r0 = rd32(r3);
    r0 = r0 - 1;
    wr32(r3, r0);
    goto L_8c03219a;

L_8c03211e:
    r2 = rd32(r12 + 0xc);
    if ((r2 & r5) == 0) goto L_8c03219a;
    r4 = 0;
    call_u(0x8c03119e, r4, r5, r6, r7, fr4, r15);
    r2 = 0x8c0a5a90;
    r0 = 0x8c0a5a78;
    r3 = rd32(r2);
    r1 = rd32(r0);
    r3 = r3 - 1;
    if ((s32)r1 >= (s32)r3) goto L_8c03213e;
    r3 = rd32(r0);
    r3 = r3 + 1;
    wr32(r0, r3);
    goto L_8c03219a;

L_8c03213e:
    r3 = 0x8c0a5a78;
    wr32(r3, r10);
    goto L_8c03219a;

L_8c032144:
    r1 = 0x0100;
    if ((r4 & r1) == 0) goto L_8c03219a;
    r0 = rd32(r12 + 0xc);
    r3 = 0x1100;
    if ((r0 & r3) == 0) goto L_8c032180;
    r2 = rd32(r8);
    r2 = r2 - 1;
    wr32(r8, r2);
    r0 = r2;
    r4 = 0;
    if ((s32)r0 >= 0) goto L_8c032166;
    r2 = 0xf;
    wr32(r8, r2);

L_8c032166:
    call_u(0x8c03119e, r4, r5, r6, r7, fr4, r15);
    wr32(r11, r9);
    wr32(r12 + 0xc, r10);
    goto L_8c03219a;

L_8c032180:
    if ((r0 & r7) == 0) goto L_8c03219a;
    r2 = rd32(r8);
    r0 = 0xf;
    r2 = r2 + 1;
    wr32(r8, r2);
    if ((s32)r2 <= (s32)r0) goto L_8c032192;
    wr32(r8, r10);

L_8c032192:
    r4 = 0;
    call_u(0x8c03119e, r4, r5, r6, r7, fr4, r15);
    wr32(r11, r9);
    wr32(r12 + 0xc, r10);

L_8c03219a:
    r2 = 0x00100000;
    r4 = rd32(r13);
    if ((r4 & r2) == 0) goto L_8c032228;
    r3 = 0x8c0a5b60;
    r1 = rd32(r3);
    if (r1 != 0) goto L_8c0321c4;
    r0 = 0x8c0a5b64;
    r1 = rd32(r0);
    if (r1 != 0) goto L_8c0321be;
    r1 = 0x00010000;
    if ((r4 & r1) != 0) goto L_8c0321be;
    r2 = 0x00102400;
    if ((r4 & r2) != 0) goto L_8c0321c4;

L_8c0321be:
    r0 = rd32(r12 + 0xc);
    if ((r0 & 0x12) != 0) goto L_8c0321d2;

L_8c0321c4:
    r0 = rd32(r12 + 0xc);
    if ((r0 & 0x20) == 0) goto L_8c0321f8;
    r3 = 0x8c0a5b64;
    r2 = rd32(r3);
    if (r2 != 0) goto L_8c0321f8;

L_8c0321d2:
    r2 = rd32(r13);
    r3 = 0xffefffff;
    r2 = r2 & r3;
    wr32(r13, r2);
    r0 = rd32(r12 + 0xc);
    if ((r0 & 0x20) == 0) goto L_8c0321ea;
    r4 = 2;
    call_u(0x8c03119e, r4, r5, r6, r7, fr4, r15);
    goto L_8c032204;

L_8c0321ea:
    if ((r0 & 0x12) == 0) goto L_8c032204;
    r4 = 1;
    call_u(0x8c03119e, r4, r5, r6, r7, fr4, r15);
    goto L_8c032204;

L_8c0321f8:
    r0 = rd32(r12 + 0xc);
    if ((r0 & 0x32) == 0) goto L_8c032204;
    r4 = 4;
    call_u(0x8c03119e, r4, r5, r6, r7, fr4, r15);

L_8c032204:
    r3 = 0xffffdbff;
    wr32(r11, r9);
    goto L_8c0325b2;

L_8c032228:
    r0 = rd32(r12 + 0xc);
    if ((r0 & 0x4) == 0) goto L_8c0322a8;
    r2 = 0x8c0a5a6c;
    r0 = rd32(r2);
    if ((r0 & 0x10) == 0) goto L_8c032270;
    r1 = rd32(r2);
    r3 = 0x00100000;
    if ((r1 & r3) != 0) goto L_8c032270;
    r3 = 0x8c0a5a78;
    r1 = 0x8c0a5abc;
    r5 = rd32(r3);
    r5 = r5 + 1;
    r4 = rd32(r1);
    r0 = call_u(0x8c029f4e, r4, r5, r6, r7, fr4, r15);
    if (r0 == 0) goto L_8c032270;
    r4 = 1;
    call_u(0x8c03119e, r4, r5, r6, r7, fr4, r15);
    r3 = 0x8c0a61b0;
    r2 = 1;
    wr32(r3, r2);
    r1 = rd32(r13);
    r2 = 0x00100000;
    r1 = r1 | r2;
    wr32(r13, r1);
    r1 = 0xffffdbff;
    wr32(r11, r9);
    r0 = rd32(r13) & r1;
    goto L_8c0322a4;

L_8c032270:
    r0 = rd32(r12 + 0xc);
    if ((r0 & 0x4) == 0) goto L_8c0322a8;
    r2 = 0x8c0a5a88;
    r3 = rd32(r2);
    if (r3 == 0) goto L_8c0322a8;
    r0 = 0x8c0a5a6c;
    r3 = 0x00100000;
    r1 = rd32(r0);
    if ((r1 & r3) != 0) goto L_8c0322a8;
    r4 = 1;
    call_u(0x8c03119e, r4, r5, r6, r7, fr4, r15);
    r3 = 0x8c0a61b0;
    r2 = 2;
    wr32(r3, r2);
    r1 = rd32(r13);
    r2 = 0x00100000;
    r1 = r1 | r2;
    wr32(r13, r1);
    r1 = 0xffffdbff;
    wr32(r11, r9);
    r0 = rd32(r13) & r1;

L_8c0322a4:
    wr32(r13, r0);
    goto L_8c0325b8;

L_8c0322a8:
    r4 = 0x8c0a5a80;
    r3 = rd32(r4);
    wr32(r4, r10);
    if (r3 == 0) goto L_8c0322b8;
    r6 = 2;
    r5 = 1;
    goto L_8c0322bc;

L_8c0322b8:
    r5 = r10;
    r6 = 0x12;

L_8c0322bc:
    r4 = 0x8c0a5a84;
    r2 = rd32(r4);
    if (r2 == 0) goto L_8c0322dc;
    r0 = rd32(r12 + 0xc);
    if ((r0 & 0x2) == 0) goto L_8c0322dc;
    r2 = 0xfffffffd;
    wr32(r4, r10);
    wr32(r11, r2);
    r4 = 2;
    call_u(0x8c03119e, r4, r5, r6, r7, fr4, r15);
    r3 = 0xffffdbff;
    goto L_8c0325b2;

L_8c0322dc:
    wr32(r4, r10);
    r3 = rd32(r12 + 0xc);
    r4 = rd32(r13);
    if ((r3 & r6) != 0) goto L_8c0322ea;
    goto L_8c032494;

L_8c0322ea:
    r1 = 0x0100;
    if ((r4 & r1) == 0) goto L_8c032338;
    r3 = 0x8c0a6018;
    r2 = rd32(r8);
    r4 = r2;
    wr32(r3, r2);
    call_u(0x8c03d84c, r4, r5, r6, r7, fr4, r15);
    goto L_8c03239a;

L_8c032338:
    r2 = 0x00010000;
    if ((r4 & r2) == 0) goto L_8c03239a;
    r4 = 0x8c0c7dd4;
    r5 = 0x10;
    call_u(0x8c04eed8, r4, r5, r6, r7, fr4, r15);
    r2 = 0x8c0a5acc;
    r5 = 0x8c0a60ec;
    r0 = rd32(r2);
    r3 = 0x8c0a60e8;
    r4 = rd32(r3);
    if (r0 != 1) goto L_8c032370;
    r0 = 5;
    if ((s32)r4 >= (s32)r0) goto L_8c032362;
    r1 = 0x1e;
    r4 = r4 * r1;
    wr32(r5, r4);
    goto L_8c03239a;

L_8c032362:
    r1 = 0x3c;
    r4 = r4 - 4;
    r4 = r4 * r1;
    r4 = r4 + 0x78;
    wr32(r5, r4);
    goto L_8c03239a;

L_8c032370:
    r1 = 0xb;
    if ((s32)r4 >= (s32)r1) goto L_8c03237a;
    wr32(r5, r4);
    goto L_8c03239a;

L_8c03237a:
    r3 = 0xf;
    if ((s32)r4 >= (s32)r3) goto L_8c03238c;
    r4 = r4 - 10;
    r2 = r4;
    r4 = r4 << 2;
    r4 = r4 + r2;
    r4 = r4 + 10;
    wr32(r5, r4);
    goto L_8c03239a;

L_8c03238c:
    r4 = r4 - 14;
    r2 = r4;
    r4 = r4 << 2;
    r4 = r4 + r2;
    r4 = r4 << 1;
    r4 = r4 + 30;
    wr32(r5, r4);

L_8c03239a:
    r2 = 0x8c0a5a90;
    r3 = rd32(r2);
    r4 = rd32(r13);
    if ((s32)r3 <= 0) goto L_8c032460;
    r0 = 0x40;
    if ((r4 & r0) == 0) goto L_8c0323ca;
    r0 = 0x8c0a5a5c;
    r1 = 0x8c0a5a78;
    r2 = rd16(r0);
    r3 = rd32(r1);
    r1 = 1;
    if ((s32)r3 >= 0) r1 = 1u << (r3 & 31);
    else r1 = 0;
    if ((r2 & r1) != 0) goto L_8c0323ca;
    wr32(r11, r9);
    r4 = 4;
    call_u(0x8c03119e, r4, r5, r6, r7, fr4, r15);
    r3 = 0xffffdbff;
    goto L_8c0325b2;

L_8c0323ca:
    r0 = rd32(r13);
    if ((r0 & 0x10) == 0) goto L_8c032424;
    r2 = 0x8c0a5a78;
    r3 = 0x8c0a5abc;
    r5 = rd32(r2);
    r5 = r5 + 1;
    r4 = rd32(r3);
    r0 = call_u(0x8c029f4e, r4, r5, r6, r7, fr4, r15);
    if (r0 != 0) goto L_8c032424;
    wr32(r11, r9);
    r4 = 4;
    call_u(0x8c03119e, r4, r5, r6, r7, fr4, r15);
    r3 = 0xffffdbff;
    goto L_8c0325b2;

L_8c032424:
    r1 = 0x8c0a5b60;
    r0 = rd32(r1);
    if (r0 != 0) goto L_8c03244e;
    r3 = 0x8c0a5b64;
    r0 = rd32(r3);
    if (r0 != 0) goto L_8c032448;
    r3 = 0x8c0a5a6c;
    r2 = 0x00010000;
    r0 = rd32(r3);
    if ((r0 & r2) != 0) goto L_8c032448;
    r2 = 0x8c0a5a6c;
    r3 = 0x00102400;
    r0 = rd32(r2);
    if ((r0 & r3) != 0) goto L_8c03244e;

L_8c032448:
    r4 = 1;
    call_u(0x8c03119e, r4, r5, r6, r7, fr4, r15);

L_8c03244e:
    r3 = 0x8c0a5a78;
    r2 = rd32(r3);
    wr32(r11, r2);
    r1 = rd32(r13);
    r2 = 0xffffdbff;
    r1 = r1 & r2;
    wr32(r13, r1);
    goto L_8c0325b8;

L_8c032460:
    r3 = 0x8c0a5b60;
    r0 = rd32(r3);
    if (r0 != 0) goto L_8c032482;
    r1 = 0x8c0a5b64;
    r0 = rd32(r1);
    if (r0 != 0) goto L_8c03247c;
    r0 = 0x00010000;
    if ((r4 & r0) != 0) goto L_8c03247c;
    r2 = 0x00102400;
    if ((r4 & r2) != 0) goto L_8c032482;

L_8c03247c:
    r4 = 1;
    call_u(0x8c03119e, r4, r5, r6, r7, fr4, r15);

L_8c032482:
    r2 = 0xffffdbff;
    r3 = 0x8c0a5a78;
    wr32(r3, r10);
    wr32(r11, r10);
    r1 = rd32(r13);
    r1 = r1 & r2;
    wr32(r13, r1);
    goto L_8c0325b8;

L_8c032494:
    if (r5 != 0) goto L_8c0325ae;
    r0 = rd32(r12 + 0xc);
    if ((r0 & 0x20) != 0) goto L_8c0324a6;
    goto L_8c0325ae;

L_8c0324a6:
    r2 = 0x0100;
    if ((r4 & r2) == 0) goto L_8c0324b4;
    r3 = 0x8c0a6018;
    r1 = rd32(r3);
    wr32(r8, r1);
    goto L_8c032590;

L_8c0324b4:
    r0 = 0x0200;
    if ((r4 & r0) == 0) goto L_8c032518;
    r3 = 0x8c0a6000;
    r1 = 0x8c0a5ff8;
    r2 = rd32(r3);
    r3 = 0x8c0a5ffc;
    wr32(r1, r2);
    r2 = 0x8c0a6004;
    r0 = rd32(r2);
    wr32(r3, r0);
    call_u(0x8c03e478, r4, r5, r6, r7, fr4, r15);
    call_u(0x8c018f42, r4, r5, r6, r7, fr4, r15);
    goto L_8c032590;

L_8c032518:
    r3 = 0x1000;
    if ((r4 & r3) == 0) goto L_8c032584;
    r2 = 0x8c0a601c;
    r0 = 0x8c0a6020;
    r1 = rd32(r2);
    r2 = 0x8c0a6030;
    wr32(r0, r1);
    r1 = 0x8c0a602c;
    r3 = rd32(r1);
    wr32(r2, r3);
    r3 = 0x8c0a6034;
    r2 = 0x8c0a6038;
    r0 = rd32(r3);
    wr32(r2, r0);
    r0 = 0x8c0df500;
    r1 = rd32(r0);
    if (r1 != 0) goto L_8c032578;
    r12 = 0x8c0a6028;
    r5 = 0x8c0a6024;
    r4 = rd32(r12);
    r3 = rd32(r5);
    if (r4 == r3) goto L_8c032558;
    wr32(r5, r4);
    r4 = rd32(r12);
    call_u(0x8c04e8b2, r4, r5, r6, r7, fr4, r15);
    call_u(0x8c04a8ca, r4, r5, r6, r7, fr4, r15);

L_8c032558:
    r2 = rd32(r12);
    r3 = 0x8c0a602c;
    r10 = rd32(r3);
    if (r2 == 0) goto L_8c032566;
    r4 = r10;
    goto L_8c032572;

L_8c032566:
    fr2 = 1.0f;
    fr3 = (f32)(s32)r10;
    fr3 = fr3 * fr2;
    r4 = (u32)sh4_ftrc(fr3);

L_8c032572:
    call_u(0x8c04a8b4, r4, r5, r6, r7, fr4, r15);

L_8c032578:
    r3 = 0x8c0a6038;
    r4 = rd32(r3);
    call_u(0x8c04bfb2, r4, r5, r6, r7, fr4, r15);
    goto L_8c032590;

L_8c032584:
    r2 = 0x00000800;
    if ((r4 & r2) == 0) goto L_8c032590;
    call_u(0x8c02846c, r4, r5, r6, r7, fr4, r15);

L_8c032590:
    r1 = 0x8c0a5b64;
    r3 = rd32(r1);
    if (r3 != 0) goto L_8c0325a4;
    r4 = 2;
    call_u(0x8c03119e, r4, r5, r6, r7, fr4, r15);
    r2 = 0xfffffffe;
    wr32(r11, r2);
    goto L_8c0325b0;

L_8c0325a4:
    r4 = 4;
    call_u(0x8c03119e, r4, r5, r6, r7, fr4, r15);
    wr32(r11, r9);
    goto L_8c0325b0;

L_8c0325ae:
    wr32(r11, r9);

L_8c0325b0:
    r3 = 0xffffdbff;

L_8c0325b2:
    r2 = rd32(r13);
    r2 = r2 & r3;
    wr32(r13, r2);

L_8c0325b8:
    r15 += 4;
    r15 += 4;
    r8 = rd32(r15); r15 += 4;
    r9 = rd32(r15); r15 += 4;
    r10 = rd32(r15); r15 += 4;
    r11 = rd32(r15); r15 += 4;
    r12 = rd32(r15); r15 += 4;
    r13 = rd32(r15); r15 += 4;
    return;

/* shared tail: code of fn_8c027bd6, its own frame */
L_8c0311be:
    r15 -= 4; wr32(r15, r13);
    r15 -= 4; wr32(r15, r12);
    r15 -= 4; wr32(r15, r11);
    r15 -= 4; wr32(r15, r10);
    r15 -= 4; wr32(r15, r9);
    r15 -= 4; wr32(r15, r8);
    r15 -= 4; wr32(r15, 0); /* sts.l PR: the return address is not modelled */
    r15 -= 12;
    r2 = 0x8c0a5ac4;
    r11 = 0;
    r8 = 0x8c0d5904;
    r13 = 0x8c0a6048;
    wr32(r15 + 4, r11);
    wr32(r15, r11);
    r3 = rd32(r2);
    if (r3 != 0) goto L_8c03147c;
    wr32(r15 + 8, r11);
    goto L_8c0313de;

L_8c0311e8:
    r5 = 0x8c0a72d4;
    r0 = 0x220;
    r3 = rd32(r5);
    r4 = rd32(r8 + r0);
    r7 = (r3 == r8) ? 1 : 0;
    wr32(r13 + 0x18, r11);
    r2 = rd32(r13 + 0x8);
    if (r2 != 0) goto L_8c031212;
    r0 = 0x218;
    r0 = rd32(r8 + r0);
    if (r0 != 2) goto L_8c031222;
    r2 = rd32(r13 + 0x8);
    r2 = r2 + 1;
    wr32(r13 + 0x8, r2);
    r3 = rd32(r8);
    r3 = r3 | r12;
    wr32(r8, r3);
    goto L_8c031222;

L_8c031212:
    r0 = 0x218;
    r0 = rd32(r8 + r0);
    if (r0 == 2) goto L_8c031222;
    wr32(r13 + 0x8, r11);
    r2 = rd32(r8);
    r2 = r2 & r9;
    wr32(r8, r2);

L_8c031222:
    r0 = 0x218;
    r0 = rd32(r8 + r0);
    if (r0 != 1) goto L_8c03122c;
    wr32(r13 + 0x18, r12);

L_8c03122c:
    if (r7 == 0) goto L_8c03123c;
    r0 = rd32(r13 + 0x8);
    if (r0 != 1) goto L_8c03123c;
    r2 = rd32(r13 + 0x8);
    r2 = r2 + 1;
    wr32(r13 + 0x8, r2);

L_8c03123c:
    r3 = rd32(r13 + 0x8);
    if (r3 == 0) goto L_8c0313ba;

    r0 = rd32(r4 + 0xc);
    r6 = 0x8c0cef80;
    r5 = r6;
    fr4 = 0.0f;
    if ((r0 & 0x12) == 0) goto L_8c031294;
    r7 = 0;
    r4 = rd32(r5 + 4);
    r6 = r7;
    r15 -= 4; wr32(r15, r12);
    r5 = r7;
    call_u(0x8c04ba3a, r4, r5, r6, r7, fr4, r15);
    r15 += 4;
    r2 = rd32(r13 + 0x8);
    r3 = 3;
    if ((s32)r2 >= (s32)r3) goto L_8c0313ba;
    r0 = rd32(r13 + 0x8);
    r0 = r0 + 1;
    wr32(r13 + 0x8, r0);
    goto L_8c0313ba;

L_8c031294:
    if ((r0 & 0x20) == 0) goto L_8c0312fa;
    if (r7 != 0) goto L_8c0312bc;
    r2 = rd32(r13 + 0x8);
    if ((s32)r2 <= 0) goto L_8c0313ba;
    r1 = rd32(r13 + 0x8);
    r7 = 0;
    r1 = r1 - 1;
    wr32(r13 + 0x8, r1);
    r4 = rd32(r6 + 0x8);
    r6 = r7;
    r15 -= 4; wr32(r15, r12);
    r5 = r7;
    call_u(0x8c04ba3a, r4, r5, r6, r7, fr4, r15);
    r15 += 4;
    goto L_8c0313ba;

L_8c0312bc:
    r7 = 0;
    r4 = rd32(r5 + 0x8);
    r6 = r7;
    r15 -= 4; wr32(r15, r12);
    r5 = r7;
    call_u(0x8c04ba3a, r4, r5, r6, r7, fr4, r15);
    r15 += 4;
    r0 = rd32(r13 + 0x8);
    if (r0 != 3) goto L_8c0312d6;
    r4 = 2;
    wr32(r13 + 0x8, r4);
    goto L_8c0313ba;

L_8c0312d6:
    r2 = 0x8c0a6194;
    wr32(r2, r9);
    r4 = r11;
    goto L_8c0312f0;

L_8c0312de:
    r2 = r4 * 40;
    r0 = 0x8c0a6050;
    r4 = r4 + 1;
    wr32(r0 + r2, r11);

L_8c0312f0:
    r3 = 4;
    if ((s32)r4 < (s32)r3) goto L_8c0312de;
    goto L_8c0313ba;

L_8c0312fa:
    r0 = rd32(r13 + 0x8);
    if (r0 != 2) goto L_8c0313ba;
    r7 = 0x1100;
    r5 = 0xffffffff;
    r2 = 0x8c0a6194;
    wr32(r2, r5);
    r3 = rd32(r4 + 0xc);
    r5 = r6;
    if ((r3 & r7) == 0) goto L_8c031332;
    r7 = 0;
    r4 = rd32(r5);
    r6 = r7;
    r15 -= 4; wr32(r15, r12);
    r5 = r7;
    call_u(0x8c04ba3a, r4, r5, r6, r7, fr4, r15);
    r15 += 4;
    r2 = rd32(r13);
    if ((s32)r2 <= 0) goto L_8c03132c;
    r1 = rd32(r13);
    r1 = r1 - 1;
    wr32(r13, r1);
    goto L_8c0313ba;

L_8c03132c:
    r2 = 3;
    wr32(r13, r2);
    goto L_8c0313ba;

L_8c031332:
    r1 = rd32(r4 + 0xc);
    r6 = 0x2200;
    if ((r1 & r6) == 0) goto L_8c03135c;
    r7 = 0;
    r4 = rd32(r5);
    r6 = r7;
    r15 -= 4; wr32(r15, r12);
    r5 = r7;
    call_u(0x8c04ba3a, r4, r5, r6, r7, fr4, r15);
    r15 += 4;
    r2 = rd32(r13);
    r3 = 3;
    if ((s32)r2 >= (s32)r3) goto L_8c031358;
    r0 = rd32(r13);
    r0 = r0 + 1;
    wr32(r13, r0);
    goto L_8c0313ba;

L_8c031358:
    wr32(r13, r11);
    goto L_8c0313ba;

L_8c03135c:
    r1 = rd32(r4 + 0xc);
    r6 = 0x0440;
    r9 = 26;
    if ((r1 & r6) == 0) goto L_8c031394;
    r7 = 0;
    r4 = rd32(r5);
    r6 = r7;
    r15 -= 4; wr32(r15, r12);
    r5 = r7;
    call_u(0x8c04ba3a, r4, r5, r6, r7, fr4, r15);
    r15 += 4;
    r3 = rd32(r13 + 0x4);
    if ((s32)r3 <= 0) goto L_8c031380;
    r1 = rd32(r13 + 0x4);
    r1 = r1 - 1;
    goto L_8c0313b4;

L_8c031380:
    wr32(r13 + 0x4, r9);
    goto L_8c0313ba;

L_8c031394:
    r3 = rd32(r4 + 0xc);
    r6 = 0x0880;
    if ((r3 & r6) == 0) goto L_8c0313ba;
    r7 = 0;
    r4 = rd32(r5);
    r6 = r7;
    r15 -= 4; wr32(r15, r12);
    r5 = r7;
    call_u(0x8c04ba3a, r4, r5, r6, r7, fr4, r15);
    r15 += 4;
    r2 = rd32(r13 + 0x4);
    if ((s32)r2 >= (s32)r9) goto L_8c0313b8;
    r1 = rd32(r13 + 0x4);
    r1 = r1 + 1;
    goto L_8c0313b4;

L_8c0313b8:
    wr32(r13 + 0x4, r11);
    goto L_8c0313ba;

L_8c0313b4:
    wr32(r13 + 0x4, r1);

L_8c0313ba:
    r0 = rd32(r13 + 0x8);
    if (r0 == 2) goto L_8c0313d2;
    r0 = rd32(r13 + 0x8);
    if (r0 != 3) goto L_8c0313cc;
    r2 = rd32(r15);
    r2 = r2 + 1;
    wr32(r15, r2);

L_8c0313cc:
    r3 = rd32(r15 + 4);
    r3 = r3 + 1;
    wr32(r15 + 4, r3);

L_8c0313d2:
    r2 = rd32(r15 + 8);
    r13 = r13 + 0x28;
    r3 = 0x026c;
    r2 = r2 + 1;
    r8 = r8 + r3;
    wr32(r15 + 8, r2);

L_8c0313de:
    r3 = rd32(r15 + 8);
    r2 = 4;
    r9 = 0xfffffffe;
    r12 = 1;
    if ((s32)r3 >= (s32)r2) goto L_8c0313ee;
    goto L_8c0311e8;

L_8c0313ee:
    r3 = rd32(r15);
    if ((s32)r3 < (s32)r12) goto L_8c03147c;
    r2 = rd32(r15 + 4);
    r1 = 4;
    if ((s32)r2 < (s32)r1) goto L_8c03147c;
    r4 = 0x8c0d5904;
    r5 = 0x8c0a6048;
    r13 = 0x8c0a60e8;
    r7 = r4;
    r6 = r4;
    r4 = 0x026c;
    r3 = 0x8c0a6194;
    wr32(r3, r11);
    if (r5 >= r13) goto L_8c03147c;

L_8c031410:
    r0 = rd32(r5 + 0x8);
    if (r0 == 3) goto L_8c03141e;
    r2 = rd32(r7);
    r2 = r2 & r9;
    wr32(r7, r2);
    goto L_8c031424;

L_8c03141e:
    r1 = rd32(r6);
    r1 = r1 | r12;
    wr32(r6, r1);

L_8c031424:
    r5 = r5 + 0x28;
    r0 = rd32(r5 + 0x8);
    r6 = r6 + r4;
    r7 = r7 + r4;
    if (r0 == 3) goto L_8c031438;
    r2 = rd32(r7);
    r2 = r2 & r9;
    wr32(r7, r2);
    goto L_8c03143e;

L_8c031438:
    r1 = rd32(r6);
    r1 = r1 | r12;
    wr32(r6, r1);

L_8c03143e:
    r5 = r5 + 0x28;
    r0 = rd32(r5 + 0x8);
    r6 = r6 + r4;
    r7 = r7 + r4;
    if (r0 == 3) goto L_8c031452;
    r2 = rd32(r7);
    r2 = r2 & r9;
    wr32(r7, r2);
    goto L_8c031458;

L_8c031452:
    r1 = rd32(r6);
    r1 = r1 | r12;
    wr32(r6, r1);

L_8c031458:
    r5 = r5 + 0x28;
    r0 = rd32(r5 + 0x8);
    r6 = r6 + r4;
    r7 = r7 + r4;
    if (r0 == 3) goto L_8c03146c;
    r2 = rd32(r7);
    r2 = r2 & r9;
    wr32(r7, r2);
    goto L_8c031472;

L_8c03146c:
    r1 = rd32(r6);
    r1 = r1 | r12;
    wr32(r6, r1);

L_8c031472:
    r5 = r5 + 0x28;
    r6 = r6 + r4;
    r7 = r7 + r4;
    if (r5 < r13) goto L_8c031410;

L_8c03147c:
    r15 += 12;
    r15 += 4;
    r8 = rd32(r15); r15 += 4;
    r9 = rd32(r15); r15 += 4;
    r10 = rd32(r15); r15 += 4;
    r11 = rd32(r15); r15 += 4;
    r12 = rd32(r15); r15 += 4;
    r13 = rd32(r15); r15 += 4;
    return;

/* shared tail: own frame */
L_8c0314a4:
    r15 -= 4; wr32(r15, r13);
    r15 -= 4; wr32(r15, r12);
    r15 -= 4; wr32(r15, r11);
    r15 -= 4; wr32(r15, r10);
    r15 -= 4; wr32(r15, r9);
    r15 -= 4; wr32(r15, r8);
    r15 -= 4; wr32(r15, 0); /* sts.l PR: the return address is not modelled */
    r15 -= 16;
    r1 = 0x8c0a5a6c;
    r8 = r4;
    r3 = 0x00080000;
    r2 = rd32(r1);
    r9 = 0x8c0a6194;
    r10 = 0x8c04ba3a;
    r11 = 1;
    if ((r2 & r3) != 0) goto L_8c0314ee;
    r4 = rd32(0x8c0a7298);
    r4 = call_u(0x8c067a00, r4, r5, r6, r7, fr4, r15);
    r0 = rd32(r4 + 0x4);
    if ((r0 & 0x4) != 0) goto L_8c0314ee;
    r4 = 0x8c0cef90;
    r7 = 0;
    r6 = r7;
    r4 = rd32(r4);
    fr4 = 0.0f;
    r15 -= 4; wr32(r15, r11);
    r5 = r7;
    call_u(0x8c04ba3a, r4, r5, r6, r7, fr4, r15);
    r15 += 4;
    r3 = 0xfffffffe;
    wr32(r9, r3);
    goto L_8c0317a6;

L_8c0314ee:
    r0 = rd32(r8 + 0xc);
    r13 = 0x8c0a6198;
    r12 = 0x8c0a619c;
    if ((r0 & 0x12) == 0) goto L_8c03163a;

    r3 = 0x8c0a61ac;
    r2 = 0x8c0a76c4;
    wr32(r3, r11);
    r4 = 0x8c0cbf24;
    r5 = 0x8c0cbf78;
    r1 = 0x8c0cbf70;
    r7 = rd32(r2);
    r6 = rd32(r1);
    call_u(0x8c0506fc, r4, r5, r6, r7, fr4, r15);
    r4 = 0x8c0cef84;
    r7 = 0;
    r6 = r7;
    r4 = rd32(r4);
    fr4 = 0.0f;
    r15 -= 4; wr32(r15, r11);
    r5 = r7;
    call_u(0x8c04ba3a, r4, r5, r6, r7, fr4, r15);
    r15 += 4;
    r2 = 0x8c0a61a4;
    r10 = 0x8c0a61a8;
    r0 = rd32(r2);
    r4 = 0x8c0a61a0;
    r5 = r0;
    if (r0 != 0x27) goto L_8c031588;

    /* 8c031530 */
    r1 = 0;
    r3 = 0x00080000;
    wr32(r4, r1);
    r1 = 0x8c0a5a6c;
    r0 = rd32(r1);
    if ((r0 & r3) != 0) goto L_8c031582;

    /* copy "TOY_COMM." (10 bytes) from guest memory to the stack */
    r2 = 0x8c09fa9c;
    r1 = r15;
    r5 = r10;
    r0 = rd32(r2);
    r3 = rd32(r2 + 4);
    wr32(r1, r0);
    wr32(r1 + 4, r3);
    r1 = r1 + 8;
    r0 = rd16(r2 + 8);
    wr16(r1, (u16)r0);
    r4 = r15;
    r0 = call_u(0x8c0682e4, r4, r5, r6, r7, fr4, r15);
    r2 = 0x8c067988;
    r5 = r15;
    r3 = 0x8c0a7298;
    r4 = rd32(r3);
    r0 = call_u(0x8c067988, r4, r5, r6, r7, fr4, r15);
    r6 = r0;
    if (r6 == 0) goto L_8c03156c;
    wr32(r9, r11);
    goto L_8c031794;

L_8c03156c:
    call_rr(0x8c067e88, r4, r5, r6, r7, fr4, r15, 0x8c0a72a4, 0x8c0a61a8);
    call_u(0x8c03354c, r4, r5, r6, r7, fr4, r15);
    r1 = 0;
    wr32(r9, r1);
    goto L_8c031794;

L_8c031582:
    r2 = 0;
    wr32(r9, r2);
    goto L_8c031794;

L_8c031588:
    r7 = 2;
    r0 = r5;
    r6 = rd32(r4);
    if (r0 != 0x26) goto L_8c0315a4;
    if ((s32)r6 >= (s32)r7) goto L_8c031794;
    r1 = rd32(r4);
    r1 = r1 + 1;
    wr32(r4, r1);
    goto L_8c031794;

L_8c0315a4:
    if (r0 != 0x25) goto L_8c0315b8;
    if ((s32)r6 > 0) goto L_8c0315b0;
    goto L_8c031794;

L_8c0315b0:
    r1 = rd32(r4);
    r1 = r1 - 1;
    wr32(r4, r1);
    goto L_8c031794;

L_8c0315b8:
    r0 = r5;
    if (r0 != 0x24) goto L_8c0315e6;
    r0 = r6;
    r3 = 0x2e;
    wr8(r10 + r0, (u8)r3);
    r0 = rd32(r4);
    if (r0 != 2) goto L_8c0315d6;
    r3 = 4;
    wr32(r13, r3);
    goto L_8c031624;

L_8c0315d6:
    if ((s32)r0 >= (s32)r7) goto L_8c031794;
    r1 = rd32(r4);
    r1 = r1 + 1;
    wr32(r4, r1);
    goto L_8c031794;

L_8c0315e6:
    if ((s32)r5 <= 0x19) goto L_8c031612;
    r0 = r6;
    r5 = r5 + 0x16;
    wr8(r10 + r0, (u8)r5);
    r0 = rd32(r4);
    if (r0 != 2) goto L_8c031602;
    r3 = 4;
    wr32(r13, r3);
    goto L_8c031624;

L_8c031602:
    if ((s32)r0 >= (s32)r7) goto L_8c031794;
    r1 = rd32(r4);
    r1 = r1 + 1;
    wr32(r4, r1);
    goto L_8c031794;

L_8c031612:
    r0 = r6;
    r5 = r5 + 0x41;
    wr8(r10 + r0, (u8)r5);
    r0 = rd32(r4);
    if (r0 != 2) goto L_8c03162a;
    r3 = 4;
    wr32(r13, r3);

L_8c031624:
    r1 = 5;
    wr32(r12, r1);
    goto L_8c031794;

L_8c03162a:
    if ((s32)r0 >= (s32)r7) goto L_8c031794;
    r1 = rd32(r4);
    r1 = r1 + 1;
    wr32(r4, r1);
    goto L_8c031794;

L_8c03163a:
    if ((r0 & 0x20) == 0) goto L_8c0316cc;
    r2 = 0x8c0a5b64;
    r3 = rd32(r2);
    if (r3 != 0) goto L_8c031658;
    r4 = 0x8c0cef88;
    r7 = 0;
    r6 = r7;
    r4 = rd32(r4);
    fr4 = 0.0f;
    r15 -= 4; wr32(r15, r11);
    r5 = r7;
    call_u(0x8c04ba3a, r4, r5, r6, r7, fr4, r15);
    r15 += 4;

L_8c031658:
    r2 = 0xfffffffe;
    wr32(r9, r2);
    goto L_8c031794;

L_8c0316cc:
    r3 = 0x1100;
    r1 = 0xffffffff;
    r4 = 0x8c0cef80;
    wr32(r9, r1);
    r2 = rd32(r8 + 0xc);
    if ((r2 & r3) == 0) goto L_8c0316fe;
    r7 = 0;
    r4 = rd32(r4);
    r6 = r7;
    r15 -= 4; wr32(r15, r11);
    r5 = r7;
    call_u(0x8c04ba3a, r4, r5, r6, r7, fr4, r15);
    r15 += 4;
    r2 = rd32(r13);
    if (r2 == 0) goto L_8c0316f8;
    r3 = rd32(r13);
    r3 = r3 - 1;
    wr32(r13, r3);
    goto L_8c03172a;

L_8c0316f8:
    r1 = 6;
    wr32(r13, r1);
    goto L_8c03172a;

L_8c0316fe:
    r0 = rd32(r8 + 0xc);
    r2 = 0x2200;
    if ((r0 & r2) == 0) goto L_8c03172a;
    r7 = 0;
    r4 = rd32(r4);
    r6 = r7;
    r15 -= 4; wr32(r15, r11);
    r5 = r7;
    call_u(0x8c04ba3a, r4, r5, r6, r7, fr4, r15);
    r15 += 4;
    r3 = rd32(r13);
    r2 = 6;
    if ((s32)r3 >= (s32)r2) goto L_8c031726;
    r0 = rd32(r13);
    r0 = r0 + 1;
    wr32(r13, r0);
    goto L_8c03172a;

L_8c031726:
    r1 = 0;
    wr32(r13, r1);

L_8c03172a:
    r2 = rd32(r8 + 0xc);
    r3 = 0x0440;
    r4 = 0x8c0cef80;
    if ((r2 & r3) == 0) goto L_8c031758;
    r7 = 0;
    r4 = rd32(r4);
    r6 = r7;
    r15 -= 4; wr32(r15, r11);
    r5 = r7;
    call_u(0x8c04ba3a, r4, r5, r6, r7, fr4, r15);
    r15 += 4;
    r2 = rd32(r12);
    if (r2 == 0) goto L_8c031752;
    r3 = rd32(r12);
    r3 = r3 - 1;
    wr32(r12, r3);
    goto L_8c031784;

L_8c031752:
    r1 = 5;
    wr32(r12, r1);
    goto L_8c031784;

L_8c031758:
    r0 = rd32(r8 + 0xc);
    r2 = 0x0880;
    if ((r0 & r2) == 0) goto L_8c031784;
    r7 = 0;
    r4 = rd32(r4);
    r6 = r7;
    r15 -= 4; wr32(r15, r11);
    r5 = r7;
    call_u(0x8c04ba3a, r4, r5, r6, r7, fr4, r15);
    r15 += 4;
    r3 = rd32(r12);
    r2 = 5;
    if ((s32)r3 >= (s32)r2) goto L_8c031780;
    r0 = rd32(r12);
    r0 = r0 + 1;
    wr32(r12, r0);
    goto L_8c031784;

L_8c031780:
    r1 = 0;
    wr32(r12, r1);

L_8c031784:
    r0 = rd32(r12);
    if (r0 != 5) goto L_8c031794;
    r3 = rd32(r13);
    r2 = 4;
    if ((s32)r3 <= (s32)r2) goto L_8c031794;
    wr32(r13, r2);

L_8c031794:
    r3 = rd32(r12);
    r1 = rd32(r13);
    r2 = r3;
    r3 = r3 << 3;
    r3 = r3 - r2;
    r2 = 0x8c0a61a4;
    r3 = r3 + r1;
    wr32(r2, r3);

L_8c0317a6:
    r15 += 16;
    r15 += 4;
    r8 = rd32(r15); r15 += 4;
    r9 = rd32(r15); r15 += 4;
    r10 = rd32(r15); r15 += 4;
    r11 = rd32(r15); r15 += 4;
    r12 = rd32(r15); r15 += 4;
    r13 = rd32(r15); r15 += 4;
    return;

/* shared tail: own frame */
L_8c0317c8:
    r15 -= 4; wr32(r15, r13);
    r15 -= 4; wr32(r15, r12);
    r15 -= 4; wr32(r15, r11);
    r15 -= 4; wr32(r15, r10);
    r15 -= 4; wr32(r15, r9);
    r15 -= 4; wr32(r15, r8);
    r15 -= 4; wr32(r15, 0); /* sts.l PR: the return address is not modelled */
    r15 -= 0x24;
    r13 = 0x8c0a7298;
    r9 = 1;
    r0 = rd32(r4 + 0xc);
    r10 = 0;
    r7 = rd32(r13);
    r11 = 0x8c04ba3a;
    r6 = 0x8c0cef80;
    r5 = r6;
    fr4 = 0.0f;
    r12 = 0x8c0a6194;
    if ((r0 & 0x12) == 0) goto L_8c0319fa;
    if ((s32)r7 < 0) goto L_8c0319e0;
    r0 = 0x8c0d3f40;
    r3 = r7 << 2;
    r2 = rd32(r0 + r3);
    if (r2 == 0) goto L_8c0319e0;
    r7 = 0;
    r4 = rd32(r5 + 4);
    r6 = r7;
    r15 -= 4; wr32(r15, r9);
    r5 = r7;
    call_u(0x8c04ba3a, r4, r5, r6, r7, fr4, r15);
    r15 += 4;
    wr32(r12, r9);
    r12 = 0x8c0a72a0;
    r5 = 0x8c09faa8;
    wr32(r12, r10);
    r0 = call_u(0x8c067988, rd32(r13), r5, r6, r7, fr4, r15);
    r8 = r15 + 0x14;
    wr32(r15, r0);
    r5 = r8;
    r0 = call_u(0x8c067944, rd32(r13), r5, r6, r7, fr4, r15);
    r6 = r0;
    r4 = r0;
    goto L_8c0318a4;

L_8c031860:
    r6 = 9;
    r5 = 0x8c09fa9c;
    r0 = call_u(0x8c068330, r8, r5, r6, r7, fr4, r15);
    if (r0 != 0) goto L_8c031890;
    r5 = 0x8c09faa8;
    r0 = call_u(0x8c067ed8, r8, r5, r6, r7, fr4, r15);
    if (r0 == 0) goto L_8c031890;
    r0 = (rd32(r12) << 4) + r11;
    r1 = r15 + 0x14;
    call_rr(0x8c067e88, r8, r5, r6, r7, fr4, r15, r0, r1);
    r2 = rd32(r12);
    r2 = r2 + 1;
    wr32(r12, r2);

L_8c031890:
    r5 = r8;
    r0 = call_u(0x8c067966, rd32(r13), r5, r6, r7, fr4, r15);
    r3 = rd32(r12);
    r5 = 100;
    r6 = r0;
    r4 = r0;
    if ((s32)r3 >= (s32)r5) goto L_8c0318aa;

L_8c0318a4:
    r11 = 0x8c0d3f60;
    if (r4 == 0) goto L_8c031860;

L_8c0318aa:
    r5 = rd32(r12);
    if ((s32)r5 <= 1) goto L_8c031912;
    r5 = r5 + ((0 > (s32)r5) ? 1u : 0u);
    r5 = (u32)((s32)r5 >> 1);
    if ((s32)r5 <= 0) goto L_8c031912;
    r4 = r10;

L_8c0318be:
    r3 = r4 << 4;
    r0 = r15 + 4;
    r3 = r3 + r11;
    r1 = r3;
    call_rr(0x8c067e88, r4, r5, r6, r7, fr4, r15, r0, r1);
    r3 = rd32(r12);
    r3 = r3 - r4;
    r3 = r3 - 1;
    r3 = r3 << 4;
    r3 = r3 + r11;
    r0 = (r4 << 4) + r11;
    r1 = r3;
    call_rr(0x8c067e88, r4, r5, r6, r7, fr4, r15, r0, r1);
    r0 = rd32(r12);
    r1 = r15 + 4;
    r0 = r0 - r4;
    r0 = r0 - 1;
    r0 = r0 << 4;
    r0 = r0 + r11;
    call_rr(0x8c067e88, r4, r5, r6, r7, fr4, r15, r0, r1);
    r2 = rd32(r12);
    r3 = 0;
    r4 = r4 + 1;
    r2 = r2 + ((0 > (s32)r2) ? 1u : 0u);
    r2 = (u32)((s32)r2 >> 1);
    if ((s32)r4 < (s32)r2) goto L_8c0318be;

L_8c031912:
    r3 = rd32(r15);
    r9 = 0x8c0679e8;
    r8 = 0x8c0d35dc;
    if (r3 == 0) goto L_8c031944;
    r0 = call_u(0x8c0679e8, rd32(r13), r5, r6, r7, fr4, r15);
    r5 = r0;
    if (r5 < 0x400) goto L_8c03193c;
    r0 = (rd32(r12) << 4) + r11;
    r1 = rd32(r8 + 0x704);
    call_rr(0x8c067e88, r4, r5, r6, r7, fr4, r15, r0, r1);
    goto L_8c0319d2;

L_8c03193c:
    r3 = rd32(r12);
    r3 = r3 - 1;
    wr32(r12, r3);
    goto L_8c0319d2;

L_8c031944:
    r1 = rd32(r12);
    if ((s32)r1 <= 0) goto L_8c0319ac;
    r0 = call_u(0x8c0679e8, rd32(r13), r5, r6, r7, fr4, r15);
    r5 = r0;
    if (r5 < 0x1400) goto L_8c031994;
    r1 = rd32(r8 + 0x704);
    r0 = (rd32(r12) << 4) + r11;
    call_rr(0x8c067e88, r4, r5, r6, r7, fr4, r15, r0, r1);
    goto L_8c0319d2;

L_8c031994:
    r0 = call_u(0x8c0679e8, rd32(r13), r5, r6, r7, fr4, r15);
    r5 = r0;
    if (r5 < 0x1000) goto L_8c0319a8;
    r1 = rd32(r12);
    r1 = r1 - 1;
    wr32(r12, r1);
    goto L_8c0319d2;

L_8c0319a8:
    wr32(r12, r10);
    goto L_8c0319d2;

L_8c0319ac:
    r0 = call_u(0x8c0679e8, rd32(r13), r5, r6, r7, fr4, r15);
    r5 = r0;
    if (r5 < 0x1400) goto L_8c0319cc;
    r1 = rd32(r8 + 0x704);
    r0 = (rd32(r12) << 4) + r11;
    call_rr(0x8c067e88, r4, r5, r6, r7, fr4, r15, r0, r1);
    goto L_8c0319d2;

L_8c0319cc:
    r3 = rd32(r12);
    r3 = r3 - 1;
    wr32(r12, r3);

L_8c0319d2:
    r4 = 0x8c0a729c;
    r2 = rd32(r12);
    r3 = rd32(r4);
    if ((s32)r3 < (s32)r2) goto L_8c031aca;
    wr32(r4, r10);
    goto L_8c031aca;

L_8c0319e0:
    r3 = 0x8c0a72a8;
    r7 = 0;
    r2 = 0xffffffff;
    wr32(r13, r2);
    wr32(r3, r2);
    r4 = rd32(r6 + 0x10);
    r6 = r7;
    r15 -= 4; wr32(r15, r9);
    r5 = r7;
    call_u(0x8c04ba3a, r4, r5, r6, r7, fr4, r15);
    r15 += 4;
    wr32(r12, r10);
    goto L_8c031aca;

L_8c0319fa:
    if ((r0 & 0x20) == 0) goto L_8c031a1a;
    r2 = 0x8c0a5b64;
    r3 = rd32(r2);
    if (r3 != 0) goto L_8c031a14;
    r7 = 0;
    r4 = rd32(r5 + 8);
    r6 = r7;
    r15 -= 4; wr32(r15, r9);
    r5 = r7;
    call_u(0x8c04ba3a, r4, r5, r6, r7, fr4, r15);
    r15 += 4;

L_8c031a14:
    r2 = 0xfffffffe;
    wr32(r12, r2);
    goto L_8c031aca;

L_8c031a1a:
    r3 = 0x1540;
    r1 = 0xffffffff;
    wr32(r12, r1);
    r12 = 7;
    r2 = rd32(r4 + 0xc);
    r8 = 0x8c0d3f40;
    r5 = r6;
    if ((r2 & r3) == 0) goto L_8c031a88;
    r7 = 0;
    r4 = rd32(r5);
    r6 = r7;
    r15 -= 4; wr32(r15, r9);
    r5 = r7;
    call_u(0x8c04ba3a, r4, r5, r6, r7, fr4, r15);
    r15 += 4;
    r4 = r10;

L_8c031a3c:
    r2 = rd32(r13);
    r2 = r2 - 1;
    r3 = r2;
    wr32(r13, r2);
    r4 = r4 + 1;
    if ((s32)r3 >= 0) goto L_8c031a4c;
    wr32(r13, r12);

L_8c031a4c:
    if ((s32)r4 > (s32)r12) goto L_8c031a5a;
    r0 = rd32(r13) << 2;
    r3 = rd32(r8 + r0);
    if (r3 == 0) goto L_8c031a3c;

L_8c031a5a:
    r0 = rd32(r13) << 2;
    r3 = rd32(r8 + r0);
    if (r3 != 0) goto L_8c031aca;
    r1 = 0xffffffff;
    wr32(r13, r1);
    goto L_8c031aca;

L_8c031a88:
    r0 = rd32(r4 + 0xc);
    r2 = 0x2a80;
    if ((r0 & r2) == 0) goto L_8c031aca;
    r7 = 0;
    r4 = rd32(r5);
    r6 = r7;
    r15 -= 4; wr32(r15, r9);
    r5 = r7;
    call_u(0x8c04ba3a, r4, r5, r6, r7, fr4, r15);
    r15 += 4;
    r5 = r10;

L_8c031aa0:
    r2 = rd32(r13);
    r2 = r2 + 1;
    r3 = r2;
    wr32(r13, r2);
    r5 = r5 + 1;
    if (!((s32)r3 > (s32)r12)) goto L_8c031ab0;
    wr32(r13, r10);

L_8c031ab0:
    r4 = rd32(r13);
    r4 = r4 << 2;
    r4 = r4 + r8;
    if ((s32)r5 > (s32)r12) goto L_8c031ac0;
    r3 = rd32(r4);
    if (r3 == 0) goto L_8c031aa0;

L_8c031ac0:
    r3 = rd32(r4);
    if (r3 != 0) goto L_8c031aca;
    r3 = 0xffffffff;
    wr32(r13, r3);

L_8c031aca:
    r15 += 0x24;
    r15 += 4;
    r8 = rd32(r15); r15 += 4;
    r9 = rd32(r15); r15 += 4;
    r10 = rd32(r15); r15 += 4;
    r11 = rd32(r15); r15 += 4;
    r12 = rd32(r15); r15 += 4;
    r13 = rd32(r15); r15 += 4;
    return;

/* shared tail: own frame, no locals */
L_8c031adc:
    r15 -= 4; wr32(r15, r13);
    r15 -= 4; wr32(r15, r12);
    r15 -= 4; wr32(r15, r11);
    r11 = r4;
    r15 -= 4; wr32(r15, r10);
    r15 -= 4; wr32(r15, r9);
    r15 -= 4; wr32(r15, r8);
    r15 -= 4; wr32(r15, 0); /* sts.l PR: the return address is not modelled */
    r4 = rd32(0x8c0a7298);
    r4 = call_u(0x8c067a00, r4, r5, r6, r7, fr4, r15);
    r0 = rd32(r4 + 0x4);
    r12 = 0x8c0a6194;
    r9 = 0x8c0cef80;
    r8 = r9;
    if ((r0 & 0x4) != 0) goto L_8c031b18;
    r2 = 1;
    r4 = rd32(r8 + 0x10);
    r7 = 0;
    r6 = r7;
    fr4 = 0.0f;
    r15 -= 4; wr32(r15, r2);
    r5 = r7;
    call_u(0x8c04ba3a, r4, r5, r6, r7, fr4, r15);
    r15 += 4;
    goto L_8c031bf6;

L_8c031b18:
    r0 = rd32(r11 + 0xc);
    r13 = 0x8c0a729c;
    r10 = 0x8c0d3f60;
    if ((r0 & 0x12) == 0) goto L_8c031be0;
    r3 = 1;
    r7 = 0;
    r4 = rd32(r8 + 0x4);
    r6 = r7;
    fr4 = 0.0f;
    r15 -= 4; wr32(r15, r3);
    r5 = r7;
    call_u(0x8c04ba3a, r4, r5, r6, r7, fr4, r15);
    r15 += 4;
    r4 = (rd32(r13) << 4) + r10;
    r5 = rd32(0x8c0d3ce0);
    r0 = call_u(0x8c067ed8, r4, r5, r6, r7, fr4, r15);
    if (r0 != 0) goto L_8c031b58;
    r1 = 0x8c0a7298;
    r3 = 0;
    wr32(r12, r3);
    r2 = rd32(r1);
    wr32(0x8c0a72a8, r2);
    goto L_8c031c9c;

L_8c031b58:
    wr32(r12, 1);
    r3 = (rd32(r13) << 4) + r10 + 9;
    call_rr(0x8c067e88, r4, r5, r6, r7, fr4, r15, 0x8c0a72a4, r3);
    call_rr(0x8c067e88, r4, r5, r6, r7, fr4, r15, 0x8c0a61a8, 0x8c0a72a4);
    r1 = 0x8c0a7298;
    r3 = 0x8c0a72a8;
    r2 = rd32(r1);
    wr32(r3, r2);
    wr32(0x8c0a6198, 4);
    wr32(0x8c0a619c, 5);
    r15 += 4;
    r8 = rd32(r15); r15 += 4;
    r9 = rd32(r15); r15 += 4;
    r10 = rd32(r15); r15 += 4;
    r11 = rd32(r15); r15 += 4;
    r12 = rd32(r15); r15 += 4;
    r13 = rd32(r15); r15 += 4;
    call_u(0x8c0334f8, r4, r5, r6, r7, fr4, r15);
    return;

L_8c031be0:
    if ((r0 & 0x20) == 0) goto L_8c031bfa;
    r3 = 0x8c0a5b64;
    r2 = rd32(r3);
    if (r2 != 0) goto L_8c031bf6;
    r6 = 0;
    fr4 = 0.0f;
    r5 = r6;
    call_u(0x8c031180, rd32(r8 + 0x8), r5, r6, r7, fr4, r15);

L_8c031bf6:
    r3 = (u32)-2;
    goto L_8c031c42;

L_8c031bfa:
    r0 = rd32(r11 + 0xc);
    if ((r0 & 0x4) == 0) goto L_8c031c56;
    r4 = (rd32(r13) << 4) + r10;
    r5 = rd32(0x8c0d3ce0);
    r0 = call_u(0x8c067ed8, r4, r5, r6, r7, fr4, r15);
    if (r0 == 0) goto L_8c031c46;
    r3 = 0x8c0a729c;
    r4 = 0x8c0a72a4;
    r5 = (rd32(r3) << 4) + r10 + 9;
    r0 = call_u(0x8c067ed8, r4, r5, r6, r7, fr4, r15);
    if (r0 != 0) goto L_8c031c36;
    r0 = 0x8c0a7298;
    r1 = 0x8c0a72a8;
    r3 = rd32(r0);
    r2 = rd32(r1);
    if (r3 == r2) goto L_8c031c46;

L_8c031c36:
    r6 = 0;
    fr4 = 0.0f;
    r5 = r6;
    call_u(0x8c031180, rd32(r9 + 0x4), r5, r6, r7, fr4, r15);
    r3 = 2;
    goto L_8c031c42;

L_8c031c46:
    r6 = 0;
    fr4 = 0.0f;
    r5 = r6;
    call_u(0x8c031180, rd32(r9 + 0x10), r5, r6, r7, fr4, r15);
    r2 = 0xffffffff;
    wr32(r12, r2);
    goto L_8c031c9c;

L_8c031c42:
    wr32(r12, r3);
    goto L_8c031c9c;

L_8c031c56:
    r3 = 0x440;
    r1 = 0xffffffff;
    wr32(r12, r1);
    r2 = rd32(r11 + 0xc);
    r4 = rd32(r13);
    r12 = r9;
    if ((r2 & r3) == 0) goto L_8c031c7c;
    if ((s32)r4 <= 0) goto L_8c031c9c;
    r6 = 0;
    fr4 = 0.0f;
    r5 = r6;
    call_u(0x8c031180, rd32(r12), r5, r6, r7, fr4, r15);
    r3 = rd32(r13);
    r3 = r3 - 1;
    wr32(r13, r3);
    goto L_8c031c9c;

L_8c031c7c:
    r1 = rd32(r11 + 0xc);
    r2 = 0x880;
    if ((r1 & r2) == 0) goto L_8c031c9c;
    r0 = 0x8c0a72a0;
    r1 = rd32(r0);
    if ((s32)r4 >= (s32)r1) goto L_8c031c9c;
    r6 = 0;
    fr4 = 0.0f;
    r5 = r6;
    call_u(0x8c031180, rd32(r12), r5, r6, r7, fr4, r15);
    r3 = rd32(r13);
    r3 = r3 + 1;
    wr32(r13, r3);

L_8c031c9c:
    r15 += 4;
    r8 = rd32(r15); r15 += 4;
    r9 = rd32(r15); r15 += 4;
    r10 = rd32(r15); r15 += 4;
    r11 = rd32(r15); r15 += 4;
    r12 = rd32(r15); r15 += 4;
    r13 = rd32(r15); r15 += 4;
    return;

/* shared tail: fn tail with own frame (PR, r13 only) */
L_8c031cd0:
    r15 -= 4; wr32(r15, r13);
    r15 -= 4; wr32(r15, 0); /* sts.l PR: the return address is not modelled */
    r0 = rd32(r4 + 0xc);
    r5 = 0x8c0a5a78;
    r13 = 0x8c0a6194;
    if ((r0 & 0x12) == 0) goto L_8c031d06;
    r2 = rd32(r5);
    r0 = 0x8c0a5b14;
    wr32(r13, r2);
    r2 = 0x8c0a5b10;
    r3 = rd32(r5);
    r1 = 0x8c0a5b0c;
    wr32(r1, r3);
    wr32(r2, r3);
    wr32(r0, r3);
    r4 = rd32(0x8c0a5b10);
    call_u(0x8c022568, r4, r5, r6, r7, fr4, r15);
    r4 = rd32(0x8c0cef84);
    r6 = 0;
    fr4 = 0.0f;
    r5 = r6;
    call_u(0x8c031180, r4, r5, r6, r7, fr4, r15);
    goto L_8c031dae;

L_8c031d06:
    if ((r0 & 0x20) == 0) goto L_8c031d1c;
    r4 = 0x8c0cef88;
    r6 = 0;
    fr4 = 0.0f;
    r5 = r6;
    call_u(0x8c031180, rd32(r4), r5, r6, r7, fr4, r15);
    r2 = (u32)-2;
    wr32(r13, r2);
    goto L_8c031dae;

L_8c031d1c:
    r3 = 0x1100;
    r1 = 0xffffffff;
    r6 = 0x8c0a5b08;
    wr32(r13, r1);
    r2 = rd32(r4 + 0xc);
    if ((r2 & r3) == 0) goto L_8c031d40;
    r0 = rd32(r5) - 1;
    r2 = r0;
    wr32(r5, r0);
    if ((s32)r2 >= 0) goto L_8c031d80;
    r0 = rd32(r6) - 1;
    wr32(r5, r0);
    goto L_8c031d80;

L_8c031d40:
    r1 = rd32(r4 + 0xc);
    r2 = 0x2200;
    if ((r1 & r2) == 0) goto L_8c031d5c;
    r1 = rd32(r5) + 1;
    wr32(r5, r1);
    r0 = rd32(r6);
    if ((s32)r1 < (s32)r0) goto L_8c031d80;
    r1 = 0;
    wr32(r5, r1);
    goto L_8c031d80;

L_8c031d5c:
    r0 = rd32(r6);
    r1 = 2;
    if ((s32)r0 <= (s32)r1) goto L_8c031dae;
    r0 = rd32(r4 + 0xc);
    r3 = 0x880;
    if ((r0 & r3) == 0) goto L_8c031d88;
    r2 = rd32(r5) + r1;
    wr32(r5, r2);
    r0 = rd32(r6);
    if ((s32)r2 >= (s32)r0) goto L_8c031d78;
    goto L_8c031d80;

L_8c031d78:
    r0 = rd32(r5) - rd32(r6);
    wr32(r5, r0);
    goto L_8c031d80;

L_8c031d88:
    r0 = rd32(r4 + 0xc);
    r2 = 0x440;
    if ((r0 & r2) == 0) goto L_8c031dae;
    r1 = rd32(r5) - 2;
    wr32(r5, r1);
    r0 = r1;
    if ((s32)r0 >= 0) goto L_8c031da8;
    r0 = rd32(r5) + rd32(r6);
    wr32(r5, r0);

L_8c031da8:
    r4 = 0;
    goto L_8c031d80;

L_8c031d80:
    r15 += 4;
    r4 = 0;
    r13 = rd32(r15); r15 += 4;
    call_u(0x8c03119e, r4, r5, r6, r7, fr4, r15);
    return;

L_8c031dae:
    r15 += 4;
    r13 = rd32(r15); r15 += 4;
    return;
}
