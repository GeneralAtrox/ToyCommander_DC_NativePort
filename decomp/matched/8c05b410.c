#include "tc_rt.h"

void fn_8c05b410(void)
{
    u32 r1;
    u32 r2;
    u32 r3;

    r3 = 0x8c0fcfe0u;
    r1 = 0x8c0fcfd8u;
    r2 = rd32(r3);
    wr32(r1, r2);
}
