#include "tc_rt.h"

void fn_8c04041a(s32 param_1)
{
    u32 slot;
    u32 obj;
    TcArgs args = { 0 };

    slot = 0x8c0d5904u + (u32)param_1 * 620u;
    obj = rd32(slot + 132u);
    if (obj == 0u) {
        return;
    }
    if ((rd32(obj + 100u) & 2u) != 0u) {
        wr32(slot + 332u, 0u);
        return;
    }
    args.r[0] = obj;
    if (tc_call(0x8c03b8bau, &args) != 0u) {
        return;
    }
    args.r[0] = slot;
    (void)tc_call(0x8c03aa4cu, &args);
}
