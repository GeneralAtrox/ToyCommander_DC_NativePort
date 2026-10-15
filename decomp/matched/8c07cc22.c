#include "tc_rt.h"

/* Stack push: r15 -= 4; @r15 = v. Returns the new r15. */
static u32 push32(u32 sp, u32 v)
{
    wr32(sp - 4u, v);
    return sp - 4u;
}

static void zero_args(TcArgs *t)
{
    u32 i;
    for (i = 0u; i < 4u; i++) {
        t->r[i] = 0u;
        t->rlo[i] = 0u;
    }
    for (i = 0u; i < 8u; i++) {
        t->fr[i] = 0.0f;
        t->s[i] = 0u;
    }
}

/* 0x8c07cbba: r4=a, r5, r6, r7; stack args s0 = @sp, s1 = @(4,sp). Returns f32 (ignored). */
static void call_bbb(u32 sp, u32 a, u32 r5, u32 r6, u32 r7)
{
    TcArgs t;
    zero_args(&t);
    t.r[0] = a;
    t.r[1] = r5;
    t.r[2] = r6;
    t.r[3] = r7;
    t.s[0] = rd32(sp);
    t.s[1] = rd32(sp + 4u);
    (void)tc_callf(0x8c07cbbau, &t);
}

static u32 call_simple(u32 target, u32 a, u32 r5, u32 r6)
{
    TcArgs t;
    zero_args(&t);
    t.r[0] = a;
    t.r[1] = r5;
    t.r[2] = r6;
    return tc_call(target, &t);
}

/* Path for key 0x10 / 0x100 (cc.. ccac). Always returns 1. */
static void path_x(u32 sp, u32 a, u32 r13, u32 c, u32 d, u32 f, u32 g)
{
    u32 f2 = f - (2u * g);

    sp = push32(sp, g);
    sp = push32(sp, f2);
    call_bbb(sp, a, r13, c + g, d);

    sp = push32(sp, g);
    r13 = r13 + 0x54u;
    sp = push32(sp, g);
    call_bbb(sp, a, r13, c, d);

    sp = push32(sp, g);
    r13 = r13 + 0x54u;
    sp = push32(sp, g);
    call_bbb(sp, a, r13, rd32(sp + 0x18u), d);
}

/* Path for key 0x800 / 0x8000 and the continuation after key 0x1000 (cd1c). Always returns 1. */
static void path_z(u32 sp, u32 a, u32 r13, u32 c, u32 d, u32 f, u32 g)
{
    u32 k;

    k = rd32(r13 + 0x14u);
    wr32(sp, k);
    if ((k & 0x30u) == 0u) {
        sp = push32(sp, g);
        sp = push32(sp, f - (2u * g));
        call_bbb(sp, a, r13, c + g, d);
    } else {
        sp = push32(sp, g - (2u * f));
        sp = push32(sp, f);
        call_bbb(sp, a, r13, c, d + f);
    }
    sp = sp + 8u;

    wr32(sp + 0xcu, k & 0x20u);
    wr32(sp + 0x8u, d - f + g);
    wr32(sp + 0x14u, k & 0x10u);
    wr32(sp + 0x10u, k & 0x8u);
    wr32(sp + 0x4u, c + f - g);

    r13 = r13 + 0x54u;
    if ((k & 0x20u) != 0u) {
        sp = push32(sp, f);
        sp = push32(sp, f);
        call_bbb(sp, a, r13, c, rd32(sp + 0x10u));
        sp = sp + 8u;
    } else if ((k & 0x10u) != 0u) {
        sp = push32(sp, f);
        sp = push32(sp, f);
        call_bbb(sp, a, r13, c, d);
        sp = sp + 8u;
    } else if ((k & 0x8u) != 0u) {
        sp = push32(sp, g);
        sp = push32(sp, g);
        call_bbb(sp, a, r13, c + f - g, d);
        sp = sp + 8u;
    } else {
        sp = push32(sp, g);
        sp = push32(sp, g);
        call_bbb(sp, a, r13, c, d);
        sp = sp + 8u;
    }

    r13 = r13 + 0x54u;
    if ((k & 0x20u) != 0u) {
        sp = push32(sp, f);
        sp = push32(sp, f);
        call_bbb(sp, a, r13, c, d);
        sp = sp + 8u;
        return;
    }
    if ((k & 0x10u) != 0u) {
        sp = push32(sp, f);
        sp = push32(sp, f);
        call_bbb(sp, a, r13, c, rd32(sp + 0x10u));
        sp = sp + 8u;
        return;
    }
    if ((k & 0x8u) != 0u) {
        sp = push32(sp, g);
        sp = push32(sp, g);
        call_bbb(sp, a, r13, c, d);
        sp = sp + 8u;
        return;
    }
    sp = push32(sp, g);
    sp = push32(sp, g);
    call_bbb(sp, a, r13, rd32(sp + 0xcu), d);
    sp = sp + 8u;
}

/* Path for key 8 (ce0e). Always returns 1. */
static void path_w(u32 sp, u32 a, u32 r13, u32 c, u32 d, u32 f, u32 g)
{
    f32 fr3 = rdf32(0x8c07cec8u);
    f32 fr2 = rdf32(r13 + 0x34u);
    u32 k2;
    u32 k3;

    if (fr2 == fr3) {
        k2 = rd32(r13 + 0x14u);
        if ((k2 & 8u) != 0u) {
            sp = push32(sp, g);
            sp = push32(sp, f - g);
            call_bbb(sp, a, r13, c, d);
        } else {
            sp = push32(sp, g);
            sp = push32(sp, f - g);
            call_bbb(sp, a, r13, c + g, d);
        }
        r13 = r13 + 0x54u;
        k3 = rd32(r13 + 0x14u);
        sp = sp + 8u;
        if ((k3 & 8u) == 0u) {
            sp = push32(sp, g);
            sp = push32(sp, g);
            call_bbb(sp, a, r13, c, d);
        } else {
            sp = push32(sp, g);
            sp = push32(sp, g);
            call_bbb(sp, a, r13, rd32(sp + 8u), d);
        }
    } else {
        sp = push32(sp, g);
        sp = push32(sp, f);
        call_bbb(sp, a, r13, c, d);
    }
}

/* Default path (ce72). Always returns 1. */
static void path_v(u32 sp, u32 a, u32 r13, u32 c, u32 d, u32 f, u32 g)
{
    sp = push32(sp, g);
    sp = push32(sp, f);
    call_bbb(sp, a, r13, c, d);
}

u32 fn_8c07cc22(u32 param_1, u32 param_2, s32 param_3, s32 param_4, s32 param_5, s32 param_6)
{
    u32 a = param_1;
    u32 b = param_2;
    u32 c = (u32)param_3;
    u32 d = (u32)param_4;
    u32 f = (u32)param_5;
    u32 g = (u32)param_6;
    u32 sp = 0x8cffe000u - 0x34u;
    u32 r13;
    u32 key;
    u32 ret;

    wr32(sp + 4u, b);
    r13 = call_simple(0x8c077098u, a, b, 0u);
    if (r13 == 0u) {
        return 0u;
    }
    wr32(sp, c + f - g);
    key = rd32(r13 + 0x10u);

    if (key == 0x10u || key == 0x100u) {
        path_x(sp, a, r13, c, d, f, g);
        return 1u;
    }
    if (key == 0x1000u) {
        ret = call_simple(0x8c0770b8u, a, rd32(sp + 4u), 0x800u);
        wr32(sp, ret);
        if (ret != 0u) {
            f = f - 1u;
        }
        sp = push32(sp, g);
        sp = push32(sp, f);
        call_bbb(sp, a, r13, c, d);
        sp = sp + 8u;
        (void)call_simple(0x8c076b72u, a, r13, 0u);
        if (ret == 0u) {
            return 1u;
        }
        c = c + f;
        r13 = ret;
        f = 1u;
        path_z(sp, a, r13, c, d, f, g);
        return 1u;
    }
    if (key == 0x800u || key == 0x8000u) {
        path_z(sp, a, r13, c, d, f, g);
        return 1u;
    }
    if (key == 8u) {
        path_w(sp, a, r13, c, d, f, g);
        return 1u;
    }
    path_v(sp, a, r13, c, d, f, g);
    return 1u;
}
