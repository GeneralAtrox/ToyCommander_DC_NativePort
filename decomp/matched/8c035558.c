#include "tc_rt.h"

u32 fn_8c035558(u32 param_1, u32 param_2, u32 param_3, u32 param_4)
{
    /* mov r4,r5; add #0x8,r5; fmov.s fr6,@r5 */
    wr32(param_4 + 8, param_3);
    /* fmov.s fr5,@-r5 (r5 = r4+4 before the store) */
    wr32(param_4 + 4, param_2);
    /* fmov.s fr4,@r4 */
    wr32(param_4, param_1);
    /* rts; _mov r4,r0 */
    return param_4;
}
