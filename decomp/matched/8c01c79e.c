#include "tc_rt.h"

s32 fn_8c01c79e(void)
{
    /* 8c01c79e: mov.l 0x8c01c888,r3 ; jmp @r3 ; nop
     * Tail call to 8c023102 with no argument registers set. */
    TcArgs args = {0};
    return (s32)tc_call(0x8c023102u, &args);
}
