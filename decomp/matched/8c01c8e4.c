#include "tc_rt.h"

s32 fn_8c01c8e4(u32 param_r4)
{
    TcArgs call1 = {{param_r4, 0, 0, 0}, {0}, {0}, {0}};
    u32 result;
    TcArgs call2 = {{0, 0, 0, 0}, {0}, {0}, {0}};

    /* sts.l PR,@-r15 ; bsr 0x8c01ca2c (r4 unchanged) */
    result = tc_call(0x8c01ca2c, &call1);

    /* mov r0,r4 ; jmp @r2 (0x8c02360a) */
    call2.r[0] = result;
    return (s32)tc_call(0x8c02360a, &call2);
}
