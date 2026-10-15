#include "tc_rt.h"

u32 fn_8c08d3e2(void)
{
    u32 r2;
    u32 r0;

    r2 = 0x8c0af80cu;
    r0 = rd32(r2);
    return r0;
}
