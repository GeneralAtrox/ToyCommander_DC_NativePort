#include "tc_rt.h"

u32 fn_8c01d3ae(u32 param_r4)
{
    /* sts.l PR,@-r15 and lds.l @r15+,PR: the saved PR is not reachable from the runtime, so the
       stack save/restore is not modelled here. */
    TcArgs a = { { param_r4, 0, 0, 0 }, { 0 }, { 0 }, { 0 } };
    u32 r0;
    TcArgs b = { { 0, 0, 0, 2 }, { 0 }, { 0 }, { 0 } };

    r0 = tc_call(0x8c01ca2c, &a);

    /* mov.l 0x8c01d658,r2 ; mov r0,r5 ; the delay slot loads r4 from the global before the jsr */
    b.r[0] = rd32(0x8c0a72bc);
    b.r[1] = r0;
    (void)tc_call(0x8c04916a, &b);

    return 0;
}
