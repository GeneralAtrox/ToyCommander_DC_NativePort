#include "tc_rt.h"

/* Round param_1 up to a multiple of 4 and return it.
 * The original also stores the result to the stack slot at r15 before
 * popping it again; that slot is dead and the stack address is not part of
 * the runtime interface, so the store is not reproduced. */
u32 fn_8c01be76(s32 param_1)
{
    u32 r4 = (u32)param_1;

    r4 = r4 + 3u;
    r4 = r4 & 0xfffffffcu;
    return r4;
}
