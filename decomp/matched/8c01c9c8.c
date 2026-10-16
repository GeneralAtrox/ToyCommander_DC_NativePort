#include "tc_rt.h"

s32 fn_8c01c9c8(void)
{
    TcArgs args = {0};
    /* mov.l 0x8c01ca24,r3 ; jmp @r3 : tail call to 0x8c040e0c, no argument registers used */
    return (s32)tc_call(0x8c040e0cu, &args);
}
