#include "tc_rt.h"

/* Stack-argument words s[0..7] at the call: the guest words at sp, sp+4, ..., sp+28. */
static void fill_stack(TcArgs *a, u32 sp)
{
    u32 k;

    for (k = 0; k < 8; k++) {
        a->s[k] = rd32(sp + 4 * k);
    }
}

static u32 call_int(u32 target, u32 r4, u32 r5, u32 r6, u32 r7, u32 sp)
{
    TcArgs a;
    u32 k;

    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    for (k = 0; k < 8; k++) {
        a.fr[k] = 0.0f;
    }
    fill_stack(&a, sp);
    return tc_call(target, &a);
}

static f32 call_float(u32 target, f32 fr4, f32 fr5, u32 sp)
{
    TcArgs a;
    u32 k;

    for (k = 0; k < 4; k++) {
        a.r[k] = 0;
    }
    for (k = 0; k < 8; k++) {
        a.fr[k] = 0.0f;
    }
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    fill_stack(&a, sp);
    return tc_callf(target, &a);
}

/* mov.b @(...) load: sign-extended into 32 bits. */
static u32 rd8s(u32 addr)
{
    return (u32)(s32)(s8)rd8(addr);
}

void fn_8c04a268(void)
{
    u32 r15;
    u32 r8;
    u32 r12;
    u32 r13;
    u32 idx;
    u32 cnt;
    u32 r2;
    u32 r3;
    u32 r5;
    u32 r6;
    u32 r7;
    u32 t;
    u32 v;
    u32 w;
    u32 s;
    u32 fpul;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 f0;

    /* Prologue: 7 pushes and add #-0x18 leave r15 at 0x8cffe000 - 0x34.
     * The saved registers (r8..r13, PR) hold caller values, so they are not written here. */
    r15 = 0x8cffe000u - 0x34u;
    r8 = 0x8c0d99a8u;
    idx = rd32(0x8c0a7324u);
    r13 = r8 + idx * 0x24u;
    r12 = 0x8c0d90a8u + idx * 0x24u;
    cnt = 0x40u;
    goto L_5e4;

L_294:
    r3 = rd32(r12);
    r2 = rd32(r13);
    if (r3 == r2) goto L_2e2;
    if (rd8(r12 + 0x23) == 0) goto L_2b8;
    t = call_int(0x8c06920eu, rd32(0x8c0a7324u), 0, 0, 0, r15);
    if (t != 0) goto L_2b4;
    goto L_5f0;
L_2b4:
    wr8(r12 + 0x23, 0);
L_2b8:
    if (rd8(r12 + 0x22) == 0) goto L_2e2;
    t = call_int(0x8c068f18u, rd32(0x8c0a7324u), 0, 0, 0, r15);
    if (t != 0) goto L_2ce;
    goto L_5f0;
L_2ce:
    call_int(0x8c04eed8u, r12, 0x24u, 0, 0, r15);
    if (rd32(r13 + 0x4) != 0) goto L_2e2;
    wr8(0x8c0d9068u + rd32(0x8c0a7324u), 0);

L_2e2:
    if (rd8(r13 + 0x23) == 0) goto L_5c8;
    if (rd32(r12 + 0x18) == rd32(r13 + 0x18)) goto L_33a;

    /* 8c04a2fa: float scaling of the piVar8[4] phase value. */
    fpul = rd32(r13 + 0x10);
    fr4 = 1.0f;
    fr3 = (f32)(s32)fpul;
    wrf32(r15 + 0x10, fr3);
    fr3 = rdf32(0x8c04a4a0u);
    fr5 = rdf32(r13 + 0x18);
    fr5 = fr5 * fr3;
    fr4 = fr4 + fr4;
    f0 = call_float(0x8c082c0cu, fr4, fr5, r15);
    fr3 = rdf32(r15 + 0x10);
    fr3 = fr3 * f0;
    fr2 = 2147483648.0f;
    wrf32(r15 + 0x10, fr3);
    if (fr2 > fr3) goto L_32e;
    fr2 = fr2 + fr2;
    fr3 = fr3 - fr2;
L_32e:
    r3 = (u32)sh4_ftrc(fr3);
    wr32(r13 + 0x14, r3);
    fr3 = rdf32(r13 + 0x18);
    wrf32(r12 + 0x18, fr3);

L_33a:
    if (rd8(r13 + 0x22) == rd8(r12 + 0x22)) goto L_398;
    r6 = rd32(r13 + 0x8);
    r3 = rd32(r13 + 0xc);
    if ((s32)r3 < 2) goto L_35a;
    if (rd8(r12 + 0x21) == 0) goto L_35a;
    r6 = r6 - 3;
L_35a:
    r3 = rd32(r13 + 0x14);
    r15 -= 4;
    wr32(r15, r3);
    r5 = rd32(r13 + 0x4);
    r7 = rd32(r13 + 0xc);
    t = call_int(0x8c068b20u, rd32(0x8c0a7324u), r5, r6, r7, r15);
    r15 += 4;
    if (t != 0) goto L_372;
    goto L_5f0;

L_372:
    wr8(r12 + 0x22, 1);
    wr32(r12, rd32(r13));
    wr32(r12 + 0x4, rd32(r13 + 0x4));
    wr32(r12 + 0x8, rd32(r13 + 0x8));
    wr32(r12 + 0xc, rd32(r13 + 0xc));
    wr32(r12 + 0x10, rd32(r13 + 0x10));
    wr32(r12 + 0x14, rd32(r13 + 0x14));
    wr8(r12 + 0x1e, 0xff);
    wr8(r12 + 0x1f, 0xff);

L_398:
    if (rd32(r12 + 0x14) == rd32(r13 + 0x14)) goto L_3b4;
    t = call_int(0x8c068c50u, rd32(0x8c0a7324u), rd32(r13 + 0x14), 0, 0, r15);
    if (t != 0) goto L_3b0;
    goto L_5f0;
L_3b0:
    wr32(r12 + 0x14, rd32(r13 + 0x14));

L_3b4:
    if (rd16(r13 + 0x1c) != 0) goto L_44e;
    if (rd8(r13 + 0x23) == rd8(r12 + 0x23)) goto L_44e;
    wr32(r15 + 0x14, 0);
    wr32(r15, rd32(r12 + 0x8));
    r2 = rd32(r12 + 0xc);
    if (r2 == 0) {
        r3 = rd32(r15);
        wr32(r15, (u32)((s32)r3 >> 1));
    } else if (r2 == 2 || r2 == 3) {
        r3 = rd32(r15);
        wr32(r15, r3 << 1);
    }
    if (rd8(r13 + 0x21) == 0) goto L_3fa;
    wr32(r15, 0);
    goto L_40c;
L_3fa:
    if ((s32)rd32(r13 + 0xc) < 2) goto L_40c;
    wr32(r15, rd32(r15) - 2);
    wr32(r15 + 0x14, 4);

L_40c:
    r3 = rd32(r15);
    r15 -= 4;
    wr32(r15, r3);
    r2 = rd32(r15 + 0x18);
    r15 -= 4;
    wr32(r15, r2);
    r15 -= 4;
    wr32(r15, 0);
    r15 -= 4;
    wr32(r15, 0);
    r15 -= 4;
    wr32(r15, 0);
    r15 -= 4;
    wr32(r15, 0);
    r6 = rd8s(r13 + 0x1f);
    r5 = rd8s(r13 + 0x1e);
    t = call_int(0x8c0686a8u, rd32(0x8c0a7324u), r5, r6, 0, r15);
    r15 += 0x18;
    if (t != 0) goto L_436;
    goto L_5f0;

L_436:
    wr8(r12 + 0x21, rd8(r13 + 0x21));
    wr8(r12 + 0x1e, rd8(r13 + 0x1e));
    wr8(r12 + 0x1f, rd8(r13 + 0x1f));
    wr8(r12 + 0x23, 1);
    goto L_5c8;

L_44e:
    if (rd8(r13 + 0x21) == rd8(r12 + 0x21)) goto L_4d6;
    if (rd8(r13 + 0x21) == 0) goto L_4d0;
    wr32(r15, rd32(r12 + 0x8));
    r2 = rd32(r12 + 0xc);
    if (r2 == 0) {
        r3 = rd32(r15);
        wr32(r15, (u32)((s32)r3 >> 1));
    } else if (r2 == 2 || r2 == 3) {
        r3 = rd32(r15);
        wr32(r15, r3 << 1);
    }
    r2 = rd32(r15) - 2;
    r5 = r2;
    wr32(r15, r2);
    t = call_int(0x8c0691b2u, rd32(0x8c0a7324u), r5, 0, 0, r15);
    if (t != 0) goto L_4d0;
    goto L_5f0;

L_4d0:
    wr8(r12 + 0x21, rd8(r13 + 0x21));

L_4d6:
    if (rd8(r13 + 0x1e) == rd8(r12 + 0x1e)) goto L_4f6;
    t = call_int(0x8c0690ccu, rd32(0x8c0a7324u), rd8s(r13 + 0x1e), 0, 0, r15);
    if (t != 0) goto L_4f0;
    goto L_5f0;
L_4f0:
    wr8(r12 + 0x1e, rd8(r13 + 0x1e));

L_4f6:
    if (rd8(r13 + 0x1f) == rd8(r12 + 0x1f)) goto L_512;
    t = call_int(0x8c069150u, rd32(0x8c0a7324u), rd8s(r13 + 0x1f), 0, 0, r15);
    if (t == 0) goto L_5f0;
    wr8(r12 + 0x1f, rd8(r13 + 0x1f));

L_512:
    if (rd16(r13 + 0x1c) == 0) goto L_586;
    w = rd16(r13 + 0x1c);
    wr8(r15, (u8)w);
    s = (u32)(s32)(s8)(u8)w;
    r3 = s * 0x24u + r8;
    if (rd16(r3 + 0x1c) != 0) goto L_57a;

    /* 8c04a532: two 8c068982 calls, then 8c068a8e and 8c0689fc. */
    wr32(r15 + 0x4, 0);
    wr32(r15 + 0x8, 0);
    t = call_int(0x8c068982u, rd32(0x8c0a7324u), r15 + 0x4, r15 + 0x8, 0, r15);
    t = call_int(0x8c068982u, rd8s(r15), r15 + 0x4, r15 + 0x8, 0, r15);
    t = call_int(0x8c068a8eu, rd32(r15 + 0x4), rd32(r15 + 0x8), 0, 0, r15);
    if (t == 0) goto L_5f0;
    r6 = rd32(r15 + 0x8);
    r3 = rd8s(r13 + 0x21);
    r5 = rd32(r15 + 0x4);
    t = call_int(0x8c0689fcu, (r3 == 0) ? 0xffu : 0u, r5, r6, 0, r15);
    if (t == 0) goto L_5f0;

L_57a:
    wr8(r12 + 0x23, 1);
    wr16(r13 + 0x1c, 0);
    goto L_5c8;

L_586:
    if (rd8(r13 + 0x23) == rd8(r12 + 0x23)) goto L_5c8;
    r6 = (rd8(r13 + 0x21) == 0) ? 0xffu : 0u;
    t = call_int(0x8c06848au, rd32(0x8c0a7324u), 0, r6, 0, r15);
    if (t == 0) goto L_5f0;
    wr8(r12 + 0x23, 1);

L_5c8:
    if (rd32(0x8c0a7324u) != 0x3fu) goto L_5d6;
    r12 = 0x8c0d90a8u;
    wr32(0x8c0a7324u, 0);
    r13 = r8;
    goto L_5e0;
L_5d6:
    r13 += 0x24;
    r12 += 0x24;
    wr32(0x8c0a7324u, rd32(0x8c0a7324u) + 1);

L_5e0:
    cnt = rd32(r15 + 0xc) - 1;
L_5e4:
    wr32(r15 + 0xc, cnt);
    if ((s32)cnt <= 0) goto L_5f0;
    goto L_294;

L_5f0:
    if (rd32(r15 + 0xc) != 0) goto L_616;
    if (rd32(0x8c0a7320u) == rd32(0x8c0da2a8u)) goto L_616;
    v = rd32(0x8c0da2a8u);
    t = call_int(0x8c0698a8u, v, v, 0, 0, r15);
    if (t == 0) goto L_616;
    wr32(0x8c0a7320u, rd32(0x8c0da2a8u));

L_616:
    return;
}
