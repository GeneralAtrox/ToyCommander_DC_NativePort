#include "tc_rt.h"

u32 fn_8c01de80(void)
{
    TcArgs args = {0};

    tc_call(0x8c019e0e, &args);
    return 0;
}
