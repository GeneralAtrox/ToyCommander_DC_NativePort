#include "tc_rt.h"

u32 fn_8c05cc4e(s32 param_1)
{
    TcArgs args;

    if (param_1 == 0) {
        return 0;
    }
    args.r[0] = 0x8c0a7c10u;
    args.r[1] = rd32((u32)param_1 + 0x34u);
    args.r[2] = 0;
    args.r[3] = 0;
    args.fr[0] = 0.0f;
    args.fr[1] = 0.0f;
    args.fr[2] = 0.0f;
    args.fr[3] = 0.0f;
    args.fr[4] = 0.0f;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;
    args.s[0] = 0;
    args.s[1] = 0;
    args.s[2] = 0;
    args.s[3] = 0;
    args.s[4] = 0;
    args.s[5] = 0;
    args.s[6] = 0;
    args.s[7] = 0;
    return tc_call(0x8c06eba6u, &args);
}
