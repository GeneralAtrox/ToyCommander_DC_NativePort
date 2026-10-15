#include "tc_rt.h"

void fn_8c06f524(u32 param_1, u32 param_2, u32 param_3)
{
    TcArgs args = {0};
    u32 r13;
    u32 r12;
    u32 r2;
    u32 r3;
    u32 r4;
    u32 ret;
    f32 fr3;

    r13 = param_1;
    r12 = param_2;

    /* prologue: mov.l r13,@-r15; mov.l r12,@-r15; sts.l PR,@-r15 */
    wr32(0x8cffdffcu, sh4_r(13));
    wr32(0x8cffdff8u, sh4_r(12));
    wr32(0x8cffdff4u, 0u);

    fr3 = 0.0f;
    r3 = rd32(r12);
    wr32(r13 + 0x38u, r3);
    wr32(r13 + 0x3cu, r3);
    r4 = rd32(r13 + 0x40u);
    r3 = rd32(r13 + 0x44u);
    wr32(r13 + 0x40u, r3);
    wr32(r13 + 0x44u, r4);
    wr32(r13 + 0x4cu, param_3);
    wrf32(r13 + 0x34u, fr3);
    wr32(r13 + 0x5cu, r12);

    args.r[0] = r12;
    args.r[1] = 0u;
    args.r[2] = rd32(r13 + 0x48u);
    ret = tc_call(0x8c0500eau, &args);

    wr32(r13 + 0x54u, ret);
    wr32(r13 + 0x50u, 0u);
    r2 = rd32(r13 + 0x48u);
    r3 = rd32(r2);
    wr32(r13 + 0x58u, r3);
    wr32(r13, 0u);
}
