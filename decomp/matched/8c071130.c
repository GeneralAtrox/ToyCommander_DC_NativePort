#include "tc_rt.h"

/* Frame: r15 after the prologue is 0x8cffdf50 (entry r15 0x8cffe000, minus 28 pushed bytes and 148 locals).
 * Every @(off,r15) of the original is fld/fst(off). */

static u32 fld(u32 o)
{
    return rd32(0x8cffdf50u + o);
}

static void fst(u32 o, u32 v)
{
    wr32(0x8cffdf50u + o, v);
}

static u32 ldw(u32 a)
{
    return (u32)rd16(a);
}

static u32 callr(u32 target, u32 a, u32 b, u32 c, u32 d, f32 f4)
{
    TcArgs t;
    u32 i;

    t.r[0] = a;
    t.r[1] = b;
    t.r[2] = c;
    t.r[3] = d;
    t.fr[0] = f4;
    for (i = 1; i < 8; i++) {
        t.fr[i] = 0.0f;
    }
    for (i = 0; i < 8; i++) {
        t.s[i] = fld(4 * i);
    }
    for (i = 0; i < 4; i++) {
        t.rlo[i] = 0;
    }
    return tc_call(target, &t);
}

void fn_8c071130(u32 param_1, u32 param_2, u32 param_3, f32 param_fr4)
{
    u32 r4 = 0;
    u32 r5 = 0;
    u32 r6 = 0;
    u32 r7 = 0;
    u32 r10 = 0;
    u32 r11 = 0;
    u32 r12 = 0;
    u32 r13 = 0;
    u32 r14 = sh4_r(14);
    u32 p = 0;
    u32 e = 0;
    u32 cnt = 0;
    u32 t = 0;
    u32 u = 0;
    u32 v = 0;
    u32 r0 = 0;
    u32 tmp = 0;
    u32 tmp2 = 0;

    fst(0x00, param_1);
    r4 = 0;
    fst(0x20, param_2);
    fst(0x28, param_3);
    fst(0x30, 0);
    fst(0x08, 0x8cffdf84u);
    fst(0x10, 0x8cffdfa4u);
    fst(0x14, 0x8cffdfc4u);
    p = fld(0x00);
    e = rd32(0x8c0fc390u) + (ldw(p) << 4);
    fst(0x0c, e);
    r6 = rd32(e + 0xc);
    if ((s32)r6 < 0) {
        r4 = r4 | 4;
    }
    fst(0x24, r4);
    p = fld(0x00) + 4;
    fst(0x00, p);
    e = rd32(0x8c0fc390u) + (ldw(p) << 4);
    r5 = e;
    fst(0x04, e);
    r5 = rd32(e + 0xc);
    r4 = fld(0x24) >> 1;
    if ((s32)r5 < 0) {
        r4 = r4 | 4;
    }
    r5 = r4;
    fst(0x18, r5);
    fst(0x1c, 1);
    fst(0x20, fld(0x20) + 8);
    cnt = fld(0x28) - 2;
    goto L1690;

L168c:
    cnt = fld(0x28) - 1;
    goto L1690;

L1690:
    fst(0x28, cnt);
    if ((s32)cnt > 0) {
        goto L11d4;
    }
    goto Lepi;

L11d4:
    fst(0x1c, fld(0x1c) ^ 1);
    fst(0x20, fld(0x20) + 8);
    p = fld(0x00) + 4;
    fst(0x00, p);
    tmp = fld(0x04);
    r10 = fld(0x0c);
    fst(0x0c, tmp);
    e = rd32(0x8c0fc390u) + (ldw(p) << 4);
    fst(0x04, e);
    tmp = fld(0x10);
    tmp2 = fld(0x08);
    fst(0x08, tmp);
    fst(0x10, tmp2);
    fst(0x30, (u32)((s32)fld(0x30) >> 1));
    r5 = rd32(e + 0xc);
    r4 = fld(0x18) >> 1;
    if ((s32)r5 < 0) {
        r4 = r4 | 4;
    }
    r5 = r4;
    fst(0x18, r5);
    if (r5 == 7) {
        goto L168c;
    }
    tmp = fld(0x18);
    r13 = fld(0x00) - 4;
    r12 = fld(0x00) - 8;
    if (tmp == 0) {
        goto L125a;
    }
    r7 = ldw(fld(0x00));
    r6 = ldw(r13);
    r5 = ldw(r12);
    r4 = fld(0x1c);
    t = callr(rd32(0x8c0fc3f4u), r4, r5, r6, r7, param_fr4);
    if (t != 0) {
        goto L168c;
    }
    goto L1270;

L125a:
    r5 = r10;
    r6 = fld(0x0c);
    r7 = fld(0x04);
    r4 = fld(0x1c);
    t = callr(rd32(0x8c0fc3f0u), r4, r5, r6, r7, param_fr4);
    if (t != 0) {
        goto L168c;
    }
    goto L1270;

L1270:
    r0 = fld(0x30);
    if ((r0 & 1) != 0) {
        goto L12c0;
    }
    u = ldw(r12 + 2);
    r6 = rd32(0x8c0fc394u) + 12 * u;
    r5 = fld(0x20) - 0x10;
    r4 = fld(0x08) + 0x18;
    (void)callr(rd32(0x8c1127e4u), r4, r5, r6, r7, param_fr4);
    u = ldw(r12 + 2);
    v = ldw(r12);
    r6 = rd32(0x8c0fc394u) + 12 * u;
    r5 = rd32(0x8c0fc38cu) + 12 * v;
    r4 = fld(0x08);
    (void)callr(rd32(0x8c0fc3ecu), r4, r5, r6, r7, param_fr4);

L12c0:
    if ((fld(0x30) & 2) != 0) {
        goto L130e;
    }
    u = ldw(r13 + 2);
    r6 = rd32(0x8c0fc394u) + 12 * u;
    r5 = fld(0x20) - 8;
    r4 = fld(0x10) + 0x18;
    (void)callr(rd32(0x8c1127e4u), r4, r5, r6, r7, param_fr4);
    u = ldw(r13 + 2);
    v = ldw(r13);
    r6 = rd32(0x8c0fc394u) + 12 * u;
    r5 = rd32(0x8c0fc38cu) + 12 * v;
    r4 = fld(0x10);
    (void)callr(rd32(0x8c0fc3ecu), r4, r5, r6, r7, param_fr4);

L130e:
    fst(0x30, 3);
    r0 = fld(0x18) & 3;
    if (r0 == 0) {
        goto L132e;
    }
    if (r0 == 1) {
        goto L143c;
    }
    if (r0 == 2) {
        goto L1478;
    }
    goto L148a;

L132e:
    r4 = r10;
    r5 = fld(0x08);
    (void)callr(0x8c0757c8u, r4, r5, r6, r7, param_fr4);
    r4 = fld(0x0c);
    r5 = fld(0x10);
    (void)callr(0x8c0757c8u, r4, r5, r6, r7, param_fr4);
    if (fld(0x18) != 0) {
        goto L148a;
    }

L1348:
    r12 = fld(0x00);
    u = ldw(r12 + 2);
    r6 = rd32(0x8c0fc394u) + 12 * u;
    r13 = fld(0x08);
    r5 = fld(0x20);
    r4 = r13 + 0x18;
    (void)callr(rd32(0x8c1127e4u), r4, r5, r6, r7, param_fr4);
    u = ldw(r12 + 2);
    v = ldw(r12);
    r6 = rd32(0x8c0fc394u) + 12 * u;
    r5 = rd32(0x8c0fc38cu) + 12 * v;
    r4 = r13;
    (void)callr(rd32(0x8c0fc3ecu), r4, r5, r6, r7, param_fr4);
    r4 = fld(0x04);
    r5 = r13;
    (void)callr(0x8c0757c8u, r4, r5, r6, r7, param_fr4);
    cnt = fld(0x28) - 1;
    fst(0x28, cnt);
    if (cnt != 0) {
        goto L13a6;
    }
    goto L1604;

L13a6:
    fst(0x1c, fld(0x1c) ^ 1);
    fst(0x20, fld(0x20) + 8);
    p = fld(0x00) + 4;
    fst(0x00, p);
    tmp = fld(0x04);
    r10 = fld(0x0c);
    fst(0x0c, tmp);
    e = rd32(0x8c0fc390u) + (ldw(p) << 4);
    fst(0x04, e);
    tmp = fld(0x10);
    tmp2 = fld(0x08);
    fst(0x08, tmp);
    fst(0x10, tmp2);
    r5 = rd32(e + 0xc);
    r4 = fld(0x18) >> 1;
    if ((s32)r5 < 0) {
        r4 = r4 | 4;
    }
    r5 = r4;
    fst(0x18, r5);
    if (r5 != 0) {
        goto L140c;
    }
    r4 = fld(0x1c);
    r5 = r10;
    r6 = fld(0x0c);
    r7 = fld(0x04);
    t = callr(rd32(0x8c0fc3f0u), r4, r5, r6, r7, param_fr4);
    if (t == 0) {
        goto L1348;
    }
    wr32(r14 - 0x40u, 0xf0000000u);
    goto L168c;

L140c:
    r13 = fld(0x00);
    r4 = fld(0x1c);
    r5 = ldw(r13 - 8);
    r6 = ldw(r13 - 4);
    r7 = ldw(r13);
    t = callr(rd32(0x8c0fc3f4u), r4, r5, r6, r7, param_fr4);
    if (t == 0) {
        goto L148a;
    }
    wr32(r14 - 0x40u, 0xf0000000u);
    goto L168c;

L143c:
    r4 = r10;
    r5 = fld(0x08);
    r6 = fld(0x0c);
    r7 = fld(0x10);
    (void)callr(0x8c0710a0u, r4, r5, r6, r7, param_fr4);
    r4 = fld(0x0c);
    r5 = fld(0x10);
    (void)callr(0x8c0757c8u, r4, r5, r6, r7, param_fr4);
    goto L148a;

L1478:
    r4 = r10;
    r5 = fld(0x08);
    (void)callr(0x8c0757c8u, r4, r5, r6, r7, param_fr4);
    r5 = fld(0x10);
    r6 = r10;
    r7 = fld(0x08);
    r4 = fld(0x0c);
    (void)callr(0x8c0710a0u, r4, r5, r6, r7, param_fr4);

L148a:
    fst(0x24, 1);
    r13 = fld(0x00);
    u = ldw(r13 + 2);
    r6 = rd32(0x8c0fc394u) + 12 * u;
    r5 = fld(0x20);
    r4 = fld(0x14) + 0x18;
    r11 = fld(0x18);
    (void)callr(rd32(0x8c1127e4u), r4, r5, r6, r7, param_fr4);
    u = ldw(r13 + 2);
    v = ldw(r13);
    r6 = rd32(0x8c0fc394u) + 12 * u;
    r5 = rd32(0x8c0fc38cu) + 12 * v;
    r4 = fld(0x14);
    (void)callr(rd32(0x8c0fc3ecu), r4, r5, r6, r7, param_fr4);
    if (fld(0x28) == 1) {
        goto L154c;
    }

    p = fld(0x00);
    r7 = ldw(p + 4);
    e = rd32(0x8c0fc390u) + (r7 << 4);
    fst(0x2c, e);
    r5 = rd32(e + 0xc);
    r4 = fld(0x18) >> 1;
    if ((s32)r5 < 0) {
        r4 = r4 | 4;
    }
    r5 = r4;
    fst(0x18, r5);
    r0 = r5;
    if (r0 == 7) {
        goto L154c;
    }
    r0 = fld(0x1c);
    r0 = r0 ^ 1;
    r4 = r0;
    if (fld(0x18) == 0) {
        goto L1538;
    }
    r6 = fld(0x00);
    r5 = fld(0x00) - 4;
    r6 = ldw(r6);
    r5 = ldw(r5);
    t = callr(rd32(0x8c0fc3f4u), r4, r5, r6, r7, param_fr4);
    if (t == 0) {
        fst(0x24, 0);
    }
    goto L154c;

L1538:
    r6 = fld(0x04);
    r7 = fld(0x2c);
    r5 = fld(0x0c);
    t = callr(rd32(0x8c0fc3f0u), r4, r5, r6, r7, param_fr4);
    if (t == 0) {
        fst(0x24, 0);
    }

L154c:
    r12 = fld(0x24);
    r0 = r11;
    if (r0 == 2) {
        goto L1588;
    }
    if (r0 == 3) {
        goto L15a8;
    }
    if (r0 == 4) {
        goto L15cc;
    }
    if (r0 == 5) {
        goto L15e0;
    }
    if (r0 == 6) {
        goto L15ee;
    }
    r5 = fld(0x08);
    r6 = fld(0x04);
    r7 = fld(0x14);
    r4 = r10;
    (void)callr(0x8c0710a0u, r4, r5, r6, r7, param_fr4);
    if (fld(0x24) != 0) {
        goto L157c;
    }
    (void)callr(0x8c075850u, r4, r5, r6, r7, param_fr4);

L157c:
    r5 = fld(0x14);
    r4 = fld(0x04);
    (void)callr(0x8c0757c8u, r4, r5, r6, r7, param_fr4);
    goto L15fa;

L1588:
    r4 = fld(0x04);
    r5 = fld(0x14);
    (void)callr(0x8c0757c8u, r4, r5, r6, r7, param_fr4);
    r5 = fld(0x10);
    r6 = fld(0x04);
    r7 = fld(0x14);
    r4 = fld(0x0c);
    (void)callr(0x8c0710a0u, r4, r5, r6, r7, param_fr4);
    if (fld(0x24) != 0) {
        goto L15fa;
    }
    (void)callr(0x8c075850u, r4, r5, r6, r7, param_fr4);
    goto L15fa;

L15a8:
    r13 = fld(0x04);
    r11 = fld(0x14);
    r5 = fld(0x08);
    r6 = r13;
    r7 = r11;
    r4 = r10;
    (void)callr(0x8c0710a0u, r4, r5, r6, r7, param_fr4);
    r5 = fld(0x10);
    r6 = r13;
    r7 = r11;
    r4 = fld(0x0c);
    (void)callr(0x8c0710a0u, r4, r5, r6, r7, param_fr4);
    r5 = r11;
    r4 = r13;
    (void)callr(0x8c0757c8u, r4, r5, r6, r7, param_fr4);
    goto L15fa;

L15cc:
    r5 = fld(0x14);
    r6 = r10;
    r7 = fld(0x08);
    r4 = fld(0x04);
    (void)callr(0x8c0710a0u, r4, r5, r6, r7, param_fr4);
    if (fld(0x24) != 0) {
        goto L15e0;
    }
    (void)callr(0x8c075850u, r4, r5, r6, r7, param_fr4);

L15e0:
    r5 = fld(0x14);
    r6 = fld(0x0c);
    r7 = fld(0x10);
    r4 = fld(0x04);
    (void)callr(0x8c0710a0u, r4, r5, r6, r7, param_fr4);
    goto L15fa;

L15ee:
    r5 = fld(0x14);
    r6 = r10;
    r7 = fld(0x08);
    r4 = fld(0x04);
    (void)callr(0x8c0710a0u, r4, r5, r6, r7, param_fr4);
    r12 = 1;

L15fa:
    cnt = fld(0x28) - 1;
    fst(0x28, cnt);
    if (cnt != 0) {
        goto L1612;
    }
    goto L1604;

L1604:
    wr32(r14 - 0x40u, 0xf0000000u);
    goto Lepi;

L1612:
    fst(0x1c, fld(0x1c) ^ 1);
    fst(0x20, fld(0x20) + 8);
    p = fld(0x00) + 4;
    fst(0x00, p);
    tmp = fld(0x04);
    r10 = fld(0x0c);
    fst(0x0c, tmp);
    fst(0x04, fld(0x2c));
    tmp = fld(0x10);
    r4 = fld(0x08);
    fst(0x08, tmp);
    fst(0x10, fld(0x14));
    fst(0x14, r4);
    if (r12 == 0) {
        goto L165c;
    }
    wr32(r14 - 0x40u, 0xf0000000u);
    if (fld(0x24) != 0) {
        goto L168c;
    }
    if (fld(0x18) == 7) {
        goto L168c;
    }
    goto L148a;

L165c:
    if (fld(0x18) != 0) {
        goto L148a;
    }
    goto L1348;

Lepi:
    return;
}
