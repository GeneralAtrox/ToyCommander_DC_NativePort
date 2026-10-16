#include "tc_rt.h"

s32 fn_8c01c9aa(u32 param_r4)
{
    TcArgs a = {0};
    u32 r0;

    /* sts.l PR,@-r15 ; bsr 0x8c01ca2c (r4 unchanged) */
    a.r[0] = param_r4;
    r0 = tc_call(0x8c01ca2c, &a);

    /* mov r0,r4 ; jmp @r2 (0x8c0217f8) ; lds.l @r15+,PR in the delay slot */
    a.r[0] = r0;
    return (s32)tc_call(0x8c0217f8, &a);
    
}
