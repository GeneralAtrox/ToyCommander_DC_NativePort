#include "tc_rt.h"

u32 fn_8c01c1a8(u32 param_1)
{
    TcArgs args = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}};
    u32 first;
    u32 second;
    u32 target;

    args.r[0] = param_1;
    first = tc_call(0x8c01ca2c, &args);
    args.r[0] = param_1;
    second = tc_call(0x8c01ca2c, &args);
    args.r[0] = first;
    args.r[1] = second;
    target = tc_call(0x8c0268a8, &args);
    return rd32(target);
}
