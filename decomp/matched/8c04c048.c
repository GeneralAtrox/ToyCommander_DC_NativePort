#include "tc_rt.h"

u32 fn_8c04c048(s32 param_1)
{
    u32 r4 = (u32)param_1;
    u32 r5 = 0x8c10f52cu;

    /* cmp/pl r4; bt skips the block when r4 > 0 (signed) */
    if ((s32)r4 <= 0) {
        r4 = 0u - r4;
        wr32(r5 + 0x78cu, r4 + 1u);
    }
    wr32(r5 + 0x754u, r4 - 1u);
    return 0u;
}
