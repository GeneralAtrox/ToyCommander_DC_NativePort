#include "tc_rt.h"

void fn_8c0531a0(s32 param_1, u32 param_r5)
{
    TcArgs args = {0};
    u32 r4 = (u32)param_1;

    if (r4 == 0) {
        r4 = rd32(0x8c0fc384);
    }
    if (rd32(r4 + 8) == 0xffffffffu) {
        return;
    }
    args.r[0] = r4;
    args.r[1] = param_r5;
    (void)tc_call(0x8c0749aa, &args);
    return;
}
