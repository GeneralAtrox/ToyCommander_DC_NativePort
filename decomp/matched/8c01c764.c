#include "tc_rt.h"

void fn_8c01c764(u32 param_1)
{
    TcArgs args = {0};
    u32 sp;
    u32 first;
    u32 second;

    /* sts.l PR,@-r15 ; add #-8,r15 : frame at 0x8cffe000 - 12 */
    sp = 0x8cffdff4u;

    /* bsr 0x8c01ca2c with delay slot mov.l r4,@r15 */
    wr32(sp, param_1);
    args.r[0] = param_1;
    first = tc_call(0x8c01ca2cu, &args);

    /* mov.l r0,@(0x4,r15) */
    wr32(sp + 4u, first);

    /* bsr 0x8c01ca2c with delay slot mov.l @r15,r4 */
    args.r[0] = rd32(sp);
    second = tc_call(0x8c01ca2cu, &args);

    /* mov.l @(0x4,r15),r4 ; mov r0,r5 */
    args.r[0] = rd32(sp + 4u);
    args.r[1] = second;

    /* add #8,r15 ; jmp @r3 (0x8c021bb8) with delay slot lds.l @r15+,PR */
    (void)tc_call(0x8c021bb8u, &args);
    return;
}
