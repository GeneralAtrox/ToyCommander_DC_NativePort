#include "tc_rt.h"

u32 fn_8c01d3fc(u32 param_1)
{
    TcArgs args = {0};
    u32 sp;
    u32 r0;

    /* mov.l r8,@-r15 ; sts.l PR,@-r15 ; add #-0x4,r15 : r15 = 0x8cffe000 - 12 */
    sp = 0x8cffe000u - 12u;

    /* mov.l r4,@r15 */
    wr32(sp, param_1);

    /* mov #0x0,r5 ; delay slot of jsr: mov.l @r4,r4 (loaded before the call) */
    args.r[0] = rd32(param_1);
    args.r[1] = 0u;

    /* jsr @r3 : call 0x8c016344 */
    r0 = tc_call(0x8c016344u, &args);

    /* mov.l r0,@r8 (r8 = param_1) */
    wr32(param_1, r0);

    /* mov #0x0,r0 ; return */
    return 0u;
}
