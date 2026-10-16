#include "tc_rt.h"

/* Stores param_2 at +0xc of each 16-byte record of the array at @(0,param_1); the count is @(4,param_1), read
 * again after every store. */
void fn_8c01ad3a(u32 param_1, u32 param_2)
{
    u32 i;

    for (i = 0; i < rd32(param_1 + 4u); i++) {
        wr32(rd32(param_1) + (i << 4) + 0xcu, param_2);
    }
}
