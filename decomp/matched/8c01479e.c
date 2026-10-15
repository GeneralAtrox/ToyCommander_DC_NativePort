#include "tc_rt.h"

void fn_8c01479e(u32 param_1)
{
    TcArgs args;
    f32 fr3;

    args.r[0] = 0;
    args.r[1] = 0;
    args.r[2] = 0;
    args.r[3] = 0;
    fr3 = 1.0f;
    fr3 = -fr3;
    wrf32(param_1, fr3);
    fr3 = 1.0f;
    wrf32(param_1 + 4, fr3);
    args.r[0] = param_1;
    tc_call(0x8c014788, &args);
}
