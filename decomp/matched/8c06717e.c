#include "tc_rt.h"

u32 fn_8c06717e(u32 param_1)
{
    TcArgs args;
    u32 r0;

    args.r[0] = param_1;
    args.r[1] = 0;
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

    r0 = tc_call(0x8c0b6160u, &args);
    if (r0 == 1) {
        return 3;
    }
    return 0;
}
