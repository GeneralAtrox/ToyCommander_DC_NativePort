#include "tc_rt.h"

void fn_8c04df2c(void)
{
    TcArgs args = {{0, 0, 0, 0}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};
    u32 r0;

    r0 = tc_call(0x8c0b31a0u, &args);
    if (r0 == 9u || r0 == 7u || r0 == 0u || r0 == 6u) {
        tc_call(0x8c0b31b8u, &args);
    }
}
