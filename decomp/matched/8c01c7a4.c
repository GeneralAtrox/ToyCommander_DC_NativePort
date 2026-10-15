#include "tc_rt.h"

void fn_8c01c7a4(u32 param_r4)
{
    TcArgs args = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};

    /* bsr 0x8c01ca2c, r4 unchanged */
    args.r[0] = param_r4;
    (void)tc_call(0x8c01ca2c, &args);

    /* mov r0,r4 and jmp to the rts at 0x8c02305e: the return value is unused and nothing else happens */
}
