#include "tc_rt.h"

/* Sign-extended byte load (mov.b @rN,rM). */
static u32 sx8(u32 addr)
{
    s32 v = (s32)rd8(addr);
    if (v >= 128) {
        v = v - 256;
    }
    return (u32)v;
}

/* Stack words at @(0,r15)..@(28,r15) at the call. r15 is the frame base 0x8cffdfd4. */
static void stack_words(TcArgs *a)
{
    u32 sp = 0x8cffdfd4u;
    a->s[0] = rd32(sp);
    a->s[1] = rd32(sp + 4u);
    a->s[2] = rd32(sp + 8u);
    a->s[3] = rd32(sp + 12u);
    a->s[4] = rd32(sp + 16u);
    a->s[5] = rd32(sp + 20u);
    a->s[6] = rd32(sp + 24u);
    a->s[7] = rd32(sp + 28u);
}

/* Call with r4 = a0 only. */
static u32 call_1(u32 target, u32 a0)
{
    TcArgs a = {{0u, 0u, 0u, 0u},
                {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
                {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u},
                {0u, 0u, 0u, 0u}};
    a.r[0] = a0;
    stack_words(&a);
    return tc_call(target, &a);
}

/* Call with r4 = a0, r5 = a1. */
static u32 call_2(u32 target, u32 a0, u32 a1)
{
    TcArgs a = {{0u, 0u, 0u, 0u},
                {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
                {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u},
                {0u, 0u, 0u, 0u}};
    a.r[0] = a0;
    a.r[1] = a1;
    stack_words(&a);
    return tc_call(target, &a);
}

/* Call 8c067c64: takes r0 and r1 (SHC-style helper). */
static u32 call_rlo(u32 target, u32 r0v, u32 r1v)
{
    TcArgs a = {{0u, 0u, 0u, 0u},
                {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
                {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u},
                {0u, 0u, 0u, 0u}};
    a.rlo[0] = r0v;
    a.rlo[1] = r1v;
    stack_words(&a);
    return tc_call(target, &a);
}

u32 fn_8c06e6f0(u32 param_1, u32 param_2, s32 param_3)
{
    const u32 sp = 0x8cffdfd4u;
    u32 r8 = 0u;
    u32 r9 = 0u;
    u32 r10 = 0u;
    u32 r12 = 0u;
    u32 r13 = 0u;
    u32 r4 = 0u;
    u32 r2 = 0u;
    u32 t = 0u;
    u32 arr = 0u;
    u32 cond = 0u;

    wr32(sp + 8u, param_1);
    wr32(sp + 4u, (u32)param_3);
    r10 = param_2;
    r13 = call_1(0x8c04f0ccu, 0x10u);
    if (r13 == 0u) {
        return r13;
    }

    wr32(sp, 0u);
    if (rd32(sp + 8u) != 0u) {
        t = call_1(0x8c068320u, rd32(sp + 8u));
        wr32(sp, t);
    }
    if ((s32)rd32(sp) <= 0) {
        (void)call_1(0x8c04f102u, r13);
        return 0u;
    }

    if ((s32)rd32(sp + 4u) > 0) {
        r4 = call_rlo(0x8c067c64u, rd32(sp + 4u), rd32(sp));
    } else {
        r4 = 0u;
    }
    r2 = rd32(sp);
    r4 = r4 + r2;
    r4 = r4 + 1u;
    t = call_1(0x8c04f0ccu, r4);
    wr32(r13, t);
    if (t == 0u) {
        (void)call_1(0x8c04f102u, r13);
        return 0u;
    }

    wr32(r13 + 8u, 1u);
    r8 = 0u;
    r12 = rd32(sp + 8u);
    if (r10 == 0u) {
        r10 = 0x8c0a26f4u;
    }
    r9 = rd32(sp) + rd32(sp + 8u);
    if (r12 >= r9) {
        goto L_7ca;
    }

L_774:
    t = call_2(0x8c068304u, r10, sx8(r12));
    if (t != 0u) {
        goto L_78c;
    }
    if ((s32)rd32(sp + 4u) <= 0) {
        goto L_7c2;
    }
    if ((s32)r8 < (s32)rd32(sp + 4u)) {
        goto L_7c2;
    }

L_78c:
    r8 = 0u;
    if (r12 >= r9) {
        goto L_7c6;
    }
    t = call_2(0x8c068304u, r10, sx8(r12));
    if (t == 0u) {
        goto L_7b0;
    }

L_79e:
    r12 = r12 + 1u;
    if (r12 >= r9) {
        goto L_7c6;
    }
    t = call_2(0x8c068304u, r10, sx8(r12));
    if (t != 0u) {
        goto L_79e;
    }

L_7b0:
    if (r12 >= r9) {
        goto L_7c6;
    }
    if (rd8(r12) == 0u) {
        goto L_7c6;
    }
    wr32(r13 + 8u, rd32(r13 + 8u) + 1u);
    goto L_7c6;

L_7c2:
    r8 = r8 + 1u;
    r12 = r12 + 1u;

L_7c6:
    if (r12 < r9) {
        goto L_774;
    }

L_7ca:
    t = call_1(0x8c04f0ccu, rd32(r13 + 8u) << 2);
    wr32(r13 + 4u, t);
    if (t != 0u) {
        goto L_7de;
    }
    (void)call_1(0x8c04f102u, rd32(r13));
    (void)call_1(0x8c04f102u, r13);
    return 0u;

L_7de:
    t = rd32(r13);
    r8 = 1u;
    wr32(sp, t);
    arr = rd32(r13 + 4u);
    r2 = rd32(sp);
    r12 = rd32(sp + 8u);
    wr32(arr, r2);
    wr32(r13 + 12u, 0u);
    cond = (r12 >= r9);
    wr32(sp + 8u, 0u);
    if (cond) {
        goto L_8a0;
    }
    if (r8 > rd32(r13 + 8u)) {
        goto L_8a0;
    }

L_7fa:
    t = call_2(0x8c068304u, r10, sx8(r12));
    if (t != 0u) {
        goto L_814;
    }
    if ((s32)rd32(sp + 4u) <= 0) {
        goto L_886;
    }
    if ((s32)rd32(sp + 8u) < (s32)rd32(sp + 4u)) {
        goto L_886;
    }

L_814:
    cond = (r12 >= r9);
    wr32(sp + 8u, 0u);
    t = rd32(sp) + 1u;
    wr32(sp, t);
    wr8(t - 1u, (u8)0u);
    if (cond) {
        goto L_840;
    }
    t = call_2(0x8c068304u, r10, sx8(r12));
    if (t == 0u) {
        goto L_840;
    }

L_82e:
    r12 = r12 + 1u;
    if (r12 >= r9) {
        goto L_840;
    }
    t = call_2(0x8c068304u, r10, sx8(r12));
    if (t != 0u) {
        goto L_82e;
    }

L_840:
    if (rd8(r12) == 0u) {
        goto L_85a;
    }
    if (r8 >= rd32(r13 + 8u)) {
        goto L_85a;
    }
    arr = rd32(r13 + 4u);
    wr32(arr + (r8 << 2), rd32(sp));
    wr8(rd32(sp), (u8)0u);

L_85a:
    r4 = (r8 - 1u) << 2;
    wr32(sp + 12u, r4);
    t = call_1(0x8c068320u, rd32(rd32(r13 + 4u) + r4));
    if (rd32(r13 + 12u) > t) {
        t = rd32(r13 + 12u);
    } else {
        t = call_1(0x8c068320u, rd32(rd32(r13 + 4u) + rd32(sp + 12u)));
    }
    wr32(r13 + 12u, t);
    r8 = r8 + 1u;
    goto L_896;

L_886:
    r2 = rd32(sp) + 1u;
    wr32(sp, r2);
    wr8(r2 - 1u, rd8(r12));
    r12 = r12 + 1u;
    wr32(sp + 8u, rd32(sp + 8u) + 1u);

L_896:
    if (r12 >= r9) {
        goto L_8a0;
    }
    if (!(r8 > rd32(r13 + 8u))) {
        goto L_7fa;
    }

L_8a0:
    wr8(rd32(sp), (u8)0u);
    if (r8 > rd32(r13 + 8u)) {
        return r13;
    }
    r4 = (r8 - 1u) << 2;
    wr32(sp + 4u, r4);
    t = call_1(0x8c068320u, rd32(rd32(r13 + 4u) + r4));
    if (rd32(r13 + 12u) > t) {
        t = rd32(r13 + 12u);
    } else {
        t = call_1(0x8c068320u, rd32(rd32(r13 + 4u) + rd32(sp + 4u)));
    }
    wr32(r13 + 12u, t);
    return r13;
}
