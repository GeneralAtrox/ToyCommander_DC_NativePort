#include "tc_rt.h"

s32 fn_8c04c164(u32 param_1)
{
    u32 r0 = 0, r4 = 0, r15 = 0, t = 0, pr = 0;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_1;
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r4; (void)r15; (void)t; (void)pr;
    /* 8c04c164  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c04c166  add #-4,r15 */
    r15 -= 4u;
    /* 8c04c168  bsr 0x8c04c0a2; 8c04c16a  mov.l r4,@r15 */
    wr32(r15, r4);
    a.r[0] = r4;
    r0 = tc_call(0x8c04c0a2u, &a);
    /* 8c04c16c  mov r0,r4 */
    r4 = r0;
    /* 8c04c16e  tst r4,r4 */
    t = r0 == 0;
    /* 8c04c170  bt 0x8c04c17a */
    if (!t) {
        /* 8c04c172  add #4,r15 */
        r15 += 4u;
        /* 8c04c174  lds.l @r15+,pr */
        pr = rd32(r15); r15 += 4u;
        /* 8c04c176  rts; 8c04c178  mov r4,r0 */
        r0 = r4;
        sh4_set_t(t);
        return (s32)r0;
    }
    /* 8c04c17a  mov.l @r15,r4 */
    r4 = rd32(r15);
    /* 8c04c17c  add #4,r15 */
    r15 += 4u;
    /* 8c04c17e  mov.l @(0x8c04c1e4),r3 */
    /* 8c04c180  jmp @r3; 8c04c182  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    sh4_set_t(t);
    a.r[0] = 0;
    r0 = tc_call(0x8c0b3edeu, &a);
    return (s32)r0;
}
