#include "tc_rt.h"

u32 fn_8c01e6c2(u32 param_1)
{
    TcArgs a = { { 0 }, { 0 }, { 0 }, { 0 } };
    u32 sp = 0x8cffe000u;
    u32 uVar1;
    u32 uVar2;

    /* sts.l PR,@-r15 ; add #-0x8,r15 ; mov.l r4,@r15 : PR slot is sp-4, r4 goes to sp-12 */
    wr32(sp - 12u, param_1);

    /* jsr 8c01ca2c (r4 = param_1) */
    a.r[0] = param_1;
    uVar1 = tc_call(0x8c01ca2cu, &a);

    /* mov.l r0,@(0x4,r15) */
    wr32(sp - 8u, uVar1);

    /* jsr 8c01ca2c (r4 = @r15) */
    a.r[0] = rd32(sp - 12u);
    uVar2 = tc_call(0x8c01ca2cu, &a);

    /* mov r0,r5 ; jsr 8c02130a (r4 = @(0x4,r15), r5 = uVar2) */
    a.r[0] = rd32(sp - 8u);
    a.r[1] = uVar2;
    (void)tc_call(0x8c02130au, &a);

    /* mov #0x0,r0 ; rts */
    return 0;
}
