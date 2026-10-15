#include "tc_rt.h"

u32 fn_8c054cfc(s32 param_1)
{
    TcArgs args;
    u32 guest = (u32)param_1;

    if (guest == 0) {
        return 0;
    }
    if (rd32(guest + 0x24) == 0) {
        return 0;
    }

    args.r[0] = 0x8c0fc490;
    args.r[1] = guest;
    args.r[2] = 0x38;
    args.r[3] = 0;
    for (int i = 0; i < 8; i++) {
        args.fr[i] = 0.0f;
    }
    (void)tc_call(0x8c04efa8, &args);
    return 1;
}
