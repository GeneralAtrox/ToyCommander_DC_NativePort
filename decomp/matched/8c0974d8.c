#include "tc_rt.h"

s32 fn_8c0974d8(u32 param_1)
{
    TcArgs a = {0};
    u32 r14 = param_1;
    u32 r3;
    u32 r2;
    u32 r4;
    u32 r5;
    u32 r6;
    u32 r7;
    u32 target;

    /* mov.l r14,@-r15 */
    wr32(0x8cffdffc, r14);

    /* mov.l @(r0,r14),r3 with r0 = 436; cmp/pz; bt skips the clear when r3 >= 0 */
    r3 = rd32(r14 + 436);
    if ((s32)r3 < 0) {
        wr32(r14 + 436, 0);
    }

    /* jsr 0x8c099302 with r4 = @(8,r14) */
    a.r[0] = rd32(r14 + 8);
    r4 = tc_call(0x8c099302, &a);

    /* r2 = @(16,r4) - 1; T = (@(436,r14) >= r2) signed */
    r2 = rd32(r4 + 16) - 1;
    r3 = rd32(r14 + 436);
    if ((s32)r3 >= (s32)r2) {
        /* mov.w 0x8c097526 -> r0 = 0xfffff836 (sign-extended), rts */
        return -1994;
    }

    /* 0x8c097506: r7 = @(480,r14), r5 = @(4,r14), r6 = @(436,r14), r4 = @r14 */
    r7 = rd32(r14 + 480);
    r5 = rd32(r14 + 4);
    r6 = rd32(r14 + 436);
    r4 = rd32(r14);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    tc_call(0x8c097dee, &a);

    /* jsr @(60,r14) with r4 = r14 */
    target = rd32(r14 + 60);
    a.r[0] = r14;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    tc_call(target, &a);

    return 0;
}
