#include "tc_rt.h"

void fn_8c065c88(void)
{
    /* mov.l 0x8c065d18,r3 (= 0x8c0640e4); jmp @r3 : tail call, no argument registers compared */
    TcArgs args = { { 0u, 0u, 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
    (void)tc_call(0x8c0640e4u, &args);
    return;
}
