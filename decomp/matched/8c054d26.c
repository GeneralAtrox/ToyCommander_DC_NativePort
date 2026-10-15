#include "tc_rt.h"

void fn_8c054d26(u32 param_1, f32 param_fr4, f32 param_fr5, u32 param_r5)
{
    TcArgs args = {{0}, {0}};

    if (param_1 == 0) {
        param_1 = 0x8c0fc490;
    }
    args.r[0] = param_1;
    args.r[1] = param_r5;
    args.fr[0] = param_fr4;
    args.fr[1] = param_fr5;
    tc_call(0x8c074aea, &args);
}
