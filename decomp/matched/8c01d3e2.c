#include "tc_rt.h"

u32 fn_8c01d3e2(u32 param_r4)
{
    TcArgs a;
    u32 r0;

    /* bsr 0x8c01ca2c: r4 is unchanged, result in r0 */
    a.r[0] = param_r4;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    r0 = tc_call(0x8c01ca2c, &a);

    /* jsr @r3 0x8c04916a: delay slot loads r4 from the global before the call */
    a.r[0] = rd32(0x8c0a72bc);
    a.r[1] = r0;
    a.r[2] = 0;
    a.r[3] = 0x10;
    (void)tc_call(0x8c04916a, &a);

    /* rts with delay slot mov #0,r0 */
    return 0;
}
