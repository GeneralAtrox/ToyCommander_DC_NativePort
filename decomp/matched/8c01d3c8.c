#include "tc_rt.h"

u32 fn_8c01d3c8(u32 param_r4)
{
    TcArgs a = { { param_r4, 0, 0, 0 }, { 0 }, { 0 }, { 0 } };
    TcArgs b = { { 0, 0, 0, 0 }, { 0 }, { 0 }, { 0 } };
    u32 r0;

    /* sts.l PR,@-r15: PR is not visible from C, so the pushed return address is not stored */
    r0 = tc_call(0x8c01ca2c, &a);

    /* mov.l @r2,r4 (delay slot of jsr) reads the global after the first call returns */
    b.r[0] = rd32(0x8c0a72bc);
    b.r[1] = r0;
    b.r[2] = 0;
    b.r[3] = 8;
    (void)tc_call(0x8c04916a, &b);

    /* lds.l @r15+,PR is skipped: PR is not modelled; mov #0,r0 */
    return 0;
}
