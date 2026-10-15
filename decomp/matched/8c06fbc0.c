#include "tc_rt.h"

void fn_8c06fbc0(s32 param_1, u32 param_2)
{
    /* r15 at entry is 0x8cffe000; sts.l PR,@-r15 and add #-0x38,r15 give 0x8cffe000 - 0x3c. */
    u32 sp = 0x8cffdfc4u;
    u32 r0;
    u32 r1;
    u32 i;
    TcArgs a = {{0}, {0}, {0}, {0}};

    /* mov.l r4,@(0x4,r15); mov.l r5,@r15 */
    wr32(sp + 0x4u, (u32)param_1);
    wr32(sp, param_2);

    /* Copy 0x30 bytes from param_2 to sp+8, in the original's load/store order. */
    r1 = rd32(param_2 + 0x00u);
    r0 = rd32(param_2 + 0x04u);
    wr32(sp + 0x08u, r1);
    wr32(sp + 0x0cu, r0);

    r1 = rd32(param_2 + 0x08u);
    r0 = rd32(param_2 + 0x0cu);
    wr32(sp + 0x10u, r1);
    wr32(sp + 0x14u, r0);

    r1 = rd32(param_2 + 0x10u);
    r0 = rd32(param_2 + 0x14u);
    wr32(sp + 0x18u, r1);
    wr32(sp + 0x1cu, r0);

    r1 = rd32(param_2 + 0x18u);
    r0 = rd32(param_2 + 0x1cu);
    wr32(sp + 0x20u, r1);
    wr32(sp + 0x24u, r0);

    r1 = rd32(param_2 + 0x20u);
    r0 = rd32(param_2 + 0x24u);
    wr32(sp + 0x28u, r1);
    wr32(sp + 0x2cu, r0);

    r0 = rd32(param_2 + 0x2cu);
    r1 = rd32(param_2 + 0x28u);
    wr32(sp + 0x30u, r1);
    wr32(sp + 0x34u, r0);

    /* Call 0x8c0615e0 with r4 = *(sp), r5 = sp+8, r6 = *(sp+4)+4. */
    a.r[0] = rd32(sp);
    a.r[1] = sp + 0x8u;
    a.r[2] = rd32(sp + 0x4u) + 0x4u;
    a.r[3] = 0u;
    for (i = 0u; i < 8u; i++) {
        a.s[i] = rd32(sp + 4u * i);
    }
    (void)tc_call(0x8c0615e0u, &a);
}
