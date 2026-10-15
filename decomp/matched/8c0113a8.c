#include "tc_rt.h"

void fn_8c0113a8(void)
{
    u32 r2;
    u32 r3;
    u32 r4;

    r3 = 0x8c011328u;
    r4 = 0x8c0a76f8u;
    r2 = 0x8c01133au;
    wr32(r4 + 0x4u, r3);
    r3 = 0x8c01134cu;
    wr32(r4 + 0x8u, r2);
    wr32(r4 + 0xcu, r3);
}
