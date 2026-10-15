#include "tc_rt.h"

u32 fn_8c01da5e(void)
{
    TcArgs args = {0};

    args.r[0] = rd32(0x8c0a72bc);
    (void)tc_call(0x8c01fca4, &args);
    return 0;
}
