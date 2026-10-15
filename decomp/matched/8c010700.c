#include "tc_rt.h"

void fn_8c010700(s32 param_1, u32 param_2)
{
    TcArgs args;
    u32 loaded;

    loaded = rd32((u32)param_1 + 0x108u);
    wr32(0x8c0c6ba0u, (u32)param_1);
    wr32(0x8c0a76e4u, 0x8c0103c4u);
    args.r[0] = loaded;
    args.r[1] = param_2;
    args.r[2] = 0u;
    args.r[3] = 0u;
    args.fr[0] = 0.0f;
    args.fr[1] = 0.0f;
    args.fr[2] = 0.0f;
    args.fr[3] = 0.0f;
    args.fr[4] = 0.0f;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;
    (void)tc_call(0x8c05078cu, &args);
    wr32(0x8c0a76e4u, 0u);
}
