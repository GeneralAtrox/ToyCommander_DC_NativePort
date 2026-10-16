#include "tc_rt.h"

s32 fn_8c01c77e(u32 param_1)
{
    TcArgs args = { 0 };
    u32 uVar1;
    u32 uVar2;

    /* 8c01c77e: sts.l PR,@-r15 is not modelled: tc_rt.h exposes no PR accessor. */
    /* 8c01c784: mov.l r4,@r15, with r15 = 0x8cffe000 - 12 (after add #-0x8 and the -4 push) */
    wr32(0x8cffdff4u, param_1);
    args.r[0] = param_1;
    uVar1 = tc_call(0x8c01ca2c, &args);
    /* 8c01c786: mov.l r0,@(0x4,r15) */
    wr32(0x8cffdff8u, uVar1);
    /* 8c01c788: mov.l @r15,r4 (delay slot of the second bsr) */
    args.r[0] = rd32(0x8cffdff4u);
    uVar2 = tc_call(0x8c01ca2c, &args);
    /* 8c01c78c: mov.l @(0x4,r15),r4; 8c01c78e: mov r0,r5 */
    args.r[0] = rd32(0x8cffdff8u);
    args.r[1] = uVar2;
    /* 8c01c796: jmp @r3 to 8c021c56 (tail call); its delay slot restores PR */
    return (s32)tc_call(0x8c021c56, &args);
    
}
