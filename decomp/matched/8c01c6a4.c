#include "tc_rt.h"

s32 fn_8c01c6a4(u32 param_r4)
{
    TcArgs a;
    TcArgs b;
    u32 r0;
    u32 g;

    /* sts.l PR,@-r15 is not modelled: PR is not readable through tc_rt.h. */

    /* bsr 0x8c01ca2c, r4 = param_r4 */
    a.r[0] = param_r4;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    r0 = tc_call(0x8c01ca2c, &a);

    /* mov.l @r2,r4 with r2 = 0x8c0a72bc; r5 = r0 from the call */
    g = rd32(0x8c0a72bc);

    /* jmp @r3 (tail call to 0x8c01ffe4): r4 = g, r5 = r0 */
    b.r[0] = g;
    b.r[1] = r0;
    b.r[2] = 0;
    b.r[3] = 0;
    return (s32)tc_call(0x8c01ffe4, &b);
}
