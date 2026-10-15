#include "tc_rt.h"

s32 fn_8c022ddc(void)
{
    u32 r4;
    u32 r3;
    u32 r5;

    r4 = rd32(0x8c0a5e58u);
    r5 = rd32(0x8c0a5e54u);
    r4 = r4 - 1u;
    r4 = r4 * 13u;
    r3 = r5 - 1u;
    r3 = r3 << 1;
    r4 = r4 + r3;
    r4 = r4 + 251u;
    if ((s32)r5 > 6)
    {
        r4 = r4 - 1u;
    }
    return (s32)r4;
}
