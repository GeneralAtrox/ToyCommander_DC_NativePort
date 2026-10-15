#include "tc_rt.h"

void fn_8c04e520(u32 param_r4, u32 param_r5, u32 param_r6)
{
    TcArgs args = {{param_r4, param_r5, param_r6, 0}, {0}};

    /* Tail call (jmp @r3) to 0x8c06e66e with r4..r6 unchanged. */
    (void)tc_call(0x8c06e66e, &args);
    return;
}
