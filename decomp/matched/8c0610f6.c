#include "tc_rt.h"

void fn_8c0610f6(u32 param_r4)
{
    TcArgs args = {0};

    /* mov.l 0x8c06117c,r3 ; jsr @r3 (8c061498), r4 passed through */
    args.r[0] = param_r4;
    (void)tc_callf(0x8c061498, &args);

    /* bra 0x8c0610da: tail call with no argument registers; void return */
    args.r[0] = 0;
    (void)tc_call(0x8c0610da, &args);
}
