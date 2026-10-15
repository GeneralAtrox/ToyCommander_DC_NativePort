#include "tc_rt.h"

void fn_8c01c798(void)
{
    TcArgs args = {0};

    /* mov.l 0x8c01c884,r3 ; jmp @r3 : tail call to 0x8c02305a, no arguments */
    (void)tc_call(0x8c02305au, &args);
}
