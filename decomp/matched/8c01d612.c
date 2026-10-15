#include "tc_rt.h"

u32 fn_8c01d612(void)
{
    TcArgs args = {{0}, {0}, {0}, {0}};

    args.r[0] = rd32(0x8c0a72bc);
    tc_call(0x8c049500, &args);
    return 0;
}
