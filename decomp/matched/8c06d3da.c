#include "tc_rt.h"

u32 fn_8c06d3da(u32 param_1)
{
    TcArgs args1 = {{param_1, 0x200u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}, {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u}, {0u, 0u, 0u, 0u}};
    TcArgs args2 = {{param_1, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}, {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u}, {0u, 0u, 0u, 0u}};
    TcArgs args3 = {{param_1, 0x400u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}, {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u}, {0u, 0u, 0u, 0u}};
    u32 r0;

    r0 = tc_call(0x8c08d638u, &args1);
    if ((s32)r0 < 0) {
        return 0xfffffffeu;
    }
    r0 = tc_call(0x8c06d368u, &args2);
    wr32(0x8cffdff4u, r0);
    (void)tc_call(0x8c08d638u, &args3);
    r0 = rd32(0x8cffdff4u);
    return r0;
}
