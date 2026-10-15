#include "tc_rt.h"

s32 fn_8c021264(s32 param_1)
{
    u32 r4 = (u32)param_1;
    u32 r5 = 0;
    u32 r13;
    u32 table;
    u32 entry;

    if (r4 == 0) {
        return -1;
    }
    if (r4 == 0xffffffffu) {
        r4 = rd32(0x8c0a72bcu);
    }
    r13 = (r4 - 1) << 2;
    table = rd32(rd32(0x8c0c78a0u) + 0x1c8u);
    r13 = rd32(table + r13);
    entry = 0x8c0d5904u;
    do {
        if ((rd32(entry) & 1) != 0 && rd32(entry + 0x84u) == r13) {
            return (s32)r5;
        }
        r5 += 1;
        entry += 0x26cu;
    } while (r5 < 4);
    return -1;
}
