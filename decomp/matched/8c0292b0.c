#include "tc_rt.h"

void fn_8c0292b0(u32 param_r4, u32 param_r5, u32 param_r6, u32 param_r7, f32 param_fr4, f32 param_fr5)
{
    /* 8c0292b0-8c0292c6: spill args to stack, then jsr 8c0553fc with r4 = 0x8c0fc4ec. */
    TcArgs call_args = { { 0x8c0fc4ecu, param_r5, param_r6, param_r7 },
                         { param_fr4, param_fr5, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
    (void)tc_call(0x8c0553fcu, &call_args);

    /* 8c0292c8-8c0292da: reload args from stack, then bra 8c029034 (tail call). */
    TcArgs tail_args = { { param_r4, param_r5, param_r6, param_r7 },
                         { param_fr4, param_fr5, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
    (void)tc_call(0x8c029034u, &tail_args);
    return;
}
