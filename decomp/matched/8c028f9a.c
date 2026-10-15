#include "tc_rt.h"

static f32 u32_bits_to_f32(u32 bits)
{
    union {
        u32 u;
        f32 f;
    } v;
    v.u = bits;
    return v.f;
}

void fn_8c028f9a(u32 param_1, u32 param_3, u32 param_4, u32 param_5)
{
    TcArgs args;
    f32 fp1;
    f32 g0;
    f32 g4;
    f32 k;

    fp1 = u32_bits_to_f32(param_1);

    args.r[0] = param_3;
    args.r[1] = param_3;
    args.r[2] = param_4;
    args.r[3] = param_4;
    args.fr[0] = 0.0f;
    args.fr[1] = 0.0f;
    args.fr[2] = rdf32(0x8c0fc430) + (-1.0f);
    args.fr[3] = fp1;
    args.fr[4] = rdf32(0x8c02902c);
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;
    (void)tc_call(0x8c051410, &args);

    g0 = rdf32(0x8c0fc430);
    g4 = rdf32(0x8c0fc434);
    k = rdf32(0x8c02902c);

    args.r[0] = param_4;
    args.r[1] = param_4;
    args.r[2] = param_5;
    args.r[3] = param_5;
    args.fr[0] = 0.0f;
    args.fr[1] = fp1;
    args.fr[2] = g0 + (-1.0f);
    args.fr[3] = g4 + (-1.0f);
    args.fr[4] = k;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;
    (void)tc_call(0x8c051410, &args);
    return;
}
