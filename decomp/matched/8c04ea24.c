#include "tc_rt.h"

void fn_8c04ea24(s32 param_1)
{
    TcArgs args = {{0, 0, 0, 0}, {0}};
    u32 r0;
    u32 target;

    args.r[0] = (u32)param_1;
    r0 = tc_call(0x8c04f1ca, &args);
    if (r0 == 0 && param_1 == 0) {
        return;
    }
    target = rd32(0x8c0dfc5c);
    if (target != 0) {
        args.r[0] = (u32)param_1;
        (void)tc_call(target, &args);
    }
    args.r[0] = (u32)param_1;
    (void)tc_call(0x8c04e9e0, &args);
    return;
}
