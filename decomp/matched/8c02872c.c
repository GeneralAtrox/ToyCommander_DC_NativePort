#include "tc_rt.h"

static u32 f32_bits(f32 x)
{
    union {
        f32 f;
        u32 u;
    } v;

    v.f = x;
    return v.u;
}

void fn_8c02872c(u32 param_r4, u32 param_r5, u32 param_r6, f32 param_r7, u32 param_7, s32 param_8, f32 param_fr4, f32 param_fr5, f32 param_fr6, f32 param_fr7)
{
    TcArgs args;
    u32 sp = 0x8cffdfa8u;
    u32 arr = sp + 0x20u;
    u32 r7_bits = f32_bits(param_r7);
    u32 j;
    u32 p;
    u32 r1v;
    u32 g1v;
    u32 base;
    int skip;
    int t1;
    int t2;
    f32 fr0;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;

    wrf32(sp + 0x0cu, param_fr5);
    fr2 = param_fr4;
    wrf32(sp + 0x08u, param_fr6);
    wrf32(sp + 0x10u, param_fr7);
    fr3 = rdf32(0x8c0287f0u);
    wr32(sp + 0x1cu, r7_bits);
    wrf32(sp + 0x04u, fr3);
    fr3 = 0.0f;
    wrf32(sp + 0x00u, fr3);
    fr3 = 1.0f;
    fr3 = fr3 + fr3;
    wrf32(sp + 0x18u, param_fr4);
    fr2 = fr2 * fr3;
    wrf32(sp + 0x14u, fr2);

    args.r[0] = rd32(0x8c0a5a64u);
    args.fr[0] = param_fr4;
    args.fr[1] = 0.0f;
    args.fr[2] = 0.0f;
    (void)tc_call(0x8c052568u, &args);

    if (param_8 != 0) {
        args.r[0] = arr;
        args.r[1] = param_r5;
        args.r[2] = param_r6;
        args.r[3] = param_r4;
        args.fr[0] = param_fr5;
        args.fr[1] = param_fr6;
        (void)tc_call(0x8c052ec4u, &args);

        for (j = 0; j < 4u; j++) {
            p = arr + j * 8u;
            fr2 = rdf32(p);
            fr3 = rdf32(sp + 0x04u);
            if (fr3 > fr2) {
                wrf32(sp + 0x04u, rdf32(p));
            } else {
                fr3 = rdf32(sp + 0x00u);
                if (fr2 > fr3) {
                    wrf32(sp + 0x00u, rdf32(p));
                }
            }
        }

        fr3 = (f32)(s32)rd32(0x8c0d220cu);
        fr4 = fr3;
        fr3 = rdf32(sp + 0x04u);
        skip = 0;
        if (!(fr4 > fr3)) {
            r1v = rd32(0x8c0d2214u);
            fr1 = rdf32(0x8c0fc430u);
            fr0 = rdf32(sp + 0x00u);
            fr2 = (f32)(s32)r1v;
            fr1 = fr1 - fr2;
            fr2 = 1.0f;
            fr2 = -fr2;
            fr1 = fr1 + fr2;
            if (!(fr0 > fr1)) {
                skip = 1;
            }
        }

        if (!skip) {
            fr6 = rdf32(sp + 0x00u);
            fr3 = rdf32(sp + 0x04u);
            fr7 = fr4;
            fr6 = fr6 - fr3;
            r1v = rd32(0x8c0d2214u);
            fr7 = fr7 - fr3;
            fr3 = rdf32(0x8c0fc430u);
            fr2 = rdf32(sp + 0x00u);
            fr5 = 0.0f;
            fr2 = fr2 - fr3;
            fr3 = (f32)(s32)r1v;
            fr2 = fr2 + fr3;
            fr3 = 1.0f;
            fr4 = fr2;
            fr2 = 0.0f;
            t1 = (fr7 > fr2);
            fr4 = fr4 + fr3;
            if (t1) {
                fr5 = fr7;
            }
            fr3 = 0.0f;
            t2 = (fr4 > fr3);
            fr3 = fr6;
            if (t2) {
                fr5 = fr5 + fr4;
            }
            fr3 = fr3 - fr5;
            fr2 = rdf32(sp + 0x18u);
            fr3 = fr3 / fr6;
            fr2 = fr2 * fr3;
            wrf32(sp + 0x18u, fr2);
        }
    }

    fr4 = rdf32(sp + 0x18u);
    fr5 = 0.0f;
    fr6 = 0.0f;
    args.r[0] = rd32(0x8c0a5a64u);
    args.fr[0] = fr4;
    args.fr[1] = fr5;
    args.fr[2] = fr6;
    (void)tc_call(0x8c052568u, &args);

    g1v = rd32(0x8c0a5a64u);
    base = (g1v != 0) ? g1v : 0x8c0fc35cu;
    wr32(base + 0x0cu, param_7);

    fr3 = rdf32(0x8c02899cu);
    fr6 = rdf32(sp + 0x10u);
    fr2 = rdf32(sp + 0x14u);
    fr5 = rdf32(sp + 0x08u);
    fr6 = fr6 + fr3;
    fr5 = fr5 + fr2;
    fr4 = rdf32(sp + 0x0cu);
    fr4 = fr4 - fr2;
    args.r[0] = param_r5;
    args.r[1] = param_r6;
    args.r[2] = param_r4;
    args.fr[0] = fr4;
    args.fr[1] = fr5;
    args.fr[2] = fr6;
    (void)tc_call(0x8c052c78u, &args);

    g1v = rd32(0x8c0a5a64u);
    base = (g1v != 0) ? g1v : 0x8c0fc35cu;
    wr32(base + 0x0cu, r7_bits);

    fr6 = rdf32(sp + 0x10u);
    fr5 = rdf32(sp + 0x08u);
    fr4 = rdf32(sp + 0x0cu);
    args.r[0] = param_r5;
    args.r[1] = param_r6;
    args.r[2] = param_r4;
    args.fr[0] = fr4;
    args.fr[1] = fr5;
    args.fr[2] = fr6;
    (void)tc_call(0x8c052c78u, &args);
}
