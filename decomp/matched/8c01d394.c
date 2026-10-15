#include "tc_rt.h"

static TcArgs tc_args4(u32 r4, u32 r5, u32 r6, u32 r7)
{
    TcArgs a = {{r4, r5, r6, r7}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    return a;
}

u32 fn_8c01d394(u32 param_r4)
{
    TcArgs a;
    TcArgs b;
    u32 r0;

    a = tc_args4(param_r4, 0, 0, 0);
    r0 = tc_call(0x8c01ca2c, &a);

    b = tc_args4(rd32(0x8c0a72bc), r0, 0, 0);
    (void)tc_call(0x8c04916a, &b);

    return 0;
}
