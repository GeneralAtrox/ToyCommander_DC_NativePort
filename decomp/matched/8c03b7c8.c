#include "tc_rt.h"

u32 fn_8c03b7c8(s32 param_1, u32 param_2, u32 param_3, u32 param_4)
{
    u32 r1;
    u32 r2;
    u32 r3;
    u32 r4;

    /* The original spills r3 and r2 to the stack (@r15) as temporaries.
       They are never reloaded, and the stack address is not a parameter,
       so those scratch stores are not reproduced here. */
    r1 = rd32((u32)param_1 + 0x10cu);
    r4 = rd32(r1 + 0x20cu);
    if (r4 == 0u) {
        return 0u;
    }
    r2 = rd32(r4 + 0x38u);
    if (r2 == 0u) {
        return 0u;
    }

    r3 = rd32(r1 + 0x210u);
    r2 = rd32(r3 + 0x34u);
    r4 = rd32(r4 + 0x3cu);
    r3 = r2;
    r2 = rd32(r3 + 0xcu);
    wr32(param_4, r2);
    r3 = rd32(r4 + 0x4u);
    r3 = 0u - r3;
    wr32(param_2, r3);
    r2 = rd32(r4 + 0x8u);
    r2 = 0u - r2;
    wr32(param_3, r2);
    return 1u;
}
