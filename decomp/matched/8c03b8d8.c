#include "tc_rt.h"

u32 fn_8c03b8d8(s32 param_1)
{
    u32 p;

    p = rd32((u32)param_1 + 0x10c);
    p = rd32(p + 0x20c);
    if (p == 0) {
        return 0;
    }
    if ((rd32(p + 0x48) & 2) == 0) {
        return 0;
    }
    p = rd32(p + 0x50);
    return rd32(p);
}
