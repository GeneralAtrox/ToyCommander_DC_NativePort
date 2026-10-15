#include "tc_rt.h"

void fn_8c05670c(void)
{
    TcArgs args = {{0}};

    wr32(0x8c0a786cu, 1u);
    args.r[0] = 0x8c0a784cu;
    tc_call(0x8c06ead6u, &args);
}
