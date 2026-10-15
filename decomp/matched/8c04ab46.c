#include "tc_rt.h"

void fn_8c04ab46(s32 param_1)
{
    u32 r15;
    u32 r3;
    u32 r5;
    TcArgs args = {0};

    r15 = 0x8cfffff0u;
    r15 = r15 - 4u;
    r3 = (u32)param_1;
    wr32(r15, (u32)param_1);
    if (r3 == 0u) {
        return;
    }
    r3 = 0x8c06ea36u;
    args.r[0] = 0x8c0a7328u;
    r5 = rd32(r15);
    args.r[1] = r5;
    (void)tc_call(r3, &args);
    return;
}
