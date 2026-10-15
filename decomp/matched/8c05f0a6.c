#include "tc_rt.h"

u32 fn_8c05f0a6(u32 param_1, u32 param_2, u32 param_3)
{
    TcArgs args = {{param_1, param_2, param_3, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}, {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u}};
    u32 sp = 0x8cffe000u;
    u32 r0;

    /* Frame stores: r15 is 0x8cffe000 at entry, the frame is 16 bytes below it. */
    wr32(sp - 16u, param_1);
    wr32(sp - 12u, param_2);
    wr32(sp - 8u, param_3);

    r0 = tc_call(0x8c05ed5cu, &args);
    if (r0 == 0u) {
        return 0u;
    }

    tc_call(0x8c05b2fcu, &args);
    return 1u;
}
