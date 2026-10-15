#include "tc_rt.h"

/* IEEE single-precision square root (fsqrt). Not part of tc_rt.h. */
f32 sqrtf(f32 x);

u32 fn_8c0638ea(u32 param_r4, u32 param_r5, u32 param_r6, f32 param_fr4)
{
    TcArgs args = {0};
    u32 out = param_r4;
    u32 pa = param_r5;
    u32 pb = param_r6;
    u32 r2;
    u32 r3;
    f32 fr0;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fr8;
    f32 fr9;
    f32 fr10;
    f32 fr12;
    f32 fr13;
    f32 fr14;
    f32 fr15;

    fr14 = param_fr4;

    /* 8c0612cc(r4 = a, r5 = b) returns the partial dot product in fr0 */
    args.r[0] = pa;
    args.r[1] = pb;
    fr0 = tc_callf(0x8c0612cc, &args);

    fr3 = fr0;
    fr2 = rdf32(pa + 12);
    fr0 = rdf32(pb + 12);
    fr4 = 1.0f;
    fr3 = fr3 + fr0 * fr2;
    fr4 = -fr4;
    fr5 = fr3;
    fr6 = 1.0f;
    /* clamp fr5 to [-1, 1] */
    if (fr4 > fr5) {
        fr5 = fr4;
    } else if (fr5 > fr6) {
        fr5 = fr6;
    }

    fr3 = fr5;
    fr3 = fr3 * fr5;
    fr2 = 1.0f;
    fr2 = fr2 - fr3;
    fr3 = 1.0e-4f;
    fr2 = sqrtf(fr2);
    fr4 = fr2;
    if (fr3 > fr4) {
        /* copy a to out, return out */
        r3 = rd32(pa + 4);
        r2 = rd32(pa + 0);
        wr32(out + 0, r2);
        wr32(out + 4, r3);
        r3 = rd32(pa + 12);
        r2 = rd32(pa + 8);
        wr32(out + 8, r2);
        wr32(out + 12, r3);
        return out;
    }

    fr13 = 1.0f;
    fr2 = 1.0e-3f;
    fr13 = fr13 - fr14;
    if (fr2 > fr4) {
        /* lerp weights: w1 = 1 - t, w2 = t */
        fr10 = fr14;
    } else {
        /* slerp weights */
        fr12 = 1.0f;
        fr12 = fr12 / fr4;
        args.fr[0] = fr4;
        args.fr[1] = fr5;
        fr0 = tc_callf(0x8c067fe0, &args);
        fr15 = fr0;
        fr4 = fr13;
        fr4 = fr4 * fr15;
        args.fr[0] = fr4;
        fr0 = tc_callf(0x8c06824c, &args);
        fr13 = fr0;
        fr13 = fr13 * fr12;
        fr4 = fr14;
        fr4 = fr4 * fr15;
        args.fr[0] = fr4;
        fr0 = tc_callf(0x8c06824c, &args);
        fr10 = fr0;
        fr10 = fr10 * fr12;
    }

    /* out = w1 * a + w2 * b, then tail call 8c063896(out, out) */
    fr5 = rdf32(pa + 0);
    fr7 = fr13;
    fr6 = rdf32(pa + 4);
    fr5 = fr5 * fr7;
    fr4 = rdf32(pa + 8);
    fr6 = fr6 * fr7;
    fr4 = fr4 * fr7;
    fr0 = fr10;
    wrf32(out + 8, fr4);
    wrf32(out + 4, fr6);
    wrf32(out + 0, fr5);
    fr6 = rdf32(out + 0);
    fr8 = rdf32(pb + 0);
    fr5 = rdf32(out + 4);
    fr9 = rdf32(pb + 4);
    fr6 = fr6 + fr0 * fr8;
    fr7 = rdf32(out + 8);
    fr4 = rdf32(pb + 8);
    fr5 = fr5 + fr0 * fr9;
    fr7 = fr7 + fr0 * fr4;
    wrf32(out + 8, fr7);
    wrf32(out + 4, fr5);
    wrf32(out + 0, fr6);
    fr0 = rdf32(pb + 12);
    fr10 = fr10 * fr0;
    fr0 = rdf32(pa + 12);
    fr10 = fr10 + fr0 * fr13;
    wrf32(out + 12, fr10);

    args.r[0] = out;
    args.r[1] = out;
    return tc_call(0x8c063896, &args);
}
