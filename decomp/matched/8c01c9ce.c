#include "tc_rt.h"

s32 fn_8c01c9ce(void)
{
    TcArgs args = {{0}};

    /* mov.l 0x8c01ca28,r3 ; jmp @r3 -> tail call to 0x8c040e48 (no argument registers) */
    return (s32)tc_call(0x8c040e48u, &args);
}
