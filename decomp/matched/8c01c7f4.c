#include "tc_rt.h"

s32 fn_8c01c7f4(void)
{
    /* 8c01c7f4: mov.l 0x8c01c89c,r3 (= 0x8c022d44); jmp @r3; nop
     * A tail call with no argument registers compared. The callee's return value is the
     * function's return value, but this function returns void. */
    TcArgs args = {0};
    return (s32)tc_call(0x8c022d44u, &args);
}
