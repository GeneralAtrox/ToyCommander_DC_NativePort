#include "tc_rt.h"

u32 fn_8c01dc34(void)
{
    TcArgs args = {0};

    tc_call(0x8c022700u, &args);
    return 0;
}
