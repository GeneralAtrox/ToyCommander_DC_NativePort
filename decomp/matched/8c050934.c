#include "tc_rt.h"

u32 fn_8c050934(s32 param_1, u32 param_2, u32 param_r6)
{
    u32 r13;
    u32 r3;
    TcArgs args = {0};

    if (param_1 == 0) {
        return 0;
    }
    r13 = rd32((u32)param_1 + 0x38u);
    if (r13 == 0) {
        return 0;
    }
    r3 = rd32(r13 + 0x5cu);
    if (r3 == 0) {
        return 0;
    }
    if (param_2 < rd32(r3 + 0x4u)) {
        args.r[0] = r13;
        args.r[1] = param_2;
        args.r[2] = param_r6;
        (void)tc_call(0x8c06f2b8u, &args);
        return 1;
    }
    return 0;
}
