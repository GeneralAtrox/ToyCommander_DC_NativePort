#include "tc_rt.h"

static f32 call_8c061394(u32 r4, f32 fr4, f32 fr5, f32 fr6)
{
    TcArgs args = { { r4, 0, 0, 0 }, { fr4, fr5, fr6, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }, { 0, 0, 0, 0, 0, 0, 0, 0 } };
    return tc_callf(0x8c061394u, &args);
}

u32 fn_8c062d5a(u32 param_2, u32 param_3, u32 param_4)
{
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 a;
    f32 b;
    f32 c;

    fr6 = rdf32(param_3 + 0x18);
    fr5 = rdf32(param_3 + 0xc);
    fr4 = rdf32(param_3 + 0x0);
    a = call_8c061394(param_4, fr4, fr5, fr6);
    wrf32(0x8cffdfe8u, a);

    fr6 = rdf32(param_3 + 0x1c);
    fr5 = rdf32(param_3 + 0x10);
    fr4 = rdf32(param_3 + 0x4);
    b = call_8c061394(param_4, fr4, fr5, fr6);
    wrf32(0x8cffdfe4u, b);

    fr6 = rdf32(param_3 + 0x20);
    fr5 = rdf32(param_3 + 0x14);
    fr4 = rdf32(param_3 + 0x8);
    c = call_8c061394(param_4, fr4, fr5, fr6);

    wrf32(param_2 + 0x8, c);
    wrf32(param_2 + 0x0, a);
    wrf32(param_2 + 0x4, b);
    return param_2;
}
