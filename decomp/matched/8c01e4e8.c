#include "tc_rt.h"

/* Frame: entry r15 = 0x8cffe000; push r13 and PR, then sub #12 -> r15 = 0x8cffdfec.
 * Locals at r15+0, r15+4, r15+8. */
u32 fn_8c01e4e8(u32 param_1)
{
    TcArgs args = { { param_1, 0u, 0u, 0u },
                    { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
                    { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
                    { 0u, 0u, 0u, 0u } };
    u32 sp = 0x8cffdfec;
    u32 v0;
    u32 v1;
    u32 v2;
    u32 v3;

    v0 = tc_call(0x8c01ca2c, &args);
    wr32(sp, v0);
    v1 = tc_call(0x8c01ca2c, &args);
    wr32(sp + 4, v1);
    v2 = tc_call(0x8c01ca2c, &args);
    wr32(sp + 8, v2);
    v3 = tc_call(0x8c01ca2c, &args);

    args.r[0] = v0;
    args.r[1] = v1;
    args.r[2] = v2;
    args.r[3] = v3;
    (void)tc_call(0x8c023464, &args);

    return 0;
}
