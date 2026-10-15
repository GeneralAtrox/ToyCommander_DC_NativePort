#include "tc_rt.h"

u32 fn_8c057514(void)
{
    TcArgs args;
    u32 r;

    args.r[0] = 0x8c0a79d4;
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

    r = tc_call(0x8c06c278, &args);
    if (r == 0) {
        TcArgs none;
        none.r[0] = 0;
        none.r[1] = 0;
        none.r[2] = 0;
        none.r[3] = 0;
        none.fr[0] = 0.0f;
        none.fr[1] = 0.0f;
        none.fr[2] = 0.0f;
        none.fr[3] = 0.0f;
        none.fr[4] = 0.0f;
        none.fr[5] = 0.0f;
        none.fr[6] = 0.0f;
        none.fr[7] = 0.0f;
        (void)tc_call(0x8c0574a0, &none);
        return 1;
    }
    return 0;
}
