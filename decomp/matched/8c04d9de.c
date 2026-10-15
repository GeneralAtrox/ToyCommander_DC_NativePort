#include "tc_rt.h"

void fn_8c04d9de(u32 param_r4)
{
    TcArgs args = { { param_r4, 0u, 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };

    /* mov.l r4,@-r15 ; add #4,r15 ; jmp @r3 (0x8c0b2808): tail call, r4 passed through */
    (void)tc_call(0x8c0b2808u, &args);
}
