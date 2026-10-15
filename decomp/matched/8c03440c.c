#include "tc_rt.h"

u32 fn_8c03440c(u32 param_1)
{
    TcArgs args = {{0}};
    u32 base;
    u32 slot;
    u32 value;

    base = rd32(0x8c0c78a0u);
    slot = 172u + base;
    args.r[0] = param_1;
    value = tc_call(0x8c04f0ccu, &args);
    wr32(slot, value);

    base = rd32(0x8c0c78a0u);
    value = rd32(172u + base);
    wr32(184u + base, value);

    base = rd32(0x8c0c78a0u);
    value = rd32(172u + base);
    if (value == 0u) {
        return 0u;
    }

    base = rd32(0x8c0c78a0u);
    wr32(188u + base, param_1);

    base = rd32(0x8c0c78a0u);
    args.r[0] = rd32(172u + base);
    (void)tc_call(0x8c05b3fcu, &args);
    return param_1;
}
