#include "tc_rt.h"

void fn_8c05b406(void)
{
    u32 r1 = 0x8c0fcfdc;
    u32 r0 = 0x8c0fcfe0;
    u32 r3 = rd32(r1);
    wr32(r0, r3);
}
