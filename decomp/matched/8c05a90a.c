#include "tc_rt.h"

void fn_8c05a90a(s32 param_1, u32 param_2, u32 param_3)
{
    u32 p = (u32)param_1;
    u32 q = param_2;
    u32 rr = param_3;
    f32 fr2, fr3, fr4, fr5, fr6, fr7, fr8, fr9, fr10;
    f32 st4, st8, stc, st10, st14, st18;
    TcArgs args = {0};

    fr3 = rdf32(0x8c05aa04);
    fr2 = rdf32(p + 0xd8);
    fr7 = 1.0f;
    fr6 = rdf32(rr);
    fr5 = rdf32(rr + 4);
    fr4 = rdf32(rr + 8);
    fr2 = fr2 * fr3;
    fr7 = fr7 / fr2;
    fr6 = fr6 * fr7;
    fr4 = fr4 * fr7;
    fr5 = fr5 * fr7;
    st18 = fr4;
    st14 = fr5;
    st10 = fr6;

    fr5 = rdf32(p + 0xa8);
    fr6 = rdf32(p + 0xac);
    fr9 = st10;
    fr7 = rdf32(p + 0xb0);
    fr8 = st14;
    fr5 = fr5 + fr9;
    fr4 = st18;
    fr6 = fr6 + fr8;
    fr7 = fr7 + fr4;
    wrf32(p + 0xb0, fr7);
    wrf32(p + 0xac, fr6);
    wrf32(p + 0xa8, fr5);

    fr9 = rdf32(q);
    fr7 = rdf32(p + 0x24);
    fr8 = rdf32(q + 4);
    fr6 = rdf32(p + 0x28);
    fr9 = fr9 - fr7;
    fr5 = rdf32(q + 8);
    fr4 = rdf32(p + 0x2c);
    fr8 = fr8 - fr6;
    fr5 = fr5 - fr4;
    stc = fr5;
    st8 = fr8;
    st4 = fr9;

    fr7 = rdf32(rr);
    fr10 = st4;
    fr6 = rdf32(rr + 4);
    fr9 = st8;
    fr4 = rdf32(rr + 8);
    fr3 = fr9;
    fr9 = fr9 * fr7;
    fr3 = fr3 * fr4;
    fr5 = stc;
    fr2 = fr5;
    fr5 = fr5 * fr7;
    fr2 = fr2 * fr6;
    fr8 = fr3;
    fr3 = fr10;
    fr10 = fr10 * fr6;
    fr3 = fr3 * fr4;
    fr8 = fr8 - fr2;
    fr4 = fr10;
    fr4 = fr4 - fr9;
    fr5 = fr5 - fr3;
    st18 = fr4;
    st14 = fr5;
    st10 = fr8;

    fr5 = rdf32(p + 0xcc);
    fr9 = st10;
    fr6 = rdf32(p + 0xd0);
    fr8 = st14;
    fr5 = fr5 + fr9;
    fr7 = rdf32(p + 0xd4);
    fr4 = st18;
    fr6 = fr6 + fr8;
    fr7 = fr7 + fr4;
    wrf32(p + 0xd4, fr7);
    wrf32(p + 0xd0, fr6);
    wrf32(p + 0xcc, fr5);

    /* r7 (scratch slot pointer) is not an argument the harness compares. */
    args.r[0] = p + 0xc0;
    args.r[1] = p + 0x78;
    args.r[2] = p + 0xcc;
    (void)tc_call(0x8c062d38, &args);
}
