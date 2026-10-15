#include "tc_rt.h"

u32 fn_8c01575a(f32 param_r4, s32 param_r5, f32 param_fr4, f32 param_fr5, f32 param_fr6)
{
    TcArgs args = { { 0 } };
    union {
        f32 f;
        u32 u;
    } r4_bits;
    f32 a;
    f32 b;
    f32 c;
    f32 t3;
    f32 t4;
    f32 x;
    f32 y;
    f32 z;
    f32 w;

    if (param_r5 == 0) {
        return 0;
    }

    args.r[0] = (u32)param_r5;
    a = tc_callf(0x8c014e18, &args);
    args.r[0] = (u32)param_r5;
    b = tc_callf(0x8c014e28, &args);

    c = rdf32(0x8c015810);
    t3 = a * c;
    t4 = b * c;
    x = param_fr4 - t3;
    y = x + a;
    z = param_fr5 - t4;
    w = z + a;

    r4_bits.f = param_r4;
    args.r[0] = r4_bits.u;
    args.r[1] = (u32)param_r5;
    args.fr[0] = x;
    args.fr[1] = z;
    args.fr[2] = y;
    args.fr[3] = w;
    args.fr[4] = param_fr6;
    tc_call(0x8c014ece, &args);
    return 1;
}
