#include "tc_rt.h"

void fn_8c01c8f2(void)
{
    /* 8c01c8f2: mov.l 0x8c01c9e0,r3 (= 0x8c023450); jmp @r3; nop
     * Tail call with no argument registers compared. */
    TcArgs args = {0};
    (void)tc_call(0x8c023450u, &args);
    return;
}
