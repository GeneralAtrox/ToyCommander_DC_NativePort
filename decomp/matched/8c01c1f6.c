#include "tc_rt.h"

u32 fn_8c01c1f6(u32 param_r4)
{
    TcArgs args1 = { { param_r4, 0, 0, 0 }, { 0 } };
    u32 ret1 = tc_call(0x8c01ca2c, &args1);

    TcArgs args2 = { { ret1, 0, 0, 0 }, { 0 } };
    u32 ptr = tc_call(0x8c0268ec, &args2);

    return rd32(ptr);
}
