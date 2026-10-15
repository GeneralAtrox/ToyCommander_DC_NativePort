#include "tc_rt.h"

void fn_8c014d20(void)
{
    TcArgs args = { { 0x8c0fc59cu, 0u, 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };

    /* mov.l 0x8c014e50,r4 ; jmp @r3 with r3 = 0x8c0553fc (tail call, delay slot nop) */
    (void)tc_call(0x8c0553fcu, &args);
}
