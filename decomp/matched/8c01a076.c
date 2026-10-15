#include "tc_rt.h"

/* Call an original function with r4/r5, fr4 and the stack words at sp (r15 at the call). */
static f32 call_f(u32 target, u32 r4, u32 r5, f32 fr4, u32 sp)
{
    TcArgs args = {0};
    u32 i;

    args.r[0] = r4;
    args.r[1] = r5;
    args.fr[0] = fr4;
    for (i = 0; i < 8; i++) {
        args.s[i] = rd32(sp + 4 * i);
    }
    return tc_callf(target, &args);
}

f32 fn_8c01a076(u32 param_r4, u32 param_r5)
{
    /* r15 after the entry pushes and `add #-0x44,r15` */
    u32 fp = 0x8cffdfb4u;
    u32 a = param_r4;
    u32 b = param_r5;
    f32 fr0, fr1, fr2, fr3, fr4, fr5, fr6, fr7;

    fr5 = rdf32(a);
    fr6 = rdf32(a + 8);
    wrf32(fp + 0x34, fr6);
    fr4 = 0.0f;
    wrf32(fp + 0x30, fr4);
    wrf32(fp + 0x2c, fr5);
    fr4 = rdf32(b + 8);
    fr6 = rdf32(b);
    wrf32(fp + 0x40, fr4);
    fr5 = 0.0f;
    wrf32(fp + 0x3c, fr5);
    wrf32(fp + 0x38, fr6);

    fr0 = call_f(0x8c019f14, a, b, fr4, fp);
    wrf32(fp + 0xc, fr0);
    wrf32(fp + 0x28, 1.0f);
    wrf32(fp + 0x24, 0.0f);
    wrf32(fp + 0x20, 0.0f);

    fr6 = rdf32(a);
    fr5 = rdf32(a + 4);
    fr7 = rdf32(a + 8);
    fr6 = -fr6;
    fr5 = -fr5;
    fr4 = fr7;
    fr4 = -fr4;
    wrf32(fp + 0x1c, fr4);
    wrf32(fp + 0x18, fr5);
    wrf32(fp + 0x14, fr6);

    fr0 = call_f(0x8c019f14, fp + 0x20, fp + 0x14, fr4, fp);
    wrf32(fp, fr0);

    fr0 = call_f(0x8c0612e4, fp + 0x2c, 0, fr4, fp);
    fr0 = sh4_fsqrt_rm(fr0);
    wrf32(fp + 0x10, fr0);
    fr4 = rdf32(fp);
    fr0 = call_f(0x8c06824c, 0, 0, fr4, fp);
    fr3 = rdf32(fp + 0x10);
    fr3 = fr3 * fr0;
    wrf32(fp + 8, fr3);

    fr0 = call_f(0x8c0612e4, fp + 0x38, 0, fr4, fp);
    fr0 = sh4_fsqrt_rm(fr0);
    fr4 = fr0;
    wrf32(fp + 4, fr4);
    fr4 = rdf32(0x8c01a174);
    fr3 = rdf32(fp + 4);
    if (fr4 > fr3) {
        wrf32(fp + 4, fr4);
    }
    fr3 = rdf32(fp + 4);
    fr2 = rdf32(fp + 8);
    if (fr2 > fr3) {
        fr1 = rdf32(fp);
        fr4 = rdf32(0x8c01a178);
        fr4 = fr4 - fr1;
    } else {
        fr1 = rdf32(fp);
        fr1 = -fr1;
        fr4 = fr2;
        wrf32(fp - 4, fr1);
        fr4 = fr4 / fr3;
        fr0 = call_f(0x8c067f90, 0, 0, fr4, fp - 4);
        fr3 = rdf32(fp - 4);
        fr2 = rdf32(0x8c01a178);
        fr3 = fr3 + fr0;
        fr4 = fr3;
        fr4 = fr4 + fr2;
    }
    fr0 = rdf32(fp + 0xc);
    fr0 = fr0 - fr4;
    return fr0;
}
