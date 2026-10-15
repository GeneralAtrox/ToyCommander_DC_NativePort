#include "tc_rt.h"

f32 fn_8c04273c(u32 param_r4, u32 param_r5, u32 param_r6)
{
    /* sp = r15 after sts.l PR,@-r15 and add #-0x2c,r15 (frame of 0x30 bytes). */
    u32 sp = 0x8cffe000u - 0x30u;
    TcArgs args = { { 0u, 0u, 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
    u32 pa;
    u32 pb;
    f32 f1;
    f32 f2;
    f32 f3;
    f32 f4;
    f32 f5;
    f32 f6;
    f32 f7;
    f32 f8;
    f32 f9;
    f32 f10;
    f32 fr0_call3;
    f32 fr0_call4;

    wr32(sp + 0x4u, param_r4);
    wr32(sp, param_r5);

    pa = param_r6;
    pb = param_r5;

    f9 = rdf32(pa);
    pa += 4u;
    f7 = rdf32(pb);
    pb += 4u;
    f8 = rdf32(pa);
    pa += 4u;
    f6 = rdf32(pb);
    pb += 4u;
    f9 = f9 - f7;
    f5 = rdf32(pa);
    f4 = rdf32(pb);
    f8 = f8 - f6;
    f5 = f5 - f4;
    f3 = 0.0f;
    wrf32(sp + 0x1cu, f5);
    wrf32(sp + 0x18u, f8);
    wrf32(sp + 0x14u, f9);
    wrf32(sp + 0x1cu, f3);

    args.r[0] = sp + 0x14u;
    args.r[1] = sp + 0x14u;
    args.r[2] = pb;
    args.r[3] = param_r5;
    (void)tc_call(0x8c061318u, &args);

    pa = rd32(sp);
    pb = rd32(sp + 0x4u);

    f8 = rdf32(pa);
    pa += 4u;
    f7 = rdf32(pb);
    pb += 4u;
    f9 = rdf32(pa);
    pa += 4u;
    f6 = rdf32(pb);
    pb += 4u;
    f8 = f8 - f7;
    f5 = rdf32(pa);
    pa = sp;
    f4 = rdf32(pb);
    f9 = f9 - f6;
    f5 = f5 - f4;
    f3 = 0.0f;
    wrf32(sp + 0x10u, f5);
    wrf32(sp + 0xcu, f9);
    wrf32(sp + 0x8u, f8);
    wrf32(sp + 0x10u, f3);

    args.r[0] = sp + 0x8u;
    args.r[1] = sp + 0x8u;
    args.r[2] = pb;
    args.r[3] = sp + 0x8u;
    (void)tc_call(0x8c061318u, &args);

    f6 = rdf32(sp + 0x8u);
    f9 = rdf32(sp + 0x14u);
    f7 = rdf32(sp + 0xcu);
    f10 = rdf32(sp + 0x18u);
    f4 = rdf32(sp + 0x10u);
    f3 = f10;
    f10 = f10 * f6;
    f3 = f3 * f4;
    f5 = rdf32(sp + 0x1cu);
    f2 = f5;
    f5 = f5 * f6;
    f2 = f2 * f7;
    f8 = f3;
    f3 = f9;
    f9 = f9 * f7;
    f3 = f3 * f4;
    f8 = f8 - f2;
    f4 = f9;
    f4 = f4 - f10;
    f5 = f5 - f3;
    wrf32(sp + 0x28u, f4);
    wrf32(sp + 0x24u, f5);
    wrf32(sp + 0x20u, f8);

    args.r[0] = sp + 0x14u;
    args.r[1] = sp + 0x8u;
    args.r[2] = sp + 0x10u;
    args.r[3] = sp + 0x20u;
    fr0_call3 = tc_callf(0x8c0612ccu, &args);

    args.fr[0] = fr0_call3;
    fr0_call4 = tc_callf(0x8c067f90u, &args);

    f2 = 0.0f;
    f3 = rdf32(0x8c042910u);
    f1 = rdf32(sp + 0x28u);
    f4 = fr0_call4;
    f4 = f4 * f3;
    if (f2 > f1) {
        f4 = -f4;
    }
    return f4;
}
