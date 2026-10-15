#include "tc_rt.h"

void fn_8c049f80(s32 param_1)
{
    TcArgs args;
    u32 r4;

    /* add #0x4,r4 ; mov.l @(0x14,r4),r4 (delay slot of jsr) */
    r4 = (u32)param_1 + 4u;
    r4 = rd32(r4 + 0x14u);

    /* jsr @r3 with r3 = 0x8c069e74 */
    args.r[0] = r4;
    (void)tc_call(0x8c069e74u, &args);
}
