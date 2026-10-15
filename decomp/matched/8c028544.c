#include "tc_rt.h"

void fn_8c028544(u32 param_1, u32 param_2, u32 param_3, u32 param_4)
{
    /* fldi0 fr3; fmov.s fr3,@r4 */
    wrf32(param_4, 0.0f);
    /* fmov fr4,@(r4+4); fmov fr5,@(r4+8); fmov fr6,@(r4+12).
     * fr4..fr6 hold the raw 32-bit parameter patterns, so store the bits as-is. */
    wr32(param_4 + 4, param_1);
    wr32(param_4 + 8, param_2);
    wr32(param_4 + 12, param_3);
}
