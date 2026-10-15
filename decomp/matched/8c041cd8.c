#include "tc_rt.h"

u32 fn_8c041cd8(s32 param_1)
{
    u32 p = (u32)param_1;
    u32 ptr1;
    u32 ptr2;

    if ((rd32(p + 0x64) & 1) == 0) {
        return 1;
    }
    ptr1 = rd32(p + 0x10c);
    ptr2 = rd32(ptr1 + 0x140);
    if (ptr2 == 0) {
        return 1;
    }
    if (rd32(ptr2 + 0x94) == 0) {
        return 0;
    }
    return 1;
}
