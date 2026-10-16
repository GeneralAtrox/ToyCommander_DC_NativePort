#include "tc_rt.h"

f32 fn_8c01bfcc(u32 param_1)
{
    TcArgs args = { { 0 } };
    u32 sp = 0x8cffdff4u; /* r15 after sts.l PR,@-r15 and add #-8,r15 */
    u32 r0;

    /* bsr 0x8c01ca2c, delay slot mov.l r4,@r15 */
    wr32(sp, param_1);
    args.r[0] = param_1;
    r0 = tc_call(0x8c01ca2c, &args);

    /* mov.l r0,@(0x4,r15) */
    wr32(sp + 4u, r0);

    /* bsr 0x8c01ca2c, delay slot mov.l @r15,r4 */
    args.r[0] = rd32(sp);
    r0 = tc_call(0x8c01ca2c, &args);

    /* mov.l @(0x4,r15),r4 ; mov r0,r5 ; jmp 0x8c01ec8a (tail call) */
    args.r[0] = rd32(sp + 4u);
    args.r[1] = r0;
    return tc_callf(0x8c01ec8a, &args);
}
