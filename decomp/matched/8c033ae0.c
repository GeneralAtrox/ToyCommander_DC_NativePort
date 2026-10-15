#include "tc_rt.h"

s32 fn_8c033ae0(s32 param_1)
{
    TcArgs args = {0};
    u32 r12;
    u32 r8;
    u32 r0;
    u32 r2;
    u32 r3;

    r12 = (u32)param_1 * 0x1cu;
    r8 = rd32(0x8c0c78a0u);
    r8 = r8 + 0x12cu;

    args.r[0] = r12;
    r0 = tc_call(0x8c04f0ccu, &args);
    wr32(r8, r0);

    r3 = rd32(0x8c0c78a0u);
    r2 = rd32(r3 + 0x12cu);
    if (r2 == 0) {
        return 0;
    }

    wr32(r3 + 0x138u, (u32)param_1);
    args.r[0] = 0;
    tc_call(0x8c033aa4u, &args);
    return (s32)r12;
}
