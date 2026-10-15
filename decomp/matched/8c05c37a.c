#include "tc_rt.h"

void fn_8c05c37a(s32 param_1, u32 param_2)
{
    u32 r13 = (u32)param_1;
    u32 r5;
    u32 p34;
    u32 r6;
    TcArgs args = {{0}, {0}, {0}};

    r5 = rd32(r13 + 0x3c);
    if (r5 == 0) {
        return;
    }
    p34 = rd32(r13 + 0x34);
    if (p34 == 0) {
        return;
    }
    r6 = rd32(p34 + 0x38);
    args.r[0] = r13;
    args.r[1] = r5;
    args.r[2] = r6;
    args.r[3] = param_2;
    (void)tc_call(0x8c05c33eu, &args);
}
