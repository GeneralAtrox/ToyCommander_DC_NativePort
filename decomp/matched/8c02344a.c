#include "tc_rt.h"

u32 fn_8c02344a(void)
{
    u32 r3;
    u32 r0;

    r3 = 0x8c0a4134u;
    r0 = rd32(r3);
    return r0;
}
