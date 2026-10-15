#include "tc_rt.h"

s32 fn_8c04f572(u32 param_1)
{
    TcArgs args = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}};
    u32 r13 = param_1;
    u32 r0;
    u32 r3;
    u32 r5;

    if (r13 == 0) {
        r13 = 0x8c0fc0ecu;
    }
    args.r[0] = param_1;
    r0 = tc_call(0x8c0b497eu, &args);
    r3 = rd32(r13);
    r5 = r0 - r3;
    wr32(r13, r0);
    wr32(r13 + 4u, r5);
    return (s32)r5;
}
