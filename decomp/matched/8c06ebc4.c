#include "tc_rt.h"

s32 fn_8c06ebc4(s32 param_1, u32 param_r4)
{
    u32 r0 = 0, r4 = 0, r15 = 0, pr = 0;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_r4;
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r4; (void)r15; (void)pr;
    /* 8c06ebc4  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c06ebc6  tst r5,r5 */
    /* 8c06ebc8  bt 0x8c06ebde */
    if ((u32)param_1 != 0) {
        /* 8c06ebca  bsr 0x8c06e994; 8c06ebcc  nop */
        a.r[0] = r4;
        a.r[1] = (u32)param_1;
        r0 = tc_call(0x8c06e994u, &a);
        /* 8c06ebce  mov r0,r4 */
        r4 = r0;
        /* 8c06ebd0  tst r4,r4 */
        /* 8c06ebd2  bt 0x8c06ebde */
        if (r0 != 0) {
            /* 8c06ebd4  mov r4,r0 */
            r0 = r4;
            /* 8c06ebd6  nop */
            /* 8c06ebd8  lds.l @r15+,pr */
            pr = rd32(r15); r15 += 4u;
            /* 8c06ebda  rts; 8c06ebdc  add #16,r0 */
            r0 += 16u;
            sh4_set_r(4, r4);
            return (s32)r0;
        }
    }
    /* 8c06ebde  mov #0,r0 */
    r0 = 0x0u;
    /* 8c06ebe0  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c06ebe2  rts; 8c06ebe4  nop */
    sh4_set_r(4, r4);
    return (s32)r0;
}
