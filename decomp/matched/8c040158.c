#include "tc_rt.h"

void fn_8c040158(s32 param_1)
{
    TcArgs args = {{0u, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};
    u32 addr;

    /* mov.w #0x26c,r3; mul.l r3,r4; sts MACL,r4; add r2,r4 (r2 = 0x8c0d5904) */
    addr = (u32)param_1 * 0x26cu;
    addr = addr + 0x8c0d5904u;

    /* mov.w #0x84,r0; delay slot: mov.l @(r0,r4),r4 */
    args.r[0] = rd32(addr + 0x84u);

    /* jmp @r3 -> 0x8c03bbc0 (tail call, original return value is discarded here) */
    (void)tc_call(0x8c03bbc0u, &args);
}
