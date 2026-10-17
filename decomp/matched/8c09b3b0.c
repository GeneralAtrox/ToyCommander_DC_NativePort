#include "tc_rt.h"

u32 fn_8c09b3b0(s32 param_1, s32 param_2)
{
    TcArgs a = {{0u, 0u, 0u, 0u},
                {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
                {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u},
                {0u, 0u, 0u, 0u}};
    u32 saved_r14;
    u32 sp;
    u32 r14;
    u32 r0;
    u32 r2;
    u32 addr;

    saved_r14 = 0u;
    sp = 0x8cffe000u;

    sp = sp - 4u;
    wr32(sp, saved_r14);
    sp = sp - 4u;
    wr32(sp, 0u);
    sp = sp - 4u;
    wr32(sp, (u32)param_2);

    r14 = (u32)param_1;
    a.r[0] = r14;
    r0 = tc_call(0x8c09b1eeu, &a);

    r2 = rd32(sp);
    if (r0 == r2) {
        wr32(r14 + 0x10fcu, 0u);
        a.r[0] = r14;
        return tc_call(0x8c09b1eeu, &a);
    }

    addr = r14 + 0x1044u;
    r2 = rd32(addr);
    r2 = r2 - 4u;
    wr32(addr, r2);
    return 0xffffffffu;
}
