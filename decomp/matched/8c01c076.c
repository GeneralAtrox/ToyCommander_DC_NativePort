#include "tc_rt.h"

f32 fn_8c01c076(u32 param_r4)
{
    TcArgs a = { { param_r4, 0, 0, 0 }, { 0 }, { 0 }, { 0 } };
    u32 r0;

    /* sts.l PR,@-r15: the caller's PR is not visible to C, so the saved slot is written as 0 */
    wr32(0x8cffdffc, 0);
    r0 = tc_call(0x8c01ca2c, &a);
    a.r[0] = r0;
    return tc_callf(0x8c0203f4, &a);
}
