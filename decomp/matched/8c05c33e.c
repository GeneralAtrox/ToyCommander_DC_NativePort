#include "tc_rt.h"

/* Callee stack arguments: the words at @(0,r15)..@(28,r15) at the call. */
static void tc_fill_stack(TcArgs *a, u32 sp)
{
    u32 i;
    for (i = 0; i < 8; i++) {
        a->s[i] = rd32(sp + 4 * i);
    }
}

void fn_8c05c33e(u32 param_1, u32 param_2, s32 param_3, u32 param_4)
{
    /* r15 is 0x8cffe000 at entry; the frame is 20 bytes below it after the pushes and add #-8. */
    u32 sp = 0x8cffe000u - 20u;
    u32 r12 = param_2;
    u32 count = (u32)param_3;
    TcArgs a = {{0}};

    /* mov.l r4,@r15 and mov.l r7,@(4,r15) */
    wr32(sp, param_1);
    wr32(sp + 4, param_4);

    if (count == 0) {
        count = 1;
    } else {
        /* jsr 0x8c05b424 with r4 = r12 (param_2); r5 = param_2, r6 = param_3, r7 = param_4 */
        a.r[0] = param_2;
        a.r[1] = param_2;
        a.r[2] = (u32)param_3;
        a.r[3] = param_4;
        tc_fill_stack(&a, sp);
        r12 = tc_call(0x8c05b424u, &a);
    }

    /* loop: bsr 0x8c05c2f8 with r4 = param_1, r5 = r12, r6 = param_4; dt r13; bf/s */
    do {
        a.r[0] = param_1;
        a.r[1] = r12;
        a.r[2] = param_4;
        a.r[3] = param_4;
        tc_fill_stack(&a, sp);
        r12 = tc_call(0x8c05c2f8u, &a);
        count--;
    } while (count != 0);
}
