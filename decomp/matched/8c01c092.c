#include "tc_rt.h"

void fn_8c01c092(u32 param_r4)
{
    TcArgs a = {{0}, {0}, {0}, {0}};
    u32 r0;

    a.r[0] = param_r4;
    r0 = tc_call(0x8c01ca2c, &a);

    a.r[0] = r0;
    (void)tc_callf(0x8c020468, &a);
}
