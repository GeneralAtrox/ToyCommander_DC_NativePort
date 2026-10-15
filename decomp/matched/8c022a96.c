#include "tc_rt.h"

void fn_8c022a96(s32 param_1)
{
    u32 r4 = (u32)param_1;
    u32 r0;

    wr32(0x8c0a5a70, r4);
    wr32(0x8c0a5a74, r4);

    r0 = rd32(0x8c0a5a6c);
    r0 &= 0xfffffffdu;
    wr32(0x8c0a5a6c, r0);
    if (r4 != 0) {
        r0 = rd32(0x8c0a5a6c);
        r0 |= 0x4u;
        wr32(0x8c0a5a6c, r0);
    }
}
