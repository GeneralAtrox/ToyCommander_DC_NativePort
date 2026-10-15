#include "tc_rt.h"

void fn_8c0365d2(s32 param_2)
{
    u32 base = (u32)param_2;
    u32 sp = 0x8cffdfccu;
    u32 r11;
    u32 r12;
    f32 fr0;
    f32 fr3;
    f32 fr4;
    TcArgs args = { { 0u, 0u, 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };

    r11 = rd32(base + 0x108u);
    r12 = rd32(base + 0x10cu);

    args.r[0] = sp;
    args.r[1] = r11;
    (void)tc_call(0x8c062e1eu, &args);

    args.r[0] = r11 + 0xa8u;
    args.r[1] = sp + 0x18u;
    fr0 = tc_callf(0x8c0612ccu, &args);

    fr3 = rdf32(0x8c036660u);
    fr4 = fr0;
    if (fr3 > fr4) {
        fr4 = rdf32(r12 + 0x15cu);
        fr4 = -fr4;
    } else {
        fr4 = rdf32(r12 + 0x15cu);
    }

    args.r[0] = base;
    args.fr[0] = fr4;
    (void)tc_call(0x8c03a06cu, &args);
}
