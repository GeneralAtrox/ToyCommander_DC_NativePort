#include "tc_rt.h"

static void clear_args(TcArgs *a)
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

static void fill_stack(TcArgs *a, u32 sp)
{
    u32 i;
    for (i = 0; i < 8; i++) {
        a->s[i] = rd32(sp + 4u * i);
    }
}

static f32 abs_f32(f32 x)
{
    if (x < 0.0f) {
        return -x;
    }
    return x;
}

u32 fn_8c092ea0(u32 param_2, u32 param_3, u32 param_4, u32 param_5)
{
    TcArgs a;
    u32 sp = 0x8cffe000u - 0x38u;
    f32 bv;
    f32 cv;
    f32 dv;
    f32 cd;
    f32 q;
    f32 kc;

    wr32(sp + 4u, param_3);
    wr32(sp + 0xcu, param_4);

    /* call 0x8c0924f4(sp+0x1c, param_3, param_2) */
    clear_args(&a);
    a.r[0] = sp + 0x1cu;
    a.r[1] = param_3;
    a.r[2] = param_2;
    a.r[3] = param_5;
    fill_stack(&a, sp);
    (void)tc_call(0x8c0924f4u, &a);

    /* call 0x8c0612cc(sp+0x1c, param_5) -> fr0 stored at sp+8 */
    clear_args(&a);
    a.r[0] = sp + 0x1cu;
    a.r[1] = param_5;
    a.r[2] = param_2;
    a.r[3] = param_5;
    fill_stack(&a, sp);
    bv = tc_callf(0x8c0612ccu, &a);
    wrf32(sp + 8u, bv);

    /* call 0x8c0612cc(param_4, param_5) -> fr0 stored at sp-4 */
    clear_args(&a);
    a.r[0] = param_4;
    a.r[1] = param_5;
    a.r[2] = param_2;
    a.r[3] = param_5;
    fill_stack(&a, sp);
    cv = tc_callf(0x8c0612ccu, &a);
    wrf32(sp - 4u, cv);

    /* call 0x8c0612cc(param_2, param_5), with r15 = sp-4 */
    clear_args(&a);
    a.r[0] = param_2;
    a.r[1] = param_5;
    a.r[2] = param_2;
    a.r[3] = param_5;
    fill_stack(&a, sp - 4u);
    dv = tc_callf(0x8c0612ccu, &a);

    cd = rdf32(sp - 4u) - dv;
    wrf32(sp, cd);

    bv = rdf32(sp + 8u);
    kc = rdf32(0x8c09303cu);
    if (kc > abs_f32(bv)) {
        return (rdf32(sp) > 0.0f) ? 0u : 1u;
    }

    q = rdf32(sp) / bv;
    if (0.0f > q || q > 1.0f) {
        return (rdf32(sp) > 0.0f) ? 0u : 1u;
    }

    /* call 0x8c092514(q, sp+0x10, param_2, sp+0x1c) */
    clear_args(&a);
    a.fr[0] = q;
    a.r[0] = sp + 0x10u;
    a.r[1] = param_2;
    a.r[2] = sp + 0x1cu;
    a.r[3] = param_5;
    fill_stack(&a, sp);
    (void)tc_call(0x8c092514u, &a);

    if (rdf32(sp) > 0.0f) {
        u32 t1 = rd32(sp + 0x10u);
        u32 p3 = rd32(sp + 4u);
        u32 t0 = rd32(sp + 0x14u);
        wr32(p3, t1);
        wr32(p3 + 4u, t0);
        t1 = rd32(sp + 0x18u);
        wr32(p3 + 8u, t1);
    } else {
        u32 t3 = rd32(sp + 0x10u);
        u32 t1 = rd32(sp + 0x14u);
        wr32(param_2, t3);
        wr32(param_2 + 4u, t1);
        t3 = rd32(sp + 0x18u);
        wr32(param_2 + 8u, t3);
    }
    return 0u;
}
