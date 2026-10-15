#include "tc_rt.h"

void fn_8c076ac2(s32 param_1, u32 param_2)
{
    TcArgs args = {{0, 0, 0, 0}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    u32 r0;
    u32 r2;
    u32 r3;
    u32 r4;
    u32 i;

    /* sts.l PR,@-r15 (PR slot at 0x8cffdffc), add #-8,r15: frame at 0x8cffdff4.
     * mov.l r4,@r15 ; mov.l r5,@(4,r15) */
    wr32(0x8cffdff4u, (u32)param_1);
    wr32(0x8cffdff8u, param_2);

    /* jsr @r3 (0x8c077098) with r4 = param_1 (from @r15), r5 = param_2 */
    args.r[0] = (u32)param_1;
    args.r[1] = param_2;
    for (i = 0; i < 8; i++) {
        args.s[i] = rd32(0x8cffdff4u + 4u * i);
    }
    r0 = tc_call(0x8c077098u, &args);

    /* mov r0,r4 ; tst r4,r4 ; bt end */
    r4 = r0;
    if (r4 != 0u) {
        /* mov.l @(0x14,r4),r2 ; mov.l 0x80000000,r3 ; tst r3,r2 ; bt end */
        r2 = rd32(r4 + 0x14u);
        r3 = 0x80000000u;
        if ((r2 & r3) != 0u) {
            /* mov.l @(4,r15),r3 ; mov.l @r15,r0 ; mov.l r3,@(0x10,r0) */
            r3 = rd32(0x8cffdff8u);
            r0 = rd32(0x8cffdff4u);
            wr32(r0 + 0x10u, r3);
        }
    }

    /* end: add #8,r15 ; lds.l @r15+,PR ; rts */
}
