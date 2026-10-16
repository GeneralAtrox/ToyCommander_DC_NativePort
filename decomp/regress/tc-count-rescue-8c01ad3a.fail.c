#include "tc_rt.h"

/* Broken control: the count is read once at entry (the original reads @(4,param_1) again after every store, so a
 * store that overwrites the count word changes the number of iterations). */
void fn_8c01ad3a(u32 param_1, u32 param_2)
{
    u32 i;
    u32 n = rd32(param_1 + 4u);

    for (i = 0; i < n; i++) {
        wr32(rd32(param_1) + (i << 4) + 0xcu, param_2);
    }
}
