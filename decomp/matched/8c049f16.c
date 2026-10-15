#include "tc_rt.h"

void fn_8c049f16(u32 param_r4)
{
    TcArgs args = { { param_r4, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0, 0, 0 } };

    /* mov.l 0x8c04a03c,r3 ; jmp @r3 : tail call to 0x8c069e74 with r4 unchanged */
    (void)tc_call(0x8c069e74u, &args);
}
