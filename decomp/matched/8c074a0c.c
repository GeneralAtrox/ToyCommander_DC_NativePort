#include "tc_rt.h"

u32 fn_8c074a0c(u32 param_r4, s32 param_r5, u32 param_r6, f32 param_fr4, f32 param_fr5, f32 param_fr6, f32 param_fr7, f32 param_fr8, f32 param_fr9, f32 param_fr10, f32 param_fr11)
{
    /* r15 = 0x8cffe000 at entry; two pushes (r13, r12), one push (PR) and add #-0x3c give 0x8cffdfb8 */
    u32 fb = 0x8cffdfb8u;
    u32 r13;
    u32 r12;
    s32 r5v;
    f32 fr2;
    f32 fr3;
    TcArgs args = {0};

    /* frame stores (fr8/fr9 at 0/4, r6 at 0xc, fr4 at 0x20, fr5 at 8, fr6 at 0x1c, fr7 at 0x18, fr10 at 0x14, fr11 at 0x10) */
    wrf32(fb + 0x20u, param_fr4);
    wrf32(fb + 0x08u, param_fr5);
    wrf32(fb + 0x1cu, param_fr6);
    wrf32(fb + 0x18u, param_fr7);
    wrf32(fb + 0x00u, param_fr8);
    wrf32(fb + 0x04u, param_fr9);
    wrf32(fb + 0x14u, param_fr10);
    wrf32(fb + 0x10u, param_fr11);
    wr32(fb + 0x0cu, param_r6);
    r13 = param_r4;
    r12 = (u32)param_r5;

    if (r13 == 0u) {
        args.r[0] = 0x38u;
        args.r[1] = r12;
        args.r[2] = param_r6;
        args.fr[0] = param_fr4;
        args.fr[1] = param_fr5;
        args.fr[2] = param_fr6;
        args.fr[3] = param_fr7;
        args.fr[4] = param_fr8;
        args.fr[5] = param_fr9;
        args.fr[6] = param_fr10;
        args.fr[7] = param_fr11;
        r13 = tc_call(0x8c04f0ccu, &args);
        if (r13 == 0u) {
            return 0u;
        }
    }

    /* LAB_8c074a4c */
    args.r[0] = fb + 0x24u;
    args.fr[0] = rdf32(fb + 0x00u);
    args.fr[1] = rdf32(fb + 0x04u);
    args.fr[2] = param_fr6;
    args.fr[3] = param_fr7;
    args.fr[4] = param_fr8;
    args.fr[5] = param_fr9;
    args.fr[6] = param_fr10;
    args.fr[7] = param_fr11;
    (void)tc_callf(0x8c056268u, &args);

    fr3 = rdf32(fb + 0x24u);
    fr2 = rdf32(fb + 0x20u);
    fr2 = fr2 + fr3;
    wrf32(r13 + 0x00u, fr2);

    fr3 = rdf32(fb + 0x28u);
    fr2 = rdf32(fb + 0x08u);
    fr2 = fr2 + fr3;
    wrf32(r13 + 0x04u, fr2);

    fr3 = rdf32(fb + 0x24u);
    fr2 = rdf32(fb + 0x1cu);
    fr2 = fr2 + fr3;
    wrf32(r13 + 0x08u, fr2);

    fr3 = rdf32(fb + 0x28u);
    fr2 = rdf32(fb + 0x18u);
    fr2 = fr2 + fr3;
    wrf32(r13 + 0x0cu, fr2);

    fr3 = rdf32(fb + 0x00u);
    wrf32(r13 + 0x10u, fr3);

    fr3 = rdf32(fb + 0x04u);
    wrf32(r13 + 0x14u, fr3);

    fr3 = rdf32(fb + 0x14u);
    wrf32(r13 + 0x18u, fr3);

    fr3 = rdf32(fb + 0x10u);
    wrf32(r13 + 0x1cu, fr3);

    wr32(r13 + 0x20u, rd32(fb + 0x0cu));
    wr32(r13 + 0x24u, r12);

    if (r12 != 0u) {
        r5v = (s32)rd32(r12 + 0x34u);
    } else {
        r5v = 0;
    }

    args.r[0] = r13 + 0x28u;
    args.r[1] = r12;
    if (r5v == 0) {
        (void)tc_call(0x8c05514cu, &args);
    } else {
        (void)tc_call(0x8c0552a0u, &args);
    }

    return r13;
}
