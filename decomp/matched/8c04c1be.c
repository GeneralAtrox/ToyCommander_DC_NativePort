#include "tc_rt.h"

void fn_8c04c1be(u32 param_1)
{
    u32 r0 = 0, r4 = 0, r5 = 0, r6 = 0, r15 = 0, t = 0, pr = 0;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_1;
    r5 = sh4_r(5);
    r6 = sh4_r(6);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r4; (void)r5; (void)r6; (void)r15; (void)t; (void)pr;
    /* 8c04c1be  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c04c1c0  add #-4,r15 */
    r15 -= 4u;
    /* 8c04c1c2  bsr 0x8c04c0f8; 8c04c1c4  mov.l r4,@r15 */
    wr32(r15, r4);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    r0 = tc_call(0x8c04c0f8u, &a);
    r5 = sh4_r(5); r6 = sh4_r(6);
    /* 8c04c1c6  tst r0,r0 */
    t = r0 == 0;
    /* 8c04c1c8  bf 0x8c04c1d4 */
    if (t) {
        /* 8c04c1ca  mov.l @r15,r4 */
        r4 = rd32(r15);
        /* 8c04c1cc  add #4,r15 */
        r15 += 4u;
        /* 8c04c1ce  mov.l @(0x8c04c1ec),r3 */
        /* 8c04c1d0  jmp @r3; 8c04c1d2  lds.l @r15+,pr */
        pr = rd32(r15); r15 += 4u;
        sh4_set_r(4, r4); sh4_set_t(t);
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        r0 = tc_call(0x8c0b3facu, &a);
        return;
    }
    /* 8c04c1d4  add #4,r15 */
    r15 += 4u;
    /* 8c04c1d6  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c04c1d8  rts; 8c04c1da  nop */
    sh4_set_t(t);
    return;
}
