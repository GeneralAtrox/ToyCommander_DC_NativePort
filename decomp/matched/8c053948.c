#include "tc_rt.h"

u32 fn_8c053948(void)
{
    TcArgs args = { { 0u, 0u, 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
    u32 r3;

    if (rd32(0x8c0fc38cu) == 0) {
        args.r[0] = 24000u;
        r3 = tc_call(0x8c04f116u, &args);
        wr32(0x8c0fc38cu, r3);
        if (r3 == 0) {
            return 0;
        }
    }

    if (rd32(0x8c0fc390u) == 0) {
        args.r[0] = 32000u;
        r3 = tc_call(0x8c04f116u, &args);
        wr32(0x8c0fc390u, r3);
        if (r3 == 0) {
            args.r[0] = rd32(0x8c0fc38cu);
            tc_call(0x8c04f102u, &args);
            wr32(0x8c0fc38cu, 0u);
            return 0;
        }
    }

    if (rd32(0x8c0fc394u) != 0) {
        return 1;
    }
    args.r[0] = 24000u;
    r3 = tc_call(0x8c04f116u, &args);
    wr32(0x8c0fc394u, r3);
    if (r3 != 0) {
        return 1;
    }

    args.r[0] = rd32(0x8c0fc390u);
    tc_call(0x8c04f102u, &args);
    wr32(0x8c0fc390u, 0u);

    args.r[0] = rd32(0x8c0fc38cu);
    tc_call(0x8c04f102u, &args);
    wr32(0x8c0fc38cu, 0u);
    return 0;
}
