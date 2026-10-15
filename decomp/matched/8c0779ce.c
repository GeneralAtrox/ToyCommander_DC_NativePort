#include "tc_rt.h"

void fn_8c0779ce(u32 param_1, u32 param_2, u32 param_r4, u32 param_r5)
{
    TcArgs args;
    u32 sp;
    u32 r4;
    u32 r1;
    u32 r2;
    u32 r3;

    /* sts.l PR,@-r15 ; add #-8,r15 : frame is 8 bytes below 0x8cffe000 - 4 */
    sp = 0x8cffe000u - 4u - 8u;

    /* mov.l r6,@(4,r15) ; mov.l r7,@r15 (delay slot of bsr) */
    wr32(sp + 4u, param_1);
    wr32(sp, param_2);

    /* bsr 0x8c077098 with r4 = param_r4, r5 = param_r5, r6 = param_1, r7 = param_2 */
    args.r[0] = param_r4;
    args.r[1] = param_r5;
    args.r[2] = param_1;
    args.r[3] = param_2;
    args.fr[0] = 0.0f;
    args.fr[1] = 0.0f;
    args.fr[2] = 0.0f;
    args.fr[3] = 0.0f;
    args.fr[4] = 0.0f;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;
    args.s[0] = param_2;
    args.s[1] = param_1;
    args.s[2] = 0u;
    args.s[3] = 0u;
    args.s[4] = 0u;
    args.s[5] = 0u;
    args.s[6] = 0u;
    args.s[7] = 0u;
    args.rlo[0] = 0u;
    args.rlo[1] = 0u;
    args.rlo[2] = 0u;
    args.rlo[3] = 0u;
    r4 = tc_call(0x8c077098u, &args);

    /* tst r4,r4 ; bt end */
    if (r4 == 0u) {
        return;
    }

    /* if (*(r4+0x38) == *(r4+0x40)) *(r4+0x40) = param_1; */
    r2 = rd32(r4 + 0x38u);
    r3 = rd32(r4 + 0x40u);
    if (r2 == r3) {
        wr32(r4 + 0x40u, param_1);
    }

    /* if (*(r4+0x3c) == *(r4+0x44)) *(r4+0x44) = param_2; */
    r1 = rd32(r4 + 0x3cu);
    r2 = rd32(r4 + 0x44u);
    if (r1 == r2) {
        wr32(r4 + 0x44u, param_2);
    }

    /* *(r4+0x38) = param_1; *(r4+0x3c) = param_2; */
    wr32(r4 + 0x38u, param_1);
    wr32(r4 + 0x3cu, param_2);
}
