#include "tc_rt.h"

void fn_8c05ff8c(u32 param_1)
{
    u32 r2;
    u32 r3;
    TcArgs args = {{0}, {0}, {0}, {0}};
    f32 fr0;
    f32 fr4;

    r3 = rd32(param_1 + 0x10);
    r2 = rd32(param_1 + 0x14);
    wr32(param_1, r3);
    wr32(param_1 + 0x4, r2);
    r3 = rd32(param_1 + 0x18);
    wr32(param_1 + 0x8, r3);

    args.r[0] = param_1 + 0x40;
    fr0 = tc_callf(0x8c0612e4, &args);

    fr0 = sh4_fsqrt_rm(fr0);
    fr4 = fr0;
    wrf32(param_1 + 0xc, fr4);
}
