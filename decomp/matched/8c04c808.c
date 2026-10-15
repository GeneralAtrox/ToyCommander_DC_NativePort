#include "tc_rt.h"

void fn_8c04c808(void)
{
    TcArgs args = {0};

    /* mov.l 0x8c04c8cc,r3 ; jmp @r3 (tail call to 0x8c0815c0, no argument registers) */
    (void)tc_call(0x8c0815c0u, &args);
}
