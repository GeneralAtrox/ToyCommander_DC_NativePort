#include "tc_rt.h"

void fn_8c0624b6(u32 param_1, u32 param_2, u32 param_3, u32 param_r5)
{
    TcArgs a;
    u32 sp = 0x8cffdfa8u;

    /* mov.l r6,@r15 ; mov.l r7,@(0x4,r15) */
    wr32(sp, param_2);
    wr32(sp + 0x4, param_3);

    /* bsr 0x8c062c48 with r4 = sp+0x2c, r5 = param_r5 */
    a.r[0] = sp + 0x2c;
    a.r[1] = param_r5;
    a.r[2] = param_2;
    a.r[3] = param_3;
    tc_call(0x8c062c48, &a);

    /* bsr 0x8c062cec with r4 = param_1, r5 = [sp+4] */
    a.r[0] = param_1;
    a.r[1] = rd32(sp + 0x4);
    a.r[2] = param_2;
    a.r[3] = param_3;
    tc_call(0x8c062cec, &a);

    /* jsr 0x8c06161c with r4 = sp+8, r5 = sp+0x2c, r6 = param_1 */
    a.r[0] = sp + 0x8;
    a.r[1] = sp + 0x2c;
    a.r[2] = param_1;
    a.r[3] = param_3;
    tc_call(0x8c06161c, &a);

    /* bsr 0x8c062ca0 with r4 = sp+0x2c, r5 = [sp] */
    a.r[0] = sp + 0x2c;
    a.r[1] = rd32(sp);
    a.r[2] = param_1;
    a.r[3] = param_3;
    tc_call(0x8c062ca0, &a);

    /* jsr 0x8c06161c with r4 = param_1, r5 = sp+0x2c, r6 = sp+8 */
    a.r[0] = param_1;
    a.r[1] = sp + 0x2c;
    a.r[2] = sp + 0x8;
    a.r[3] = param_3;
    tc_call(0x8c06161c, &a);
}
