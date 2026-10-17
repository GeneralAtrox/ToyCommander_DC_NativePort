#include "tc_rt.h"

void fn_8c08e2ac(s32 param_1)
{
    /* tst r4,r4 / bt -> rts when r4 == 0 */
    if (param_1 != 0) {
        /* mov #0,r2 / mov.l r2,@(0x18,r4) */
        wr32((u32)param_1 + 0x18u, 0u);
    }
    /* rts / nop */
}
