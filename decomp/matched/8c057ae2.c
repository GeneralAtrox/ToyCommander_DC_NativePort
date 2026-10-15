#include "tc_rt.h"

u32 fn_8c057ae2(void)
{
    u32 r3;
    u32 r0;

    r3 = 0x8c0a787c;
    r0 = rd8(r3);
    r0 = r0 & 0xff;
    r0 = (r0 == 1) ? 1 : 0;
    return r0;
}
