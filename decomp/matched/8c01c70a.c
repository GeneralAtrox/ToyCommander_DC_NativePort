#include "tc_rt.h"

s32 fn_8c01c70a(u32 param_1)
{
    TcArgs args = {0};
    u32 r0_1;
    u32 r0_2;
    u32 r0_3;

    /* mov.l r13,@-r15 ; sts.l PR,@-r15 ; add #-0x8,r15 */
    wr32(0x8cffdffcu, sh4_r(13));
    wr32(0x8cffdff8u, 0u);
    /* r15 is now 0x8cffdff0 */

    /* bsr 0x8c01ca2c (r4 = param_1); mov.l r0,@r15 */
    args.r[0] = param_1;
    r0_1 = tc_call(0x8c01ca2cu, &args);
    wr32(0x8cffdff0u, r0_1);

    /* bsr 0x8c01ca2c (r4 = param_1); mov.l r0,@(0x4,r15) */
    args.r[0] = param_1;
    r0_2 = tc_call(0x8c01ca2cu, &args);
    wr32(0x8cffdff4u, r0_2);

    /* bsr 0x8c01ca2c (r4 = param_1) */
    args.r[0] = param_1;
    r0_3 = tc_call(0x8c01ca2cu, &args);

    /* mov.l @r15,r4 ; mov r0,r6 ; mov.l @(0x4,r15),r5 ; add #0x8,r15 ; lds.l @r15+,PR ; mov.l @r15+,r13 */
    args.r[0] = rd32(0x8cffdff0u);
    args.r[2] = r0_3;
    args.r[1] = rd32(0x8cffdff4u);

    /* jmp @r3 with r3 = 0x8c0207d4: tail call, void result */
    return (s32)tc_call(0x8c0207d4u, &args);
}
