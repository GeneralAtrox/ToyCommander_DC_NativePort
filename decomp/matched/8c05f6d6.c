#include "tc_rt.h"

u32 fn_8c05f6d6(u32 param_2, u32 param_3)
{
    TcArgs args = {{0}, {0}, {0}, {0}};
    u32 sp = 0x8cffe000u - 0x8u;

    wr32(sp + 0x4u, param_2);
    wr32(sp, param_3);
    args.r[0] = rd32(sp);
    args.r[1] = rd32(sp + 0x4u);
    return tc_call(0x8c05f580u, &args);
}
