#include "tc_rt.h"

u32 fn_8c04de9c(u32 param_r5)
{
    u32 global_addr = 0x8c0a7598u;
    u32 g = rd32(global_addr);
    TcArgs args = {0};
    u32 r0;

    if (g == 0xffffffffu) {
        return 0xffffffffu;
    }

    args.r[0] = g + 1u;
    args.r[1] = param_r5;
    r0 = tc_call(0x8c04dc3cu, &args);
    wr32(global_addr, r0);

    if (r0 == 0xffffffffu) {
        return 0xffffffffu;
    }
    return 0u;
}
