#include "tc_rt.h"

void fn_8c050476(s32 param_1)
{
    TcArgs args = {{0}, {0}};
    u32 r2;

    if ((u32)param_1 == 0) {
        return;
    }
    r2 = rd32((u32)param_1 + 0x10);
    if (r2 == 0) {
        return;
    }
    args.r[0] = rd32((u32)param_1 + 0x10);
    (void)tc_call(0x8c04f102, &args);
}
