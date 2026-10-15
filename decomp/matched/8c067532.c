#include "tc_rt.h"

void fn_8c067532(s32 param_1, s32 param_2)
{
    TcArgs args = {0};
    u32 obj;
    u32 flags;

    obj = 0x8c0fd894u + (u32)param_1 * 0x614u;
    args.r[0] = obj + 0x14u;
    args.r[1] = 0x600u;
    (void)tc_call(0x8c04eed8u, &args);
    flags = rd32(obj);
    wr32(obj, flags | 0x9u);
    if (param_2 == 0) {
        flags = rd32(obj);
        wr32(obj, flags & 0xfffffff7u);
    }
}
