#include "tc_rt.h"

u32 fn_8c039960(u32 param_1, s32 param_2)
{
    u32 r6 = param_1;
    s32 r5 = param_2;

    /* mov #0,r4 sits in the bf/s delay slot, so r4 is 0 on both paths
       and the stored value is always 0. */
    if (r5 > 0) {
        do {
            r5 -= 1;
            wr32(r6, 0u);
            r6 += 4;
        } while (r5 > 0);
    }
    return r6;
}
