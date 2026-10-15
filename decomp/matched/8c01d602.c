#include "tc_rt.h"

u32 fn_8c01d602(void)
{
    TcArgs args = { 0 };

    args.r[0] = rd32(0x8c0a72bc);
    (void)tc_call(0x8c049480, &args);
    return 0;
}
