#include "tc_rt.h"

void fn_8c04c1be(u32 param_1)
{
    TcArgs args = { { param_1, 0u, 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
    u32 r0;

    r0 = tc_call(0x8c04c0f8u, &args);
    if (r0 == 0u) {
        /* tail call: r4 is restored from the stack, which holds the same param_1 */
        tc_call(0x8c0b3facu, &args);
    }
}
