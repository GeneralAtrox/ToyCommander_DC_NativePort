#include "tc_rt.h"

void fn_8c04ded0(void)
{
    TcArgs args = {{0u, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};
    u32 r0 = tc_call(0x8c0b31a0u, &args);

    /* cmp/eq chain: 6, 0, 7, 9 take the tail call to 0x8c0b31b8 (jmp), otherwise rts. */
    if (r0 == 6u || r0 == 0u || r0 == 7u || r0 == 9u) {
        (void)tc_call(0x8c0b31b8u, &args);
    }
}
