#include "tc_rt.h"

u32 fn_8c01dad2(u32 param_r4)
{
    TcArgs first = {0};
    TcArgs second = {0};
    f32 fr0;

    first.r[0] = param_r4;
    fr0 = tc_callf(0x8c01c0e8u, &first);

    second.fr[0] = fr0;
    second.r[0] = rd32(0x8c0a72bcu);
    (void)tc_call(0x8c02053au, &second);

    return 0;
}
