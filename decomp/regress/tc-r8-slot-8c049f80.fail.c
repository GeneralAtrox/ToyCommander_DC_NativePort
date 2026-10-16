#include "tc_rt.h"

/* FAIL fixture (rule R8, a true positive): reads the callee's first instruction word as data instead of the field
 * at param_1+0x18. The pass fixture is the delay-slot case R8 once flagged falsely: `jsr @r3` with a load in its
 * delay slot (Ghidra folds the slot's LOAD into the jsr's p-code, and @r3 is code). */

void fn_8c049f80(s32 param_1)
{
    TcArgs args;
    u32 r4;

    /* add #0x4,r4 ; mov.l @(0x14,r4),r4 (delay slot of jsr) */
    r4 = (u32)param_1 + 4u;
    r4 = rd32(0x8c069e74u);

    /* jsr @r3 with r3 = 0x8c069e74 */
    args.r[0] = r4;
    (void)tc_call(0x8c069e74u, &args);
}
