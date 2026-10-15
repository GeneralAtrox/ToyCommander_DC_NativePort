#include "tc_rt.h"

void fn_8c04f47a(void)
{
    u32 addr = 0x8c0a76b4;
    u32 r3 = rd32(addr);
    r3 = r3 + 1;
    wr32(addr, r3);
}
