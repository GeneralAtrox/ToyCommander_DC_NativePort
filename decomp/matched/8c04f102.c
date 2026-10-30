#include "tc_rt.h"

void fn_8c04f102(s32 param_1)
{
    u32 r0 = 0, r3 = 0, r4 = 0, t = 0;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_1;
    (void)r0; (void)r3; (void)r4; (void)t;
    /* 8c04f102  tst r4,r4 */
    t = r4 == 0;
    /* 8c04f104  bt 0x8c04f112 */
    if (!t) {
        /* 8c04f106  mov r4,r2 */
        /* 8c04f108  add #-1,r2 */
        /* 8c04f10a  mov.b @r2,r3 */
        r3 = (u32)(s32)(s8)rd8((r4 - 1u));
        /* 8c04f10c  mov.l @(0x8c04f150),r2 */
        /* 8c04f10e  jmp @r2; 8c04f110  sub r3,r4 */
        r4 -= r3;
        sh4_set_r(4, r4); sh4_set_t(t);
        a.r[0] = r4;
        r0 = tc_call(0x8c0b3facu, &a);
        return;
    }
    /* 8c04f112  rts; 8c04f114  nop */
    sh4_set_t(t);
    return;
}
