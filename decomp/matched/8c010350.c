#include "tc_rt.h"

u32 fn_8c010350(u32 param_1)
{
    TcArgs args = {0};
    u32 base;
    u32 addr;
    u32 value;

    base = rd32(0x8c0c78a0u);
    addr = base + 0xe4u;
    args.r[0] = param_1;
    value = tc_call(0x8c04f0ccu, &args);
    wr32(addr, value);

    base = rd32(0x8c0c78a0u);
    value = rd32(base + 0xe4u);
    wr32(base + 0xe8u, value);

    base = rd32(0x8c0c78a0u);
    value = rd32(base + 0xe4u);
    if (value == 0) {
        return 0;
    }
    return param_1;
}
