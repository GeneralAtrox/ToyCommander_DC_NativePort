#include "tc_rt.h"

void fn_8c014c10(s32 param_1, s32 param_2, s32 param_3)
{
    TcArgs args = { { 0u, 0u, 0u, 0u }, { 0.0f } };
    u32 base;
    u32 r12;
    u32 r0;
    s32 r3;

    base = (u32)param_1;
    r12 = (u32)param_2;
    r3 = (s32)rd32(base + 0x10u);
    if ((u32)param_3 == (u32)r3) {
        args.r[0] = rd32(base + 0x8u);
        args.r[1] = (u32)param_2;
        args.r[2] = (u32)param_3;
        r0 = tc_call(0x8c067f80u, &args);
        if (r0 == r12) {
            return;
        }
    }
    r3 = (s32)rd32(base + 0xcu);
    if (param_3 < r3) {
        r12 = 0u - r12;
    }
    args.r[0] = base;
    args.r[1] = r12;
    (void)tc_call(0x8c014b6eu, &args);
    wr32(base + 0x10u, (u32)param_3);
}
