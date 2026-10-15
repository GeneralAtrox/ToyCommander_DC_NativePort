#include "tc_rt.h"

void fn_8c058012(s32 param_1)
{
    TcArgs args = {0};
    u32 r13 = (u32)param_1;

    if (rd32(0x8c0a7bd0u) == r13) {
        return;
    }
    args.r[0] = (r13 != 0u) ? 1u : 0u;
    tc_call(0x8c06bd88u, &args);
    wr32(0x8c0a7bd0u, r13);
}
