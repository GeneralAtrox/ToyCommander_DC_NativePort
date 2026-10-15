#include "tc_rt.h"

u32 fn_8c01d456(u32 param_1)
{
    TcArgs a = {0};
    u32 r0;

    /* mov.l r4,@r15 : local at entry r15 - 12 (0x8cffe000 - 0xc) */
    wr32(0x8cffe000u - 12u, param_1);

    /* mov.l @r4,r4 (delay slot) ; mov #3,r5 ; jsr @r3 (0x8c016344) */
    a.r[0] = rd32(param_1);
    a.r[1] = 3;
    r0 = tc_call(0x8c016344u, &a);

    /* mov.l r0,@r8 : r8 == param_1 */
    wr32(param_1, r0);

    /* mov #0,r0 ; epilogue restores PR and r8 */
    return 0;
}
