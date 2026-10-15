#include "tc_rt.h"

void fn_8c0567c2(void)
{
    TcArgs args = {0};

    args.r[0] = 0x8c0a784cu;
    tc_call(0x8c06eafeu, &args);
    wr32(0x8c0a786cu, 0u);
}
