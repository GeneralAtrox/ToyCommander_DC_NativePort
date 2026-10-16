#include "tc_rt.h"

s32 fn_8c01c6fc(u32 param_r4)
{
    TcArgs args = {0};
    u32 r0;

    /* bsr 0x8c01ca2c with r4 unchanged; the delay slot is a nop */
    args.r[0] = param_r4;
    r0 = tc_call(0x8c01ca2c, &args);

    /* mov r0,r4; jmp @r2 (0x8c020654); the delay slot restores PR */
    args.r[0] = r0;
    return (s32)tc_call(0x8c020654, &args);
}
