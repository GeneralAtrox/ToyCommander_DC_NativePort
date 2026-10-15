#include "tc_rt.h"

void fn_8c0567d6(void)
{
    TcArgs args = {0};

    /* mov.l 0x8c056814,r3 ; jmp @r3 : tail call to 0x8c06eb38 with r4 = 0x8c0a784c */
    args.r[0] = 0x8c0a784c;
    tc_call(0x8c06eb38, &args);
}
