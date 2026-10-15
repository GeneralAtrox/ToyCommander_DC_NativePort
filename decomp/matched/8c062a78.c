#include "tc_rt.h"

/* Call to 0x8c06803c: r4 and r5 as the original sets them, fr4 as the float argument.
 * The callee's stack arguments are the words at sp+0..sp+28. */
static f32 call_8c06803c(u32 sp, u32 r4, u32 r5, f32 fr4)
{
    TcArgs args;
    u32 i;

    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = 0;
    args.r[3] = 0;
    args.fr[0] = fr4;
    for (i = 1; i < 8; i++) {
        args.fr[i] = 0.0f;
    }
    for (i = 0; i < 8; i++) {
        args.s[i] = rd32(sp + 4 * i);
    }
    for (i = 0; i < 4; i++) {
        args.rlo[i] = 0;
    }
    return tc_callf(0x8c06803cu, &args);
}

u32 fn_8c062a78(u32 param_2, s32 param_3)
{
    u32 sp = 0x8cffe000u - 0x38u;
    u32 p = param_2;
    u32 q = (u32)param_3;
    f32 res1;
    f32 res2;
    f32 res3;
    f32 res4;
    f32 res5;
    f32 res6;
    f32 res7;
    f32 res8;
    f32 res9;

    wr32(sp + 0x00, p);
    wr32(sp + 0x04, q + 0x18);
    wrf32(sp + 0x08, rdf32(q + 0x04));
    wrf32(sp + 0x0c, rdf32(q + 0x08));

    res1 = call_8c06803c(sp, q + 0x08, q + 0x18, rdf32(q));
    wrf32(sp + 0x10, res1);

    res2 = call_8c06803c(sp, q + 0x08, q + 0x18, rdf32(sp + 0x08));
    wrf32(sp + 0x14, res2);

    res3 = call_8c06803c(sp, q + 0x08, q + 0x18, rdf32(sp + 0x0c));
    wrf32(p + 0x08, res3);
    wrf32(p + 0x04, rdf32(sp + 0x14));
    wrf32(p + 0x00, rdf32(sp + 0x10));

    wrf32(sp + 0x1c, rdf32(q + 0x10));
    wrf32(sp + 0x20, rdf32(q + 0x14));
    res4 = call_8c06803c(sp, q + 0x14, q + 0x18, rdf32(q + 0x0c));
    wrf32(sp + 0x18, res4);

    res5 = call_8c06803c(sp, q + 0x14, q + 0x18, rdf32(sp + 0x1c));
    wrf32(sp + 0x24, res5);

    res6 = call_8c06803c(sp, q + 0x14, q + 0x18, rdf32(sp + 0x20));
    wrf32(p + 0x14, res6);
    wrf32(p + 0x10, rdf32(sp + 0x24));
    wrf32(p + 0x0c, rdf32(sp + 0x18));

    wrf32(sp + 0x28, rdf32(q + 0x1c));
    wrf32(sp + 0x2c, rdf32(q + 0x20));
    res7 = call_8c06803c(sp, q + 0x20, q + 0x18, rdf32(q + 0x18));
    wrf32(sp + 0x30, res7);

    res8 = call_8c06803c(sp, q + 0x20, q + 0x18, rdf32(sp + 0x28));
    wrf32(sp + 0x34, res8);

    res9 = call_8c06803c(sp, q + 0x20, q + 0x18, rdf32(sp + 0x2c));
    wrf32(p + 0x20, res9);
    wrf32(p + 0x1c, rdf32(sp + 0x34));
    wrf32(p + 0x18, rdf32(sp + 0x30));

    return p;
}
