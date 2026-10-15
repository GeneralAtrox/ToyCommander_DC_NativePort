#include "tc_rt.h"

/* Original frame (r15 = 0x8cffe000 at entry):
 *   sts.l PR,@-r15 ; add #-8,r15  ->  r15 = 0x8cffdff4
 *   [0x8cffdff4] = param_1, [0x8cffdff8] = result of first call
 */
u32 fn_8c01e848(u32 param_1)
{
    TcArgs a = {0};
    u32 r_first;
    u32 r_second;

    /* mov.l r4,@r15 ; jsr 8c01ca2c (r4 = param_1) */
    wr32(0x8cffdff4u, param_1);
    a.r[0] = param_1;
    r_first = tc_call(0x8c01ca2cu, &a);

    /* mov.l r0,@(4,r15) ; jsr 8c01ca2c with r4 = [r15] */
    wr32(0x8cffdff8u, r_first);
    a.r[0] = rd32(0x8cffdff4u);
    r_second = tc_call(0x8c01ca2cu, &a);

    /* mov r0,r5 ; jsr 8c021826 with r4 = [r15+4] */
    a.r[0] = rd32(0x8cffdff8u);
    a.r[1] = r_second;
    (void)tc_call(0x8c021826u, &a);

    /* add #8,r15 ; lds.l @r15+,PR ; rts ; mov #0,r0 */
    return 0;
}
