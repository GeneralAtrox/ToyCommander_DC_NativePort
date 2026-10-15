#include "tc_rt.h"

s32 fn_8c04241a(s32 param_1, u32 param_2)
{
    TcArgs args = { { 0, 0, 0, 0 }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
    u32 p1 = (u32)param_1;
    /* r15 after sts.l PR,@-r15 and add #-0x20,r15 */
    u32 sp = 0x8cffe000u - 0x24u;
    f32 v;
    f32 w;
    f32 a;
    f32 b;
    f32 d;
    f32 ret1;
    f32 ret2;
    f32 ret3;
    f32 ret4;
    f32 c1;
    f32 c2;
    s32 fpul;
    s32 r4;

    /* 8c04241e..8c042438: build the local frame */
    v = rdf32(p1 + 0x20);
    w = rdf32(p1 + 8);
    wrf32(sp + 0x1c, v);
    wrf32(sp + 0x18, 0.0f);
    wrf32(sp + 0x14, w);

    /* 8c04243a..8c04244c */
    v = rdf32(param_2);
    w = rdf32(param_2 + 8);
    wrf32(sp + 0x10, w);
    wrf32(sp + 0x0c, 0.0f);
    wrf32(sp + 8, v);

    /* 8c04244e: call 8c0612e4(sp + 0x14) */
    args.r[0] = sp + 0x14;
    ret1 = tc_callf(0x8c0612e4u, &args);
    wrf32(sp, ret1);

    /* 8c042458: call 8c0612e4(sp + 8) */
    args.r[0] = sp + 8;
    ret2 = tc_callf(0x8c0612e4u, &args);
    wrf32(sp + 4, ret2);

    /* 8c042462..8c042468 */
    c1 = rdf32(0x8c0425c8u);
    v = rdf32(sp);
    if (!(v > c1)) {
        return 0;
    }

    /* 8c04246a..8c04246c */
    if (!(ret2 > c1)) {
        return 0;
    }

    /* 8c042476: call 8c0612cc(sp + 0x14, sp + 8) */
    args.r[0] = sp + 0x14;
    args.r[1] = sp + 8;
    ret3 = tc_callf(0x8c0612cc, &args);

    /* 8c04247c..8c042486 */
    a = rdf32(sp);
    b = rdf32(sp + 4);
    a = a * b;
    d = ret3;
    a = sh4_fsrra(a);
    d = d / a;

    /* 8c042488: call 8c067f90(fr4 = d) */
    args.fr[0] = d;
    ret4 = tc_callf(0x8c067f90, &args);

    /* 8c04248e..8c042492 */
    c2 = rdf32(0x8c0425b4u);
    ret4 = ret4 * c2;

    /* 8c042494..8c04249e */
    b = rdf32(sp + 0x10);
    a = rdf32(sp + 0x14);
    a = a * b;
    b = rdf32(sp + 8);

    /* 8c0424a2..8c0424a8 */
    fpul = sh4_ftrc(ret4);
    d = rdf32(sp + 0x1c);
    d = d * b;

    r4 = fpul;
    if (a > d) {
        r4 = (s32)(0u - (u32)fpul);
    }
    return r4;
}
