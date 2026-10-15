#include "tc_rt.h"

void fn_8c03c960(s32 param_r4, s32 param_r5, f32 param_fr4)
{
    u32 r13 = (u32)param_r4;
    f32 local = param_fr4;
    f32 c;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 ret;
    TcArgs args = {0};

    if (param_r5 != 0) {
        fr3 = rdf32(r13 + 0x13c);
        wrf32(r13 + 0x140, fr3);
        return;
    }

    c = rdf32(0x8c03caa4);
    fr3 = local;
    fr4 = c;
    if (!(fr4 > fr3)) {
        local = local - fr4;
    }

    fr6 = rdf32(0x8c03caa8);
    fr5 = rdf32(r13 + 0x138);
    fr4 = rdf32(r13 + 0x130);
    fr7 = local;

    args.r[0] = (u32)param_r4;
    args.r[1] = (u32)param_r5;
    args.fr[0] = fr4;
    args.fr[1] = fr5;
    args.fr[2] = fr6;
    args.fr[3] = fr7;
    ret = tc_callf(0x8c04f16c, &args);
    wrf32(r13 + 0x140, ret);
}
