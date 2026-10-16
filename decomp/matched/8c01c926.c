#include "tc_rt.h"

u32 fn_8c01c926(u32 param_r4, u32 param_r5)
{
    TcArgs args1 = { { param_r4, param_r5, 0, 0 }, { 0 }, { 0 }, { 0 } };
    u32 r0;
    TcArgs args2;

    r0 = tc_call(0x8c01ca2c, &args1);

    args2.r[0] = r0;
    args2.r[1] = param_r5;
    args2.r[2] = 0;
    args2.r[3] = 0;
    args2.fr[0] = 0.0f;
    args2.fr[1] = 0.0f;
    args2.fr[2] = 0.0f;
    args2.fr[3] = 0.0f;
    args2.fr[4] = 0.0f;
    args2.fr[5] = 0.0f;
    args2.fr[6] = 0.0f;
    args2.fr[7] = 0.0f;
    args2.s[0] = 0;
    args2.s[1] = 0;
    args2.s[2] = 0;
    args2.s[3] = 0;
    args2.s[4] = 0;
    args2.s[5] = 0;
    args2.s[6] = 0;
    args2.s[7] = 0;
    args2.rlo[0] = 0;
    args2.rlo[1] = 0;
    args2.rlo[2] = 0;
    args2.rlo[3] = 0;
    return tc_call(0x8c021152, &args2);
}
