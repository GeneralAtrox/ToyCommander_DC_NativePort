#include "tc_rt.h"

u32 fn_8c0207d4(s32 param_1, s32 param_2, s32 param_3)
{
    u32 base;
    u32 table;
    u32 entry1;
    u32 entry2;
    u32 index1;
    u32 index2;
    TcArgs args = {0};

    if (param_1 == 0 || param_2 == 0 || param_3 == 0) {
        return 0;
    }

    index1 = (u32)param_1;
    if (param_1 == -1) {
        index1 = rd32(0x8c0a72bcu);
    }

    base = rd32(0x8c0c78a0u);
    table = rd32(base + 456u);

    entry1 = rd32(table + ((index1 - 1u) << 2));
    if ((s32)rd32(rd32(entry1 + 256u)) < 2) {
        return 0;
    }

    index2 = (u32)param_2;
    entry2 = rd32(table + ((index2 - 1u) << 2));
    if ((s32)rd32(rd32(entry2 + 256u)) < 2) {
        return 0;
    }

    args.r[0] = rd32(entry1 + 264u);
    args.r[1] = rd32(entry2 + 264u) + 0x24u;
    args.r[2] = (u32)param_3;
    args.r[3] = base;
    return tc_call(0x8c0423b4u, &args);
}
