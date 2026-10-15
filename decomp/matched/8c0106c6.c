#include "tc_rt.h"

void fn_8c0106c6(s32 param_1, s32 param_2)
{
    u32 r4 = (u32)param_1;
    u32 r5 = (u32)param_2;
    u32 r6;
    u32 r3;
    TcArgs args = {0};

    r6 = rd32(r4 + 0x10cu);
    r3 = rd32(r6 + 0x78u);
    if (r3 != r5) {
        wr32(r6 + 0x78u, r5);
        args.r[0] = r4;
        args.r[1] = r5;
        (void)tc_call(0x8c010678u, &args);
    }
}
