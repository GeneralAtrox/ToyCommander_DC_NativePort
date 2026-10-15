#include "tc_rt.h"

u32 fn_8c040000(s32 param_1)
{
    u32 addr = 0x8c0d5904u;
    s32 count = 4;
    u32 flags;

    for (;;) {
        flags = rd32(addr);
        if ((flags & 0xbu) != 0) {
            if (rd32(addr + 140u) == (u32)param_1) {
                return 1;
            }
        }
        count = count - 1;
        addr = addr + 620u;
        if (count <= 0) {
            break;
        }
    }
    return 0;
}
