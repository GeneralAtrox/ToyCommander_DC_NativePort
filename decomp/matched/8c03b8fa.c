#include "tc_rt.h"

u32 fn_8c03b8fa(s32 param_1)
{
    u32 r4;
    u32 r2;

    r4 = rd32((u32)param_1 + 0x10c);
    r4 = rd32(r4 + 0x20c);
    if (r4 == 0) {
        return 0;
    }
    r2 = rd32(r4 + 0x48);
    if ((r2 & 0x00020000) == 0) {
        return 0;
    }
    r4 = rd32(r4 + 0x90);
    return rd32(r4);
}
