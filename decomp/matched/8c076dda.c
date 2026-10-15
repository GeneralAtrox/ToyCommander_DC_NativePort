#include "tc_rt.h"

static void targs_clear(TcArgs *a)
{
    u32 i;
    for (i = 0; i < 4; i++) {
        a->r[i] = 0;
        a->rlo[i] = 0;
    }
    for (i = 0; i < 8; i++) {
        a->fr[i] = 0.0f;
        a->s[i] = 0;
    }
}

static void targs_stack(TcArgs *a, u32 sp)
{
    u32 i;
    for (i = 0; i < 8; i++) {
        a->s[i] = rd32(sp + 4u * i);
    }
}

u32 fn_8c076dda(u32 param_1, u32 param_2, s32 param_3, u32 param_4, s32 param_5, u32 param_6, u32 param_7, u32 param_8, u32 param_9, u32 param_10, u32 param_11, u32 param_12)
{
    TcArgs a;
    u32 e;
    u32 f;
    u32 p3;
    u32 r13;
    u32 r12;
    u32 r2;
    u32 r4v;
    u32 r5v;
    u32 t;
    u32 p5m;
    u32 u;

    e = 0x8cffe000u;
    f = e - 0x28u;
    p3 = (u32)param_3;

    /* frame stores at entry: mov.l r6,@(0x8,r15); mov.l r7,@(0x4,r15) */
    wr32(f + 8u, p3);
    wr32(f + 4u, param_4);

    /* call 0x8c04f0cc(0x38) */
    targs_clear(&a);
    a.r[0] = 0x38u;
    a.r[1] = param_2;
    a.r[2] = p3;
    a.r[3] = param_4;
    targs_stack(&a, f);
    r13 = tc_call(0x8c04f0ccu, &a);
    if (r13 == 0u) {
        return 0u;
    }

    wr32(r13 + 0u, param_1);
    wr32(r13 + 4u, param_9);
    wr32(r13 + 0xcu, param_10);
    wr32(r13 + 0x8u, 0u);
    wr32(r13 + 0x34u, 0u);
    wr32(r13 + 0x18u, 0u);
    wr32(r13 + 0x14u, 0u);
    wr32(r13 + 0x10u, 0u);
    wr32(r13 + 0x2cu, param_11);
    wr32(r13 + 0x30u, 0xffffffffu);

    t = param_7 & 0x00100000u;
    wr32(f, t);
    if (t != 0u) {
        wr32(e, (u32)param_5 - 1u);
    }

    /* call 0x8c07963c(p1, [f+0xc], p3, p6; s0 = p6) */
    /* push p6 (mov.l r3,@-r15), so the loads below see r15 = f-4 */
    wr32(f - 4u, param_6);
    targs_clear(&a);
    a.r[0] = param_1;
    a.r[1] = rd32(f + 0x8u);
    a.r[2] = rd32(f + 0x4u);
    a.r[3] = rd32(e);
    targs_stack(&a, f - 4u);
    r12 = tc_call(0x8c07963cu, &a);

    r2 = rd32(f + 0x30u) & 0xffefffffu;
    r2 = r2 | 0x80820202u;
    wr32(r12 + 0x14u, r2);

    /* call 0x8c079824(r12, p8) */
    targs_clear(&a);
    a.r[0] = r12;
    a.r[1] = param_8;
    a.r[2] = p3;
    a.r[3] = param_6;
    targs_stack(&a, f);
    (void)tc_call(0x8c079824u, &a);

    wr32(r12 + 0x1cu, param_2);
    wr32(r12 + 0x10u, 0x1000u);
    wr32(r12 + 0x20u, r13);
    wr32(r12 + 0x38u, param_11);
    wr32(r12 + 0x40u, param_11);
    wr32(r12 + 0x3cu, param_12);
    wr32(r12 + 0x44u, param_12);

    t = rd32(f);
    if (t != 0u) {
        wr32(f - 4u, rd32(f + 0x44u));
        wr32(f - 8u, param_11);
        u = rd32(r13 + 0xcu) - rd32(r13 + 0x1cu);
        wr32(f - 12u, u);
        wr32(f - 16u, 0u);
        wr32(f - 20u, 1u);
        wr32(f - 24u, r13 + 0x18u);
        wr32(f - 28u, 0x8c0a278cu);
        wr32(f - 32u, 0x01400010u);
        wr32(f - 36u, rd32(f + 0x2cu));
        wr32(f - 40u, 1u);

        /* call 0x8c079c1e(p1, p2, p3 + [f+0x28], p4; stack s0..s7) */
        p5m = rd32(e);
        targs_clear(&a);
        a.r[0] = param_1;
        a.r[1] = param_2;
        a.r[2] = p3 + p5m;
        a.r[3] = rd32(f + 0x4u);
        targs_stack(&a, f - 40u);
        (void)tc_call(0x8c079c1eu, &a);

        /* call 0x8c0770b8(p1, p2, 2048) */
        targs_clear(&a);
        a.r[0] = param_1;
        a.r[1] = param_2;
        a.r[2] = 2048u;
        a.r[3] = param_4;
        targs_stack(&a, f);
        r4v = tc_call(0x8c0770b8u, &a);
        if (r4v != 0u) {
            r2 = rd32(r4v + 0x14u);
            wr32(r4v + 0x14u, r2 & 0x7fffffffu);
        }
    }

    /* call 0x8c0770b8(p1, p2, 4096) */
    targs_clear(&a);
    a.r[0] = param_1;
    a.r[1] = param_2;
    a.r[2] = 4096u;
    a.r[3] = param_4;
    targs_stack(&a, f);
    r5v = tc_call(0x8c0770b8u, &a);

    /* bsr 0x8c076b72(p1, r0) */
    targs_clear(&a);
    a.r[0] = param_1;
    a.r[1] = r5v;
    targs_stack(&a, f);
    (void)tc_call(0x8c076b72u, &a);

    return r13;
}
