#include "tc_rt.h"

s32 fn_8c01c688(u32 param_r4)
{
    TcArgs a;
    TcArgs b;
    u32 r0;

    /* bsr 0x8c01ca2c with r4 unchanged */
    a.r[0] = param_r4;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    r0 = tc_call(0x8c01ca2c, &a);

    /* jmp @r2 (0x8c01fdcc) with r4 = r0; the tail call returns the callee's r0 as ours */
    b.r[0] = r0;
    b.r[1] = 0;
    b.r[2] = 0;
    b.r[3] = 0;
    return (s32)tc_call(0x8c01fdcc, &b);
}
