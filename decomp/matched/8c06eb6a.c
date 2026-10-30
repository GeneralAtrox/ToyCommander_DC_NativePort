#include "tc_rt.h"

void fn_8c06eb6a(s32 param_1, u32 param_r4)
{
    u32 r0 = 0, r4 = 0, r6 = 0, r15 = 0, pr = 0;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_r4;
    r6 = sh4_r(6);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r4; (void)r6; (void)r15; (void)pr;
    /* 8c06eb6a  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c06eb6c  tst r5,r5 */
    /* 8c06eb6e  bt 0x8c06eb80 */
    if ((u32)param_1 != 0) {
        /* 8c06eb70  bsr 0x8c06e994; 8c06eb72  nop */
        a.r[0] = r4;
        a.r[1] = (u32)param_1;
        a.r[2] = r6;
        r0 = tc_call(0x8c06e994u, &a);
        /* 8c06eb74  mov r0,r4 */
        r4 = r0;
        /* 8c06eb76  tst r4,r4 */
        /* 8c06eb78  bt 0x8c06eb80 */
        if (r0 != 0) {
            /* 8c06eb7a  mov.l @(12,r4),r2 */
            /* 8c06eb7c  add #1,r2 */
            /* 8c06eb7e  mov.l r2,@(12,r4) */
            wr32(r4 + 12u, (rd32(r4 + 12u) + 1u));
        }
    }
    /* 8c06eb80  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c06eb82  rts; 8c06eb84  nop */
    sh4_set_r(4, r4);
    return;
}
