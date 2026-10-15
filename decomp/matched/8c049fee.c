#include "tc_rt.h"

void fn_8c049fee(u32 param_r4)
{
    TcArgs args = {{0u, 0u, 0u, 0u}, {0.0f}, {0u}, {0u}};

    /* mov.l 0x8c04a050,r3 ; jmp @r3 (tail call to 0x8c04f102, r4 passed through) */
    args.r[0] = param_r4;
    (void)tc_call(0x8c04f102u, &args);
}
