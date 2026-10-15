#include "tc_rt.h"

void fn_8c015ea0(s32 param_r4, f32 param_fr4, f32 param_fr5)
{
    TcArgs args;
    f32 fa;
    f32 fb;
    f32 fc;
    f32 fbc;
    f32 fac;
    f32 fp4;
    f32 fp5;
    f32 fk;
    u32 g;
    u32 h;
    u32 r6;

    g = rd32(0x8c0d0c9cu);

    args.r[0] = g;
    args.r[1] = 0;
    args.r[2] = 0;
    args.r[3] = 0;
    args.fr[0] = param_fr4;
    args.fr[1] = param_fr5;
    args.fr[2] = 0.0f;
    args.fr[3] = 0.0f;
    args.fr[4] = 0.0f;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;
    fa = tc_callf(0x8c014e18u, &args);

    args.r[0] = g;
    fb = tc_callf(0x8c014e28u, &args);

    fc = rdf32(0x8c015f78u);
    fbc = fb * fc;
    fac = fa * fc;
    fp4 = param_fr4 - fac;

    h = rd32(0x8c0a5ad4u);
    r6 = rd32(0x8c0a40acu + (h << 2)) & 0x00ffffffu;
    r6 = r6 | ((u32)param_r4 << 24);
    fp5 = param_fr5 - fbc;
    fk = rdf32(0x8c015f68u);

    args.r[0] = 0x8c0c6c5cu;
    args.r[1] = g;
    args.r[2] = r6;
    args.r[3] = 0;
    args.fr[0] = fp4;
    args.fr[1] = fp5;
    args.fr[2] = fk;
    args.fr[3] = 0.0f;
    args.fr[4] = 0.0f;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;
    tc_call(0x8c01569cu, &args);
}
