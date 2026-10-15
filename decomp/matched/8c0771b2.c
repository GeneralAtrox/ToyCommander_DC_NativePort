#include "tc_rt.h"

void fn_8c0771b2(u32 param_1, u32 param_r4, u32 param_r5)
{
    /* r15 after "add #-4,r15" (entry r15 = 0x8cffe000, sts.l PR pushed at r15-4 and then
       overwritten by "mov.l r6,@r15" in the bsr delay slot). */
    u32 sp = 0x8cffdffcu;
    TcArgs args;
    u32 result;
    u32 r2;
    u32 r3;
    u32 i;

    /* bsr delay slot: mov.l r6,@r15 */
    wr32(sp, param_1);

    args.r[0] = param_r4;
    args.r[1] = param_r5;
    args.r[2] = param_1;
    args.r[3] = 0;
    args.fr[0] = 0.0f;
    args.fr[1] = 0.0f;
    args.fr[2] = 0.0f;
    args.fr[3] = 0.0f;
    args.fr[4] = 0.0f;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;
    for (i = 0; i < 8; i++) {
        args.s[i] = rd32(sp + 4u * i);
    }
    for (i = 0; i < 4; i++) {
        args.rlo[i] = 0;
    }

    /* bsr 0x8c077098 */
    result = tc_call(0x8c077098u, &args);

    /* mov r0,r4 ; tst r4,r4 ; bt 0x8c0771c8 */
    if (result != 0) {
        /* mov.l @(0x14,r4),r2 ; mov.l @r15,r3 ; or r3,r2 ; mov.l r2,@(0x14,r4) */
        r2 = rd32(result + 0x14u);
        r3 = rd32(sp);
        r2 = r2 | r3;
        wr32(result + 0x14u, r2);
    }
}
