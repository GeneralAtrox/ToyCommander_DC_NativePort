#include "tc_rt.h"

void fn_8c053efc(f32 param_1, s32 param_2)
{
    TcArgs args = {0};
    f32 fr3;

    fr3 = param_1;
    fr3 = fr3 * param_1;
    wrf32((u32)param_2 + 0x50u, fr3);
    args.r[0] = (u32)param_2;
    (void)tc_call(0x8c053ebcu, &args);
    return;
}
