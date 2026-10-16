#include "tc_rt.h"

s32 fn_8c023102(void)
{
    TcArgs args = {{0}, {0}, {0}};

    /* mov.l 0x8c023144,r3 ; jmp @r3 : tail call to 0x8c049df2, no argument registers set */
    return (s32)tc_call(0x8c049df2u, &args);
}
