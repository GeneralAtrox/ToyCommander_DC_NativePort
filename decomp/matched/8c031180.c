#include "tc_rt.h"

void fn_8c031180(u32 param_1, u32 param_2, f32 param_fr4, u32 param_r4)
{
    /* At the jsr, @(0,r15)=1, @(4,r15)=param_1, @(8,r15)=param_2. The words above that are the saved PR and the caller's frame. */
    TcArgs args = { { param_r4, 0, param_1, param_2 }, { param_fr4, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }, { 1u, param_1, param_2, 0, 0, 0, 0, 0 } };
    (void)tc_call(0x8c04ba3a, &args);
}
