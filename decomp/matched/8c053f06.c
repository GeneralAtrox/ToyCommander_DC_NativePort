#include "tc_rt.h"

void fn_8c053f06(f32 param_1, f32 param_2, s32 param_3)
{
    u32 base = (u32)param_3;
    f32 sq1;
    f32 sq2;
    TcArgs args = { { 0u, 0u, 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };

    sq1 = param_1 * param_1;
    wrf32(base + 0x4cu, sq1);
    sq2 = param_2 * param_2;
    wrf32(base + 0x50u, sq2);

    args.r[0] = base;
    args.fr[0] = param_1;
    args.fr[1] = param_2;
    tc_call(0x8c053ebcu, &args);
}
