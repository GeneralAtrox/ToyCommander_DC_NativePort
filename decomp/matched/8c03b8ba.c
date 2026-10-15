#include "tc_rt.h"

u32 fn_8c03b8ba(s32 param_1)
{
    u32 r4;

    r4 = rd32((u32)param_1 + 0x10c);
    r4 = rd32(r4 + 0x20c);
    if (r4 == 0) {
        return 0;
    }
    if ((rd32(r4 + 0x48) & 1) != 0) {
        return 1;
    }
    return 0;
}
