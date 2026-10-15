#include "tc_rt.h"

/* fcmp/gt operand under FPSCR.DN=1: a denormal counts as a zero. fmov copies keep the raw bits. */
static f32 dn_cmp(f32 x)
{
    if (x != 0.0f && x > -1.17549435e-38f && x < 1.17549435e-38f) {
        return 0.0f;
    }
    return x;
}

void fn_8c04494e(u32 param_1, u32 param_r4)
{
    TcArgs args = {0};
    u32 sp = 0x8cffe000u;
    u32 a = param_1;
    u32 p;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fr8;
    f32 fr9;

    wr32(sp - 4u, sh4_r(12));
    wr32(sp - 8u, sh4_r(11));
    p = rd32(rd32(0x8c0c78a0u) + 0xccu);
    wr32(sp - 12u, p + 12u);

    fr7 = rdf32(p + 12u);
    fr8 = rdf32(a);
    fr6 = rdf32(p + 16u);
    fr9 = rdf32(a + 4u);
    fr5 = rdf32(a + 8u);
    fr4 = rdf32(p + 20u);
    if (dn_cmp(fr7) > dn_cmp(fr8)) {
        fr8 = fr7;
    }
    if (dn_cmp(fr6) > dn_cmp(fr9)) {
        fr9 = fr6;
    }
    if (dn_cmp(fr4) > dn_cmp(fr5)) {
        fr5 = fr4;
    }
    wrf32(a + 8u, fr5);
    wrf32(a + 4u, fr9);
    wrf32(a, fr8);

    wr32(sp - 12u, p + 24u);
    fr8 = rdf32(a + 12u);
    fr7 = rdf32(p + 24u);
    fr9 = rdf32(a + 16u);
    fr6 = rdf32(p + 28u);
    fr5 = rdf32(a + 20u);
    fr4 = rdf32(p + 32u);
    if (dn_cmp(fr8) > dn_cmp(fr7)) {
        fr8 = fr7;
    }
    if (dn_cmp(fr9) > dn_cmp(fr6)) {
        fr9 = fr6;
    }
    if (dn_cmp(fr5) > dn_cmp(fr4)) {
        fr5 = fr4;
    }
    wrf32(a + 20u, fr5);
    wrf32(a + 16u, fr9);
    wrf32(a + 12u, fr8);

    args.r[0] = param_r4;
    args.r[1] = a;
    args.r[2] = a + 20u;
    args.r[3] = a + 16u;
    args.fr[0] = fr4;
    args.fr[1] = fr5;
    args.fr[2] = fr6;
    args.fr[3] = fr7;
    args.fr[4] = fr8;
    args.fr[5] = fr9;
    tc_call(0x8c0436e8u, &args);
}
