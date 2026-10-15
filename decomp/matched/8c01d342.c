#include "tc_rt.h"

u32 fn_8c01d342(u32 param_r4)
{
    TcArgs call1 = {{0}, {0}, {0}, {0}};
    TcArgs call2 = {{0}, {0}, {0}, {0}};
    u32 r0;

    call1.r[0] = param_r4;
    r0 = tc_call(0x8c01ca2c, &call1);

    call2.r[0] = rd32(0x8c0a72bc);
    call2.r[1] = r0;
    call2.r[2] = 0;
    tc_call(0x8c049424, &call2);

    return 0;
}
