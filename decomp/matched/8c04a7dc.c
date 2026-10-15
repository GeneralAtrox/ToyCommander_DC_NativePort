#include "tc_rt.h"

void fn_8c04a7dc(u32 param_1, s32 param_2)
{
    u32 addr;

    /* r4 = param_2 * 9 * 4 = param_2 * 36; fmov fr4,@(r0,r4) with r0 = 0x8c0d99c0 */
    addr = 0x8c0d99c0u + (u32)param_2 * 36u;
    wr32(addr, param_1);
}
