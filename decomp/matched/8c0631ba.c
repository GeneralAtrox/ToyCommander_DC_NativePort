#include "tc_rt.h"

s32 fn_8c0631ba(s32 param_1, s32 param_2, f32 param_fr4)
{
    TcArgs args = {0};
    u32 r3;
    u32 r1;

    args.r[0] = (u32)param_1;
    args.r[1] = (u32)param_2;
    args.fr[0] = param_fr4;
    (void)tc_call(0x8c06263a, &args);

    r3 = rd32((u32)param_2 + 0x24);
    r1 = rd32((u32)param_2 + 0x28);
    wr32((u32)param_1 + 0x24, r3);
    wr32((u32)param_1 + 0x28, r1);
    r3 = rd32((u32)param_2 + 0x2c);
    wr32((u32)param_1 + 0x2c, r3);

    return param_1;
}
