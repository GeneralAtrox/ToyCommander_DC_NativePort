#include "tc_rt.h"

f32 fn_8c01bfe6(u32 param_r4)
{
    TcArgs args1 = {0};
    TcArgs args2 = {0};
    TcArgs args3 = {0};
    u32 r13;
    u32 r1;
    u32 result;
    f32 fr3;

    /* bsr 0x8c01ca2c, r4 passed through unchanged */
    args1.r[0] = param_r4;
    r13 = tc_call(0x8c01ca2c, &args1);

    /* tst r13,r13 / bf: a zero result returns 0.0 without further calls */
    if (r13 == 0) {
        return 0.0f;
    }

    /* jsr @r3 -> 0x8c068220, no arguments; result in r0, copied to r1 */
    r1 = tc_call(0x8c068220, &args2);

    /* jsr @r2 -> 0x8c067dc0, r0 = r13 (delay slot), r1 = previous result */
    args3.rlo[0] = r13;
    args3.rlo[1] = r1;
    result = tc_call(0x8c067dc0, &args3);

    /* lds r0,FPUL / float FPUL,fr3 / fmov fr3,fr0 */
    fr3 = (f32)(s32)result;
    return fr3;
}
