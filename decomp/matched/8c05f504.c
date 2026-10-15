#include "tc_rt.h"

u32 fn_8c05f504(u32 param_1, u32 param_2)
{
    /* r15 after the prologue: 0x8cffe000 - 12 (pushes) - 0x20 */
    u32 sp = 0x8cffe000u - 0x2cu;
    u32 r12;
    u32 r13;
    u32 res;
    f32 fr4;
    f32 fr5;
    TcArgs args = {0};

    wr32(sp + 0x4u, param_1);
    wr32(sp, param_2);

    r13 = rd32(param_1) + 0x4u;
    r12 = rd32(param_2) + 0x4u;

    args.r[0] = sp + 0x14u;
    args.r[1] = r13;
    args.r[2] = param_1 + 0x4u;
    (void)tc_call(0x8c05d566u, &args);

    args.r[0] = sp + 0x8u;
    args.r[1] = r12;
    args.r[2] = rd32(sp) + 0x4u;
    (void)tc_call(0x8c05d566u, &args);

    fr4 = rdf32(r13 + 0xcu);
    fr5 = rdf32(r12 + 0xcu);

    args.r[0] = sp + 0x14u;
    args.r[1] = sp + 0x8u;
    args.fr[0] = fr4;
    args.fr[1] = fr5;
    res = tc_call(0x8c07eadc, &args);

    return res != 0u ? 1u : 0u;
}
