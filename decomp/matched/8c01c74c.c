#include "tc_rt.h"

s32 fn_8c01c74c(void)
{
    /* mov.l 0x8c01c86c,r3 ; jmp @r3 : tail jump to 0x8c0235f8 with no argument registers */
    TcArgs args = {0};
    return (s32)tc_call(0x8c0235f8, &args);
}
