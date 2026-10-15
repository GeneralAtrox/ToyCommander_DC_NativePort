#include "tc_rt.h"

u32 fn_8c0432d6(u32 param_1)
{
    TcArgs args = { { param_1, 0u, 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
    u32 g0;
    u32 ret;
    u32 g1;
    u32 v;

    g0 = rd32(0x8c0c78a0u);
    ret = tc_call(0x8c04f0ccu, &args);
    wr32(0xccu + g0, ret);

    g1 = rd32(0x8c0c78a0u);
    v = rd32(0xccu + g1);
    if (v == 0u) {
        return 0u;
    }
    wr32(0xd0u + g1, param_1);
    return param_1;
}
