#include "tc_rt.h"

void fn_8c03eef8(s32 param_1)
{
    u32 r13;
    u32 r12;
    u32 r0;
    TcArgs args = {0};

    r13 = (u32)param_1 * 620u;
    r13 = r13 + 0x8c0d5904u;
    r12 = rd32(r13 + 132u);
    if (r12 == 0) {
        return;
    }
    if (rd32(r13 + 148u) != 0) {
        return;
    }
    args.r[0] = r12;
    r0 = tc_call(0x8c03b8bau, &args);
    if (r0 != 0) {
        return;
    }
    if ((rd32(r12 + 100u) & 2u) != 0) {
        return;
    }
    args.r[0] = r13;
    tc_call(0x8c03a824u, &args);
}
