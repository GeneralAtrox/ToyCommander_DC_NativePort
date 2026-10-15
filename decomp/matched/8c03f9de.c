#include "tc_rt.h"

void fn_8c03f9de(s32 param_2)
{
    u32 r13 = (u32)param_2;
    u32 r4;
    s32 r12;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    TcArgs args = {0};

    r4 = rd32(r13 + 0x84u);
    r4 = rd32(r4 + 0x10cu);
    r12 = (s32)rd32(r4 + 0x124u);
    if (r12 < 0 || r12 > 3) {
        return;
    }
    args.r[0] = 0x40000005u + (u32)r12;
    r4 = tc_call(0x8c040e98u, &args);
    fr3 = rdf32(0x8c03fa48u);
    fr4 = rdf32(r13 + 0x7cu);
    fr2 = rdf32(0x8c03fa4cu);
    fr4 = fr4 + fr3;
    fr5 = rdf32(r13 + 0x80u);
    fr5 = fr5 + fr2;
    args.r[0] = r4;
    args.fr[0] = fr4;
    args.fr[1] = fr5;
    tc_call(0x8c015938u, &args);
}
