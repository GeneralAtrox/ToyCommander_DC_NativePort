#include "tc_rt.h"

/* Exact f32 constant from its bit pattern (no double involved). */
static f32 f32_from_bits(u32 bits)
{
    union {
        u32 u;
        f32 f;
    } v;
    v.u = bits;
    return v.f;
}

void fn_8c0710a0(u32 param_1, u32 param_2, u32 param_3, u32 param_r5)
{
    TcArgs a = {0};
    u32 r14 = sh4_r(14);
    u32 r13 = sh4_r(13);
    u32 base = 0x8cffe000u;
    f32 eps;
    f32 g1;
    f32 g2;
    f32 p1_0;
    f32 p1_1;
    f32 p1_2;
    f32 p2_0;
    f32 p2_1;
    f32 p2_2;
    f32 d;
    f32 ad;
    f32 t;
    f32 s;
    f32 x;
    f32 bb;
    f32 cc;
    f32 dd;
    f32 v1;
    f32 v2;
    f32 w1;
    f32 w2;
    f32 gc;

    /* prologue: mov.l r13,@-r15 ; sts.l PR,@-r15 ; add #-8,r15 ; mov.l r7,@(4,r15) */
    wr32(base - 4u, r13);
    wr32(base - 12u, param_3);

    eps = f32_from_bits(0x358637bdu);
    g2 = rdf32(0x8c0fd600u);
    g1 = rdf32(0x8c0fd5fcu);
    p2_0 = rdf32(param_2);
    p1_0 = rdf32(param_1);
    d = p1_0 - p2_0;
    ad = (d < 0.0f) ? -d : d;

    if (ad > eps) {
        t = rdf32(param_1);
        t = t - g1;
        s = t / d;
    } else {
        s = 1.0f;
    }

    p2_1 = rdf32(param_2 + 4u);
    p1_1 = rdf32(param_1 + 4u);
    p2_2 = rdf32(param_2 + 8u);
    p1_2 = rdf32(param_1 + 8u);

    x = p2_1 * p2_0;
    bb = x - p1_1;
    cc = p2_2 * p2_0;
    v1 = s * bb + p1_1;
    dd = cc - p1_2;
    w1 = v1 * g2;
    v2 = s * dd + p1_2;
    w2 = v2 * g2;

    wrf32(r14 + 0u, g1);
    wrf32(r14 + 12u, g2);
    wrf32(r14 + 4u, w1);
    wrf32(r14 + 8u, w2);
    wrf32(base - 16u, s);

    a.r[0] = r14;
    a.r[1] = param_r5;
    a.r[2] = param_3;
    a.fr[0] = s;
    (void)tc_call(0x8c074e84u, &a);

    wr32(r14, 0xe0000000u);
    gc = rdf32(0x8c0fc3b0u);
    wrf32(r14 + 32u, gc);
    sh4_set_r(14, r14 + 64u);
}
