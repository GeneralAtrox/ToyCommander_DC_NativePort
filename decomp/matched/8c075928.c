#include "tc_rt.h"

s32 fn_8c075928(u32 param_1, u32 param_2)
{
    TcArgs a = {{0}, {0}, {0}, {0}};
    u32 g;
    u32 v4;
    u32 v5;

    /* add #-8,r15; mov.l r4,@r15; mov.l r5,@(4,r15) */
    wr32(0x8cffe000u - 8u, param_1);
    wr32(0x8cffe000u - 4u, param_2);

    /* mov.l @(global),r3 ; mov.l @r4,r4 ; mov.l @r5,r5 */
    g = rd32(0x8c1128b0u);
    v4 = rd32(param_1);
    v5 = rd32(param_2);

    /* add r3,r4 ; add r3,r5 ; jmp @r1 (delay slot: add #8,r15) */
    a.r[0] = v4 + g;
    a.r[1] = v5 + g;

    /* jmp @r1 to 0x8c04f7b0: tail call, result is returned to our caller (void) */
    return (s32)tc_call(0x8c04f7b0u, &a);
}
