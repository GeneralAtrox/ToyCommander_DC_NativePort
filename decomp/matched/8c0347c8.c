#include "tc_rt.h"

void fn_8c0347c8(s32 param_1)
{
    u32 base = (u32)param_1;
    TcArgs args = { { 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0, 0, 0 } };
    u32 flags;

    flags = rd32(base + 0x114u);
    wr32(base + 0x114u, flags | 1u);
    wr32(base + 0x10Cu, 0u);
    args.r[0] = base + 0x54u;
    tc_call(0x8c034768u, &args);
}
