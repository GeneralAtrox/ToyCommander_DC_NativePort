#include "tc_rt.h"

void fn_8c07607c(s32 param_1, s32 param_2)
{
    u32 r12 = (u32)param_1;
    u32 r13 = (u32)param_2;
    u32 r3 = rd32(r12 + 0x230u);
    u32 r2 = rd32(r3 + 0xcu);

    if ((s32)r13 < (s32)r2) {
        TcArgs args = {0};
        args.r[0] = rd32(r12 + 0x230u);
        args.r[1] = r13;
        (void)tc_call(0x8c076d44u, &args);
        wr32(r12 + 0x224u, r13);
    }
}
