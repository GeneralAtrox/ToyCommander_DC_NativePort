#include "tc_rt.h"

u32 fn_8c063bb4(u32 param_r4, f32 param_fr4, f32 param_fr5, f32 param_fr6, f32 param_fr7)
{
    TcArgs args = { { 0 }, { 0 }, { 0 } };
    f32 fr0;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr14;
    f32 fr15;

    fr3 = rdf32(0x8c063d14);
    fr14 = param_fr7;
    fr14 = fr14 * fr3;

    args.r[0] = param_r4;
    args.fr[0] = fr14;
    args.fr[1] = param_fr5;
    args.fr[2] = param_fr6;
    args.fr[3] = param_fr7;

    fr0 = tc_callf(0x8c06824c, &args);
    fr15 = fr0;

    fr0 = tc_callf(0x8c082b6c, &args);
    wrf32(param_r4 + 12, fr0);

    fr4 = param_fr6;
    fr5 = param_fr5;
    fr6 = param_fr4;
    fr4 = fr4 * fr15;
    fr5 = fr5 * fr15;
    fr6 = fr6 * fr15;
    wrf32(param_r4 + 8, fr4);
    wrf32(param_r4 + 4, fr5);
    wrf32(param_r4, fr6);

    return param_r4;
}
