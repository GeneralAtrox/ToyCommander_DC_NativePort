#include "tc_rt.h"

u32 fn_8c0394d0(u32 param_1, s32 param_2)
{
    u32 flags;
    u32 table;

    if (param_1 == 0) {
        return 0;
    }
    if (!(param_2 >= 1)) {
        return 0;
    }
    if (param_2 > 3) {
        return 0;
    }
    flags = rd32(param_1);
    if ((flags & 0x00100000u) == 0) {
        return 0;
    }
    table = rd32(param_1 + 0x18u);
    return rd32(table + (((u32)param_2 - 1u) << 2));
}
