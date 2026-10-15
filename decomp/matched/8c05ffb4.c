#include "tc_rt.h"

void fn_8c05ffb4(u32 param_1)
{
    /* r15 after the prologue: 0x8cffe000 less the 0x18 bytes the original saves and allocates */
    u32 frame = 0x8cffdfe8u;
    TcArgs args = {0};
    f32 m16;
    f32 m20;
    f32 m24;
    f32 m28;
    f32 m32;
    f32 m36;
    f32 d28;
    f32 d32;
    f32 d36;
    f32 a;
    f32 b;
    f32 a2;
    f32 b2;
    f32 k;
    f32 r;
    f32 t;
    f32 v;
    f32 q;
    f32 sq;
    f32 xs;
    f32 zs;
    f32 ys;
    f32 p16;
    f32 p20;
    f32 p24;

    /* mov.l r13,@-r15 (sts.l PR,@-r15 is not reproduced: the return address is not visible here) */
    wr32(frame + 0x14u, param_1);

    m16 = rdf32(param_1 + 16u);
    m20 = rdf32(param_1 + 20u);
    m24 = rdf32(param_1 + 24u);
    m28 = rdf32(param_1 + 28u);
    m32 = rdf32(param_1 + 32u);
    m36 = rdf32(param_1 + 36u);
    d28 = m28 - m16;
    d32 = m32 - m20;
    d36 = m36 - m24;
    wrf32(frame + 12u, d36);
    wrf32(frame + 8u, d32);
    wrf32(frame + 4u, d28);

    /* jsr @r2 (0x8c0612e4), r4 = frame + 4 via the delay slot */
    args.r[0] = frame + 4u;
    r = tc_callf(0x8c0612e4u, &args);

    a = rdf32(param_1 + 40u);
    b = rdf32(param_1 + 44u);
    a2 = a * a;
    b2 = b * b;
    k = rdf32(0x8c0600a4u);
    t = b2 - a2;
    t = t / r;
    t = t + 1.0f;
    v = t * k;
    wrf32(frame, v);

    if (v > 0.0f) {
        if (1.0f > v) {
            /* LAB_8c060042: 0 < v < 1 */
            xs = rdf32(frame + 4u);
            zs = rdf32(frame + 8u);
            ys = rdf32(frame + 12u);
            xs = xs * v;
            zs = zs * v;
            ys = ys * v;
            wrf32(frame + 12u, ys);
            wrf32(frame + 8u, zs);
            wrf32(frame + 4u, xs);

            p16 = rdf32(param_1 + 16u);
            p20 = rdf32(param_1 + 20u);
            p24 = rdf32(param_1 + 24u);
            p16 = p16 + xs;
            p20 = p20 + zs;
            p24 = p24 + ys;
            wrf32(param_1 + 8u, p24);
            wrf32(param_1 + 4u, p20);
            wrf32(param_1 + 0u, p16);

            q = r * v;
            sq = v * q + a2;
            sq = sh4_fsqrt_rm(sq);
            wrf32(param_1 + 12u, sq);
        } else {
            /* LAB_8c060030: v >= 1 */
            wr32(param_1 + 0u, rd32(param_1 + 28u));
            wr32(param_1 + 4u, rd32(param_1 + 32u));
            wr32(param_1 + 8u, rd32(param_1 + 36u));
            wrf32(param_1 + 12u, rdf32(param_1 + 44u));
        }
    } else {
        /* LAB_8c060016: v <= 0 or NaN */
        wr32(param_1 + 0u, rd32(param_1 + 16u));
        wr32(param_1 + 4u, rd32(param_1 + 20u));
        wr32(param_1 + 8u, rd32(param_1 + 24u));
        wrf32(param_1 + 12u, rdf32(param_1 + 40u));
    }
}
