#include "tc_rt.h"

/* Correctly rounded single-precision square root, built from f32 operations only.
 * fsqrt is not a runtime helper, so the root is refined with an exact residual
 * (Dekker product) starting from sh4_fsrra. */
static f32 fsqrt_rn(f32 x)
{
    f32 y;
    f32 c;
    f32 yh;
    f32 yl;
    f32 p;
    f32 e;
    f32 r;
    f32 z;
    s32 i;

    if (!(x > 0.0f)) {
        if (x < 0.0f) {
            /* Invalid operation: positive quiet NaN (0x7fc00000), built at run time. */
            z = x * 0.0f;
            return -(z / z);
        }
        return x;
    }
    y = x * sh4_fsrra(x);
    for (i = 0; i < 3; i++) {
        c = 4097.0f * y;
        yh = c - (c - y);
        yl = y - yh;
        p = y * y;
        e = (((yh * yh) - p) + ((2.0f * yh) * yl)) + (yl * yl);
        r = (x - p) - e;
        y = y + r / (2.0f * y);
    }
    return y;
}

static TcArgs args_rr(u32 r4, u32 r5)
{
    TcArgs a;
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = 0u;
    a.r[3] = 0u;
    a.fr[0] = 0.0f;
    a.fr[1] = 0.0f;
    a.fr[2] = 0.0f;
    a.fr[3] = 0.0f;
    a.fr[4] = 0.0f;
    a.fr[5] = 0.0f;
    a.fr[6] = 0.0f;
    a.fr[7] = 0.0f;
    return a;
}

static TcArgs args_fr(f32 fr4)
{
    TcArgs a;
    a.r[0] = 0u;
    a.r[1] = 0u;
    a.r[2] = 0u;
    a.r[3] = 0u;
    a.fr[0] = fr4;
    a.fr[1] = 0.0f;
    a.fr[2] = 0.0f;
    a.fr[3] = 0.0f;
    a.fr[4] = 0.0f;
    a.fr[5] = 0.0f;
    a.fr[6] = 0.0f;
    a.fr[7] = 0.0f;
    return a;
}

f32 fn_8c019f7c(u32 param_r4, s32 param_r5)
{
    TcArgs args;
    u32 p = param_r4;
    u32 q = (u32)param_r5;
    /* Frame base: entry r15 (0x8cffe000) minus pushed r13/PR and the 0x44 frame. */
    u32 f = 0x8cffe000u - 0x4cu;
    f32 x1;
    f32 x2;
    f32 x3;
    f32 x4;
    f32 x5;
    f32 x6;
    f32 v0;
    f32 v1;
    f32 v2;
    f32 c;
    f32 g;
    f32 l1;
    f32 l2;
    f32 a;
    f32 t;
    f32 res;

    wrf32(f + 0x34u, rdf32(p + 8u));
    wrf32(f + 0x30u, rdf32(p + 4u));
    wrf32(f + 0x2cu, 0.0f);
    wrf32(f + 0x40u, rdf32(q + 8u));
    wrf32(f + 0x3cu, rdf32(q + 4u));
    wrf32(f + 0x38u, 0.0f);

    args = args_rr(p, q);
    x1 = tc_callf(0x8c019f46u, &args);
    wrf32(f + 0xcu, x1);
    wrf32(f + 0x28u, 1.0f);
    wrf32(f + 0x24u, 0.0f);
    wrf32(f + 0x20u, 0.0f);

    v0 = rdf32(p);
    v1 = rdf32(p + 4u);
    v2 = rdf32(p + 8u);
    wrf32(f + 0x1cu, -v2);
    wrf32(f + 0x18u, -v1);
    wrf32(f + 0x14u, -v0);

    args = args_rr(f + 0x20u, f + 0x14u);
    x2 = tc_callf(0x8c019f46u, &args);
    wrf32(f, x2);

    args = args_rr(f + 0x2cu, 0u);
    x3 = tc_callf(0x8c0612e4u, &args);
    c = fsqrt_rn(x3);
    wrf32(f + 0x10u, c);

    args = args_fr(rdf32(f));
    x4 = tc_callf(0x8c06824cu, &args);

    c = rdf32(f + 0x10u);
    wrf32(f + 8u, c * x4);

    args = args_rr(f + 0x38u, 0u);
    x5 = tc_callf(0x8c0612e4u, &args);
    g = fsqrt_rn(x5);
    wrf32(f + 4u, g);

    l1 = rdf32(0x8c01a174u);
    if (l1 > rdf32(f + 4u)) {
        wrf32(f + 4u, l1);
    }

    if (rdf32(f + 8u) > rdf32(f + 4u)) {
        a = rdf32(f);
        l2 = rdf32(0x8c01a178u);
        res = l2 - a;
    } else {
        a = rdf32(f);
        wrf32(f - 4u, -a);
        args = args_fr(rdf32(f + 8u) / rdf32(f + 4u));
        x6 = tc_callf(0x8c067f90u, &args);
        t = rdf32(f - 4u) + x6;
        l2 = rdf32(0x8c01a178u);
        res = t + l2;
    }

    return res - rdf32(f + 0xcu);
}
