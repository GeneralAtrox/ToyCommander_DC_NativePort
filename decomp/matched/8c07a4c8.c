#include "tc_rt.h"

void fn_8c07a4c8(u32 param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_5, u32 param_6, u32 param_7, u32 param_8, u32 param_9, u32 param_r4)
{
    u32 sp;
    u32 i;
    u32 r13;
    TcArgs a;

    /* Entry r15 = 0x8cffe000. Prologue: saves of r13 and PR at E-4 and E-8,
       sub 0x14 (add #-0xc after the sts.l), then r5, r6, r7 stored at E-0x14, E-0x10, E-0xc.
       Then r3 = param_5 is pushed at E-0x18, so r15 = E-0x18 from here on. */
    sp = 0x8cffe000u - 0x18u;
    wr32(0x8cffe000u - 0x14u, param_1);
    wr32(0x8cffe000u - 0x10u, param_2);
    wr32(0x8cffe000u - 0x0cu, param_3);
    wr32(sp, param_5);

    /* bsr 0x8c07963c: r4 = param_r4, r5 = param_2, r6 = param_3, r7 = param_4, s0 = param_5 */
    a.r[0] = param_r4;
    a.r[1] = param_2;
    a.r[2] = param_3;
    a.r[3] = param_4;
    for (i = 0; i < 8u; i++) {
        a.s[i] = rd32(sp + 4u * i);
    }
    r13 = tc_call(0x8c07963cu, &a);

    /* r2 = param_6 | 0x1002; [r13 + 0x14] = r2 */
    wr32(r13 + 0x14u, param_6 | 0x1002u);

    /* bsr 0x8c079824: r4 = r13, r5 = param_7 */
    a.r[0] = r13;
    a.r[1] = param_7;
    for (i = 0; i < 8u; i++) {
        a.s[i] = rd32(sp + 4u * i);
    }
    (void)tc_call(0x8c079824u, &a);

    wr32(r13 + 0x1cu, param_1);
    wr32(r13 + 0x10u, 1u);
    wr32(r13 + 0x38u, param_8);
    wr32(r13 + 0x40u, param_8);
    wr32(r13 + 0x3cu, param_9);
    wr32(r13 + 0x44u, param_9);
}
