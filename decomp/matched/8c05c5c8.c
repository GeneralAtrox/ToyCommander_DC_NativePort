#include "tc_rt.h"

void fn_8c05c5c8(u32 param_1, u32 param_2)
{
    /* sts.l PR,@-r15 is not reproduced: the PR value is not available here. */
    TcArgs a = {0};
    TcArgs b = {0};
    u32 r0;

    /* add #-0x8,r15; mov.l r4,@(0x4,r15); mov.l r5,@r15 */
    wr32(0x8cffdff8u, param_1);
    wr32(0x8cffdff4u, param_2);

    /* mov.l @r15,r4 ; mov.l @(0x4,r15),r6 ; mov.l @(0x4,r5),r5 ; jsr @r3 ; _mov.l @r4,r4 */
    a.r[0] = rd32(param_2);
    a.r[1] = rd32(param_2 + 4u);
    a.r[2] = param_1;
    r0 = tc_call(0x8c04f71cu, &a);

    /* mov #0x1,r5 ; mov r0,r4 ; add #0x8,r15 ; bra 0x8c05c90c ; _lds.l @r15+,PR */
    b.r[0] = r0;
    b.r[1] = 1u;
    (void)tc_call(0x8c05c90cu, &b);
}
