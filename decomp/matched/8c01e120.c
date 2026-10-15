#include "tc_rt.h"

u32 fn_8c01e120(void)
{
    TcArgs args = {0};

    tc_call(0x8c0230b4, &args);
    return 0;
}
