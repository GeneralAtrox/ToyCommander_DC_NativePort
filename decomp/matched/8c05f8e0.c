#include "tc_rt.h"

u32 fn_8c05f8e0(u32 param_1, u32 param_2)
{
    TcArgs args = {0};
    u32 sp = 0x8cffe000u;

    /* add #-0x8,r15 */
    sp = sp - 0x8u;
    /* mov.l r4,@(0x4,r15); mov.l r5,@r15 */
    wr32(sp + 0x4u, param_1);
    wr32(sp, param_2);
    /* mov.l @r15,r4; mov.l @(0x4,r15),r5 */
    args.r[0] = rd32(sp);
    args.r[1] = rd32(sp + 0x4u);
    /* bra 0x8c05f7f8; _add #0x8,r15 (tail call) */
    return tc_call(0x8c05f7f8u, &args);
}
