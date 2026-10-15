#include "tc_rt.h"

s32 fn_8c05d9f4(u32 param_1, u32 param_2, u32 param_r4)
{
    /* Scratch frame of the original: b = r15 - 0x18, with the entry r15 = 0x8cffe000. */
    u32 b = 0x8cffdfe8u;
    TcArgs args = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}};
    f32 fr9;
    f32 fr8;
    f32 fr7;
    f32 fr6;
    f32 fr5;
    f32 fr4;
    f32 fr3;
    f32 fr2;
    f32 fr0;
    s32 result;

    wr32(b, param_1);

    fr9 = rdf32(param_2);
    fr7 = rdf32(param_1);
    fr8 = rdf32(param_2 + 4);
    fr6 = rdf32(param_1 + 4);
    fr5 = rdf32(param_2 + 8);
    fr4 = rdf32(param_1 + 8);

    fr9 = fr9 + fr7;
    fr8 = fr8 + fr6;
    fr5 = fr5 + fr4;

    wrf32(b + 16, fr5);
    wrf32(b + 12, fr8);
    wrf32(b + 8, fr9);

    fr3 = rdf32(param_2 + 12);
    wrf32(b + 4, fr3);
    wr32(b, b + 8);

    args.r[0] = param_r4;
    args.r[1] = b + 8;
    args.r[2] = param_2;
    args.r[3] = b + 16;
    args.fr[0] = fr4;
    args.fr[1] = fr5;
    args.fr[2] = fr6;
    args.fr[3] = fr7;
    args.fr[4] = fr8;
    args.fr[5] = fr9;

    fr0 = tc_callf(0x8c061378u, &args);

    fr3 = rdf32(b + 4);
    fr2 = fr3 * fr3;

    result = (fr0 > fr2) ? 0 : 1;
    return result;
}
