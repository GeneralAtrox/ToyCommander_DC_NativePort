#include "tc_rt.h"

u32 fn_8c0334d0(void)
{
    TcArgs args = { 0 };
    u32 flags;

    flags = rd32(0x8c0a5a6cu);
    wr32(0x8c0a5a6cu, flags | 0x00800000u);
    if ((s32)rd32(0x8c0a72a8u) < 0) {
        return 1u;
    }
    args.r[0] = 0x8c0a5a6cu;
    return tc_call(0x8c033238u, &args);
}
