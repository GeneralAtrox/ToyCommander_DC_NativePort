#include "tc_rt.h"

void fn_8c07ea08(u32 param_r4, u32 param_r5, u32 param_r6, f32 param_fr4, f32 param_fr5)
{
    /* Literal at 0x8c07ead8: 0x38d1b717 = 1.0e-4f (the mova/fmov.s pool word). */
    const f32 k_thresh = 1.0e-4f;

    u32 a = param_r4;                 /* r12: output base */
    u32 b = param_r5;                 /* input vector B, spilled at frame+4 */
    u32 c = param_r6;                 /* input vector C */
    u32 frame = 0x8cffe000u - 28u;    /* r15 after the prologue */
    u32 bb;
    TcArgs args = { { 0u, 0u, 0u, 0u },
                    { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
                    { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
                    { 0u, 0u, 0u, 0u } };
    f32 c0, b0, c1, b1, c2, b2;
    f32 d0, d1, d2;
    f32 ret, rs, r3;
    f32 x, f2, f4, res;
    f32 p4, p5;
    f32 f5, f6, f7, f8, f9;
    f32 t;

    /* Spill the inputs to the frame. */
    wr32(frame + 4u, b);
    wrf32(frame + 12u, param_fr4);
    wrf32(frame + 8u, param_fr5);

    /* Difference vector C - B, stored to a+12 .. a+20 (all loads first). */
    c0 = rdf32(c);
    b0 = rdf32(b);
    c1 = rdf32(c + 4u);
    b1 = rdf32(b + 4u);
    c2 = rdf32(c + 8u);
    b2 = rdf32(b + 8u);
    d0 = c0 - b0;
    d1 = c1 - b1;
    d2 = c2 - b2;
    wrf32(a + 20u, d2);
    wrf32(a + 16u, d1);
    wrf32(a + 12u, d0);

    /* Length of the difference vector: call 0x8c0612e4 with r4 = a+12. */
    args.r[0] = a + 12u;
    ret = tc_callf(0x8c0612e4u, &args);

    f4 = ret;

    if (k_thresh > f4) {
        /* Degenerate: store (1, 0, 0) to a+12.. (a+20 and a+16 first). */
        wrf32(a + 20u, 0.0f);
        wrf32(a + 16u, 0.0f);
        wrf32(a + 12u, 1.0f);
        x = f4;
    } else {
        /* Normalise: scale the difference vector by 1/sqrt(len). */
        rs = sh4_fsrra(f4);
        wrf32(frame, rs);
        f7 = rdf32(a + 12u);
        f6 = rdf32(a + 16u);
        f7 = f7 * rs;
        f5 = rdf32(a + 20u);
        f6 = f6 * rs;
        f5 = f5 * rs;
        wrf32(a + 20u, f5);
        wrf32(a + 16u, f6);
        wrf32(a + 12u, f7);
        r3 = rdf32(frame);
        x = f4 * r3;
    }

    /* Common tail: res = (p4 + p5) - x, stored to a+24. */
    p5 = rdf32(frame + 8u);
    p4 = rdf32(frame + 12u);
    f2 = p4 + p5;
    f4 = f2 - x;
    res = f4;
    wrf32(a + 24u, res);

    /* Accumulate: out = B + res * a, for each of the three components. */
    bb = rd32(frame + 4u);
    f6 = rdf32(a + 12u);
    f9 = rdf32(bb);
    f7 = rdf32(a + 16u);
    f8 = rdf32(bb + 4u);
    f4 = rdf32(a + 20u);
    f5 = rdf32(bb + 8u);

    t = res * f6;
    f9 = t + f9;
    t = res * f7;
    f8 = t + f8;
    t = res * f4;
    f5 = t + f5;

    wrf32(a + 8u, f5);
    wrf32(a + 4u, f8);
    wrf32(a, f9);
}
