#include "tc_rt.h"

static f32 fabs_f32(f32 x)
{
    /* fabs only clears the sign bit; a sign change on zero or NaN does not change any compare here */
    return (x < 0.0f) ? -x : x;
}

u32 fn_8c063c98(u32 param_3, u32 param_4)
{
    TcArgs args = {{0, 0, 0, 0}, {0}, {0}, {0}};
    f32 fr0;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr14;
    f32 fr15;
    u32 r12;
    u32 r13;
    u32 a;
    u32 b;
    u32 c;

    r12 = param_3;
    r13 = param_4;

    /* prologue pushes: r13, r12, fr15, fr14 (the PR slot at 0x8cffdfec is not modelled) */
    wr32(0x8cffdffcu, sh4_r(13));
    wr32(0x8cffdff8u, sh4_r(12));
    wrf32(0x8cffdff4u, sh4_fr(15));
    wrf32(0x8cffdff0u, sh4_fr(14));

    fr14 = 0.0f;
    fr2 = 1.0f;
    fr3 = fabs_f32(rdf32(r13 + 12));
    if (fr2 > fr3) {
        args.r[0] = param_3;
        args.r[1] = param_4;

        fr4 = rdf32(r13 + 12);
        args.fr[0] = fr4;
        fr0 = tc_callf(0x8c067f90u, &args);
        fr15 = fr0;

        args.fr[0] = fr0;
        fr0 = tc_callf(0x8c06824cu, &args);

        fr2 = rdf32(0x8c063d2cu);
        fr3 = fabs_f32(fr0);
        fr4 = fr0;
        if (!(fr2 > fr3)) {
            fr15 = fr15 / fr4;
            fr6 = rdf32(r13);
            fr5 = rdf32(r13 + 4);
            fr4 = rdf32(r13 + 8);
            fr4 = fr4 * fr15;
            fr6 = fr6 * fr15;
            fr5 = fr5 * fr15;
            wrf32(r12 + 8, fr4);
            wrf32(r12 + 4, fr5);
            wrf32(r12, fr6);
            wrf32(r12 + 12, fr14);
            return r12;
        }
    }

    wrf32(r12 + 12, fr14);
    a = rd32(r13);
    b = rd32(r13 + 4);
    wr32(r12, a);
    wr32(r12 + 4, b);
    c = rd32(r13 + 8);
    wr32(r12 + 8, c);
    return r12;
}
