#include "tc_rt.h"

void fn_8c036b2c(u32 param_1, f32 param_fr8)
{
    TcArgs a1 = { { param_1, 1, 0, 0 }, { 0.0f, 0.0f, 0.0f, 0.0f, param_fr8, 0.0f, 0.0f, 0.0f }, { 0, 0, 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0 } };
    TcArgs a2 = { { param_1, 0, 0, 0 }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }, { 0, 0, 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0 } };
    TcArgs a3 = { { param_1, 1, 0, 0 }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }, { 0, 0, 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0 } };

    /* bsr 0x8c036a18 (r4 = param_1, r5 = 1, fr8 passed through) */
    (void)tc_call(0x8c036a18, &a1);

    /* bsr 0x8c036226 (r4 = param_1) */
    (void)tc_call(0x8c036226, &a2);

    /* bra 0x8c036ad0 (r4 = param_1, r5 = 1), tail call */
    (void)tc_call(0x8c036ad0, &a3);
    return;
}
