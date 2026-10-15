#include "tc_rt.h"

void fn_8c0779b4(u32 param_1, u32 param_r4, u32 param_r5)
{
    TcArgs args = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    u32 sp;
    u32 r0;
    u32 r3;
    u32 i;

    /* sts.l PR,@-r15 ; add #-4,r15 ; mov.l r6,@r15 */
    sp = 0x8cffdff8u;
    wr32(sp, param_1);

    /* bsr 0x8c077098 with r4, r5 unchanged, r6 = param_1 */
    args.r[0] = param_r4;
    args.r[1] = param_r5;
    args.r[2] = param_1;
    args.r[3] = 0;
    for (i = 0; i < 8; i++) {
        args.s[i] = rd32(sp + 4u * i);
    }
    r0 = tc_call(0x8c077098u, &args);

    /* mov r0,r4 ; tst r4,r4 ; bt */
    if (r0 != 0) {
        /* mov.l @r15,r3 ; mov.l r3,@(0x1c,r4) */
        r3 = rd32(sp);
        wr32(r0 + 0x1cu, r3);
    }
}
