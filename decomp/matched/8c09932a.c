#include "tc_rt.h"

u32 fn_8c09932a(s32 param_1)
{
    /* rts; delay slot: mov.l @(0x10,r4),r0 */
    return rd32((u32)param_1 + 0x10u);
}
