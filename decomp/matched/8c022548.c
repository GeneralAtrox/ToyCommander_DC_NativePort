#include "tc_rt.h"

void fn_8c022548(s32 param_1)
{
    TcArgs args = {{0u, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};
    u32 global_a;
    u32 global_b;

    global_a = rd32(0x8c0a7790u);
    if ((u32)param_1 == global_a) {
        return;
    }

    global_b = rd32(0x8c0a7788u);
    if (global_b != 2u) {
        return;
    }

    args.r[0] = (u32)param_1;
    (void)tc_call(0x8c056db4u, &args);
    return;
}
