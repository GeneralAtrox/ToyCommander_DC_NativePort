#include "tc_rt.h"

u32 fn_8c028528(u32 param_1, u32 param_2)
{
    u32 r5;

    /* mov r4,r5 ; add #0x8,r5 */
    r5 = param_2 + 0x8;

    /* fmov.s fr4,@r4 : fr4 is passed as its raw 32-bit pattern in param_1 */
    wr32(param_2, param_1);
    /* fmov.s fr4,@r5 */
    wr32(r5, param_1);
    /* fmov.s fr4,@-r5 */
    r5 = r5 - 0x4;
    wr32(r5, param_1);

    /* rts ; mov r4,r0 */
    return param_2;
}
